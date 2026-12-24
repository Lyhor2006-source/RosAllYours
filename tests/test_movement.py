"""Host tests for MovementScript.inc (Speed Hack via game3d / Character + Walk Through Walls via Character.filter/groundGroup)."""

from pathlib import Path
import subprocess
import sys
import tempfile
import time
import types
import unittest
from unittest.mock import patch


ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / 'src' / 'MovementScript.inc'


def _load_script_source():
    text = SCRIPT.read_text(encoding='utf-8')
    return text.split('R"POSEIDON_MOVE(\n', 1)[1].rsplit('\n)POSEIDON_MOVE"', 1)[0]


class FakeVec3:
    def __init__(self, x, y, z):
        self.x, self.y, self.z = float(x), float(y), float(z)

    def __mul__(self, s):
        return FakeVec3(self.x * s, self.y * s, self.z * s)


class Character:
    """Mimics the C extension Character type from client arm64 (filter, group, gravity, verticalVelocity, setWalkDirection)."""
    def __init__(self, pos=(0.0, 0.0, 0.0), filt=0x00FF, ground_group=0x0004):
        self.position = FakeVec3(*pos)
        self.filter = filt
        self.group = 0x0002
        self.groundGroup = ground_group
        self.verticalVelocity = -5.0
        self._gravity = 9.8
        self._walk_dir = FakeVec3(0.0, 0.0, 0.0)

    def getGravity(self):
        return self._gravity

    def setGravity(self, g):
        self._gravity = float(g)

    def getWalkDirection(self):
        return self._walk_dir

    def setWalkDirection(self, v):
        self._walk_dir = v


class MovementScriptTests(unittest.TestCase):
    def test_speed_hack_uses_game3d_global_speed_rate_and_restores(self):
        source = _load_script_source()
        timers = {}
        timer_mod = types.ModuleType('Timer')
        timer_mod.addRepeatTimer = lambda d, fn: timers.setdefault(1, fn) and 1
        timer_mod.delTimer = lambda tid: timers.pop(tid, None)

        rate = [1.0]
        game3d = types.ModuleType('game3d')
        game3d.get_global_speed_rate = lambda: rate[0]
        game3d.set_global_speed_rate = lambda v: rate.__setitem__(0, float(v))

        cc = Character(filt=0x00FF, ground_group=0x0004)
        player = types.SimpleNamespace(
            position=FakeVec3(0.0, 0.0, 0.0),
            gameObject=types.SimpleNamespace(_phys=types.SimpleNamespace(_char=cc)),
        )
        bigworld = types.ModuleType('BigWorld')
        bigworld.player = lambda: player

        with tempfile.TemporaryDirectory() as directory:
            cfg_path = Path(directory) / 'aim_cfg.txt'

            def write_cfg(spd, wall, ts=None):
                vals = [0.0] * 100
                vals[42] = time.time() if ts is None else ts
                vals[79] = float(spd)
                vals[80] = 1.0 if wall else 0.0
                cfg_path.write_text(' '.join(str(v) for v in vals), encoding='ascii')

            write_cfg(3.5, True)
            ns = {'_POSEIDON_DIR': directory}
            with patch.dict(sys.modules, {'BigWorld': bigworld, 'Timer': timer_mod, 'game3d': game3d}):
                exec(compile(source, str(SCRIPT), 'exec'), ns, ns)
                tick = timers[1]
                tick()

                self.assertAlmostEqual(rate[0], 3.5)
                # Wall Hack disables all collision filter/group + gravity and zeros vertical velocity
                self.assertEqual(cc.filter, 0)
                self.assertEqual(cc.group, 0)
                self.assertAlmostEqual(cc.getGravity(), 0.0)
                self.assertAlmostEqual(cc.verticalVelocity, 0.0)

                # Disable both -> restores original speed rate, filter, group, and gravity
                write_cfg(0.0, False)
                tick()
                self.assertAlmostEqual(rate[0], 1.0)
                self.assertEqual(cc.filter, 0x00FF)
                self.assertEqual(cc.group, 0x0002)
                self.assertAlmostEqual(cc.getGravity(), 9.8)

                # Stale config forces off
                write_cfg(5.0, True, ts=time.time() - 20.0)
                tick()
                self.assertAlmostEqual(rate[0], 1.0)
                self.assertEqual(cc.filter, 0x00FF)
                self.assertEqual(cc.group, 0x0002)
                self.assertAlmostEqual(cc.getGravity(), 9.8)

    def test_speed_hack_fallback_scales_walk_direction_without_compounding(self):
        source = _load_script_source()
        timers = {}
        timer_mod = types.ModuleType('Timer')
        timer_mod.addRepeatTimer = lambda d, fn: timers.setdefault(1, fn) and 1
        timer_mod.delTimer = lambda tid: timers.pop(tid, None)

        cc = Character()
        cc.setWalkDirection(FakeVec3(2.0, -1.0, 0.0))
        player = types.SimpleNamespace(_charCtrl=cc)
        bigworld = types.ModuleType('BigWorld')
        bigworld.player = lambda: player

        with tempfile.TemporaryDirectory() as directory:
            cfg_path = Path(directory) / 'aim_cfg.txt'
            vals = [0.0] * 100
            vals[42] = time.time()
            vals[79] = 4.0
            cfg_path.write_text(' '.join(str(v) for v in vals), encoding='ascii')

            ns = {'_POSEIDON_DIR': directory}
            with patch.dict(sys.modules, {'BigWorld': bigworld, 'Timer': timer_mod, 'game3d': None}):
                exec(compile(source, str(SCRIPT), 'exec'), ns, ns)
                tick = timers[1]
                tick()
                self.assertAlmostEqual(cc.getWalkDirection().x, 8.0)
                self.assertAlmostEqual(cc.getWalkDirection().y, -1.0)
                # Second tick with unchanged vector must NOT compound to 32.0
                tick()
                self.assertAlmostEqual(cc.getWalkDirection().x, 8.0)

    def test_cpp_raw_string_delimiter_syntax(self):
        text = SCRIPT.read_text(encoding='utf-8')
        first_line = text.splitlines()[0].strip()
        delim = first_line.split('R"', 1)[1].split('(', 1)[0]
        self.assertLessEqual(len(delim), 16)
        with tempfile.TemporaryDirectory() as tmp:
            cpp = Path(tmp) / 'check.cpp'
            cpp.write_text('const char* s =\n' + text + ';\n', encoding='utf-8')
            subprocess.run(['g++', '-std=c++17', '-fsyntax-only', str(cpp)], check=True)


if __name__ == '__main__':
    unittest.main()
