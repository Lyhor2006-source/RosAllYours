"""Host tests for FlyScript.inc (Up/Down/Hover/Horizontal + restore) and CheatConfig c[82..84]."""

from pathlib import Path
import subprocess
import sys
import tempfile
import types
import unittest
from unittest.mock import patch


ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / 'src' / 'FlyScript.inc'


def _load_script_source():
    text = SCRIPT.read_text(encoding='utf-8')
    return text.split('R"POSEIDON_FLY(\n', 1)[1].rsplit('\n)POSEIDON_FLY"', 1)[0]


class FakeVec3:
    def __init__(self, x, y, z):
        self.x, self.y, self.z = float(x), float(y), float(z)


class FakeCharacter:
    def __init__(self, pos=(0.0, 10.0, 0.0)):
        self.position = FakeVec3(*pos)
        self.verticalVelocity = -9.0
        self.filter = 0xFF
        self.group = 2
        self._gravity = 9.8
        self._walk = FakeVec3(0.0, 0.0, 0.0)

    def getGravity(self):
        return self._gravity

    def setGravity(self, g):
        self._gravity = float(g)

    def getWalkDirection(self):
        return self._walk


class FlyScriptTests(unittest.TestCase):
    def test_up_down_hover_horizontal_and_restore(self):
        source = _load_script_source()
        callbacks = []
        bigworld = types.ModuleType('BigWorld')
        bigworld.callback = lambda delay, fn: callbacks.append((delay, fn))

        cc = FakeCharacter(pos=(0.0, 10.0, 0.0))
        player = types.SimpleNamespace(gameObject=types.SimpleNamespace(_phys=types.SimpleNamespace(_char=cc)))
        bigworld.player = lambda: player

        fake_now = [1000.0]

        with tempfile.TemporaryDirectory() as directory:
            cfg_path = Path(directory) / 'aim_cfg.txt'

            def write_cfg(enabled, speed=20.0, vert=0.0, vspeed=40.0, ts=None):
                vals = [0.0] * 100
                vals[42] = fake_now[0] if ts is None else ts
                vals[82] = 1.0 if enabled else 0.0
                vals[83] = float(speed) if enabled else 0.0
                vals[84] = float(vert) if enabled else 0.0
                vals[85] = float(vspeed) if enabled else 0.0
                cfg_path.write_text(' '.join(str(v) for v in vals), encoding='ascii')

            write_cfg(True, 20.0, 0.0, 40.0)
            ns = {'_POSEIDON_DIR': directory}
            with patch.dict(sys.modules, {'BigWorld': bigworld}), \
                 patch('time.time', side_effect=lambda: fake_now[0]):
                exec(compile(source, str(SCRIPT), 'exec'), ns, ns)
                self.assertEqual(len(callbacks), 1)

                # Initial tick (hover, Wall Hack OFF) acquires anchor, zeroes gravity, keeps collision solid
                callbacks.pop(0)[1]()
                self.assertAlmostEqual(cc.getGravity(), 0.0)
                self.assertAlmostEqual(cc.verticalVelocity, 0.0)
                self.assertEqual((cc.filter, cc.group), (0xFF, 2))
                self.assertAlmostEqual(cc.position.y, 10.0)

                # Idle hover keeps exact altitude even if engine pulled y down
                cc.position.y = 4.0
                fake_now[0] += 0.05
                callbacks.pop(0)[1]()
                self.assertAlmostEqual(cc.position.y, 10.0)

                # Hold UP (+1.0) at vspeed=40 -> clears filter while ascending and climbs +4.0 in 0.1s
                write_cfg(True, 20.0, 1.0, 40.0)
                fake_now[0] += 0.1
                callbacks.pop(0)[1]()
                self.assertEqual((cc.filter, cc.group), (0, 2))
                self.assertAlmostEqual(cc.position.y, 14.0, places=4)
                self.assertAlmostEqual(cc.position.z, 0.0, places=4)

                # Hold DOWN (-1.0) at vspeed=40 while moving -> clears filter, dives -4.0, adds excess +1.4 on Z
                write_cfg(True, 20.0, -1.0, 40.0)
                cc._walk = FakeVec3(0.0, 0.0, 6.0)
                fake_now[0] += 0.1
                callbacks.pop(0)[1]()
                self.assertEqual((cc.filter, cc.group), (0, 2))
                self.assertAlmostEqual(cc.position.y, 10.0, places=4)
                self.assertAlmostEqual(cc.position.z, 1.4, places=4)
                self.assertAlmostEqual(cc.verticalVelocity, 0.0)

                # Release back to hover (Wall Hack OFF) -> restores solid wall/object collision
                write_cfg(True, 20.0, 0.0, 40.0)
                fake_now[0] += 0.05
                callbacks.pop(0)[1]()
                self.assertEqual((cc.filter, cc.group), (0xFF, 2))

                # Disable restores original gravity and collision filter
                write_cfg(False)
                fake_now[0] += 0.05
                callbacks.pop(0)[1]()
        self.assertAlmostEqual(cc.getGravity(), 9.8)
        self.assertEqual((cc.filter, cc.group), (0xFF, 2))
        self.assertAlmostEqual(cc.verticalVelocity, -2.0)

    def test_finds_character_inside_gameObject_cython_components_past_200_junk_dicts(self):
        source = _load_script_source()
        callbacks = []
        bigworld = types.ModuleType('BigWorld')
        bigworld.callback = lambda delay, fn: callbacks.append((delay, fn))

        cc = FakeCharacter(pos=(0.0, 10.0, 0.0))
        comp = types.SimpleNamespace(____character__=cc)
        go = types.SimpleNamespace(____components__=[comp])
        player = types.SimpleNamespace(gameObject=go)
        for i in range(220):
            setattr(player, f'credit_dict_{i}', {'k': i})
            setattr(player, f'itemPackage_{i}', types.SimpleNamespace(ownerID=i))
        bigworld.player = lambda: player

        fake_now = [2000.0]
        with tempfile.TemporaryDirectory() as directory:
            cfg_path = Path(directory) / 'aim_cfg.txt'
            vals = [0.0] * 100
            vals[42] = fake_now[0]
            vals[82] = 1.0
            vals[83] = 20.0
            vals[84] = 1.0
            vals[85] = 20.0
            cfg_path.write_text(' '.join(str(v) for v in vals), encoding='ascii')

            ns = {'_POSEIDON_DIR': directory}
            with patch.dict(sys.modules, {'BigWorld': bigworld}), \
                 patch('time.time', side_effect=lambda: fake_now[0]):
                exec(compile(source, str(SCRIPT), 'exec'), ns, ns)
                callbacks.pop(0)[1]()
                fake_now[0] += 0.1
                callbacks.pop(0)[1]()
                self.assertEqual(ns['_PB_FLY_STATE']['cc'], cc)
                self.assertAlmostEqual(cc.position.y, 12.0, places=4)

    def test_cheat_config_serializes_fly_82_83_84_and_raw_string_syntax(self):
        text = SCRIPT.read_text(encoding='utf-8')
        delim = text.splitlines()[0].strip().split('R"', 1)[1].split('(', 1)[0]
        self.assertLessEqual(len(delim), 16)

        harness_code = r'''
#include "CheatConfig.h"
#include <iostream>
int main() {
    Poseidon::CheatConfig off, up, down;
    up.flyEnabled = true; up.flySpeed = 25.0f; up.flyVertical = 1.0f; up.flyVerticalSpeed = 60.0f;
    down.flyEnabled = true; down.flySpeed = 15.0f; down.flyVertical = -1.0f; down.flyVerticalSpeed = 90.0f;
    std::cout << off.serializeAimCfg(100.f, 100.f, 1.f, 1.f, 1234.0) << "\n";
    std::cout << up.serializeAimCfg(100.f, 100.f, 1.f, 1.f, 1234.0) << "\n";
    std::cout << down.serializeAimCfg(100.f, 100.f, 1.f, 1.f, 1234.0) << "\n";
    return 0;
}
'''
        with tempfile.TemporaryDirectory() as tmp:
            cpp = Path(tmp) / 'fly_cfg.cpp'
            inc_cpp = Path(tmp) / 'fly_inc.cpp'
            exe = Path(tmp) / 'fly_cfg.exe'
            cpp.write_text(harness_code, encoding='utf-8')
            inc_cpp.write_text('const char* s =\n' + text + ';\n', encoding='utf-8')
            subprocess.run(['g++', '-std=c++17', '-fsyntax-only', str(inc_cpp)], check=True)
            subprocess.run(
                ['g++', '-std=c++17', f'-I{ROOT / "src"}',
                 str(ROOT / 'src' / 'CheatConfig.cpp'), str(cpp), '-o', str(exe)],
                check=True,
            )
            out = subprocess.check_output([str(exe)], text=True).strip().splitlines()
            off_v, up_v, dn_v = [line.split() for line in out]
            self.assertEqual((float(off_v[82]), float(off_v[83]), float(off_v[84]), float(off_v[85])), (0.0, 0.0, 0.0, 0.0))
            self.assertEqual((float(up_v[82]), float(up_v[83]), float(up_v[84]), float(up_v[85])), (1.0, 25.0, 1.0, 60.0))
            self.assertEqual((float(dn_v[82]), float(dn_v[83]), float(dn_v[84]), float(dn_v[85])), (1.0, 15.0, -1.0, 90.0))


if __name__ == '__main__':
    unittest.main()
