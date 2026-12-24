"""Host smoke tests for No Fall Damage runtime hook and CheatConfig c[81] serialization."""

from pathlib import Path
import subprocess
import sys
import tempfile
import time
import types
import unittest
from unittest.mock import patch


ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / 'src' / 'NoFallDamageScript.inc'


def _load_script_source():
    source = SCRIPT.read_text(encoding='utf-8')
    return source.split('R"POSEIDON_NOFALL(\n', 1)[1].rsplit('\n)POSEIDON_NOFALL"', 1)[0]


class NoFallDamageTests(unittest.TestCase):
    def test_touch_ground_and_callback_wrapping_and_restore(self):
        source = _load_script_source()
        timers = {}
        next_tid = [1]

        timer_mod = types.ModuleType('Timer')
        def add_repeat(delay, fn):
            tid = next_tid[0]
            next_tid[0] += 1
            timers[tid] = fn
            return tid
        timer_mod.addRepeatTimer = add_repeat
        timer_mod.delTimer = lambda tid: timers.pop(tid, None)

        received_cb_speeds = []
        fall_cb_hits = []
        player_land_speeds = []
        damage_calls = []

        class FakeCharCtrl:
            def __init__(self):
                self.touch_cb = None
                self.fall_cb = None
                self.fall_speed = 45.0

            def setOnTouchGroundCallback(self, cb):
                self.touch_cb = cb

            def setOnFallCallback(self, cb, thresh):
                self.fall_cb = cb

            def getFallSpeed(self):
                return self.fall_speed

            def setFallSpeed(self, v):
                self.fall_speed = float(v)

        class PlayerAvatar:
            def __init__(self):
                self._charCtrl = FakeCharCtrl()

            def _PlayerAvatar__onTouchGround(self, speed, prev_pos, cur_pos):
                player_land_speeds.append((speed, prev_pos, cur_pos))

            def calcFallDamage(self, speed):
                damage_calls.append(speed)
                return max(0.0, speed - 12.0) * 5.0

        avatar_mod = types.ModuleType('entities.PlayerAvatar')
        avatar_mod.PlayerAvatar = PlayerAvatar

        player_holder = [None]
        bigworld = types.ModuleType('BigWorld')
        bigworld.player = lambda: player_holder[0]

        with tempfile.TemporaryDirectory() as directory:
            cfg_path = Path(directory) / 'aim_cfg.txt'

            def write_cfg(enabled, ts=None):
                vals = [0.0] * 100
                vals[42] = time.time() if ts is None else ts
                vals[81] = 1.0 if enabled else 0.0
                cfg_path.write_text(' '.join(str(v) for v in vals), encoding='ascii')

            write_cfg(True)
            ns = {'_POSEIDON_DIR': directory}
            with patch.dict(sys.modules, {
                'BigWorld': bigworld,
                'Timer': timer_mod,
                'entities.PlayerAvatar': avatar_mod,
            }):
                exec(compile(source, str(SCRIPT), 'exec'), ns, ns)
                tick = next(iter(timers.values()))

                player = PlayerAvatar()
                player_holder[0] = player
                tick()

                # Register callbacks via wrapped setters
                player._charCtrl.setOnTouchGroundCallback(
                    lambda spd, p0, p1: received_cb_speeds.append((spd, p0, p1))
                )
                player._charCtrl.setOnFallCallback(lambda: fall_cb_hits.append(1), -12.0)

                # Enabled: impact speed zeroed, fall damage skipped, fall_cb suppressed
                player._PlayerAvatar__onTouchGround(28.5, (0, 20, 0), (0, 0, 0))
                player._charCtrl.touch_cb(28.5, (0, 20, 0), (0, 0, 0))
                player._charCtrl.fall_cb()
                dmg = player.calcFallDamage(28.5)

                self.assertEqual(player_land_speeds[-1], (0.0, (0, 20, 0), (0, 0, 0)))
                self.assertEqual(received_cb_speeds[-1], (0.0, (0, 20, 0), (0, 0, 0)))
                self.assertEqual(fall_cb_hits, [])
                self.assertEqual(dmg, 0.0)
                self.assertEqual(damage_calls, [])
                self.assertEqual(player._charCtrl.getFallSpeed(), 45.0)

                # Disabled: normal speed & fall damage restored
                write_cfg(False)
                tick()

                player._PlayerAvatar__onTouchGround(28.5, (0, 20, 0), (0, 0, 0))
                player._charCtrl.touch_cb(28.5, (0, 20, 0), (0, 0, 0))
                player._charCtrl.fall_cb()
                dmg2 = player.calcFallDamage(28.5)

                self.assertEqual(player_land_speeds[-1][0], 28.5)
                self.assertEqual(received_cb_speeds[-1][0], 28.5)
                self.assertEqual(fall_cb_hits, [1])
                self.assertGreater(dmg2, 0.0)

                # Stale config forces disabled
                write_cfg(True, ts=time.time() - 30.0)
                tick()
                self.assertFalse(ns['_PB_NFD_STATE']['enabled'])

    def test_c_extension_fall_speed_fallback_and_restore(self):
        source = _load_script_source()
        timers = {}
        timer_mod = types.ModuleType('Timer')
        timer_mod.addRepeatTimer = lambda d, fn: timers.setdefault(1, fn) and 1
        timer_mod.delTimer = lambda tid: timers.pop(tid, None)

        class ReadOnlyMeta(type):
            def __setattr__(cls, k, v):
                raise TypeError("can't set attributes of built-in/extension type")

        class RawCharacter(metaclass=ReadOnlyMeta):
            def __init__(self):
                self._fs = 50.0

            def setOnTouchGroundCallback(self, cb):
                pass

            def getFallSpeed(self):
                return self._fs

            def setFallSpeed(self, v):
                self._fs = float(v)

        class OpaquePlayer:
            def __init__(self):
                self.cc = RawCharacter()

        bigworld = types.ModuleType('BigWorld')
        player = OpaquePlayer()
        bigworld.player = lambda: player

        with tempfile.TemporaryDirectory() as directory:
            cfg_path = Path(directory) / 'aim_cfg.txt'
            def write_cfg(enabled):
                vals = [0.0] * 100
                vals[42] = time.time()
                vals[81] = 1.0 if enabled else 0.0
                cfg_path.write_text(' '.join(str(v) for v in vals), encoding='ascii')

            write_cfg(True)
            ns = {'_POSEIDON_DIR': directory}
            with patch.dict(sys.modules, {'BigWorld': bigworld, 'Timer': timer_mod}):
                exec(compile(source, str(SCRIPT), 'exec'), ns, ns)
                timers[1]()
                self.assertEqual(player.cc.getFallSpeed(), 6.0)

                write_cfg(False)
                timers[1]()
                self.assertEqual(player.cc.getFallSpeed(), 50.0)

    def test_cheat_config_serializes_no_fall_damage_at_index_81(self):
        cpp_harness = r'''
#include "CheatConfig.h"
#include <iostream>
int main() {
    Poseidon::CheatConfig off, on;
    on.noFallDamageEnabled = true;
    std::cout << off.serializeAimCfg(100.f, 100.f, 1.f, 1.f, 1234.0) << "\n";
    std::cout << on.serializeAimCfg(100.f, 100.f, 1.f, 1.f, 1234.0) << "\n";
    return 0;
}
'''
        with tempfile.TemporaryDirectory() as tmp:
            harness = Path(tmp) / 'nfd_cfg_test.cpp'
            exe = Path(tmp) / 'nfd_cfg_test.exe'
            harness.write_text(cpp_harness, encoding='utf-8')
            subprocess.run(
                ['g++', '-std=c++17', f'-I{ROOT / "src"}',
                 str(ROOT / 'src' / 'CheatConfig.cpp'), str(harness), '-o', str(exe)],
                check=True,
            )
            out = subprocess.check_output([str(exe)], text=True).strip().splitlines()
            self.assertEqual(len(out), 2)
            off_vals = out[0].split()
            on_vals = out[1].split()
            self.assertEqual(len(off_vals), 100)
            self.assertEqual(float(off_vals[81]), 0.0)
            self.assertEqual(float(on_vals[81]), 1.0)


if __name__ == '__main__':
    unittest.main()
