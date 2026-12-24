"""Host smoke check for v155 No Grass using verified landscape/meadow/vegetation APIs."""

from pathlib import Path
import sys
import tempfile
import time
import types
import unittest
from unittest.mock import patch


SCRIPT = Path(__file__).resolve().parents[1] / 'src' / 'NoGrassScript.inc'


class FakeLandscape:
    def __init__(self):
        self.detail_enabled = True
        self.retain_enabled = True
        self.detail_range = 180.0
        self.meadow_range = (120.0, 90.0, 60.0, 45.0)

    def isEnableDetail(self):
        return self.detail_enabled

    def set_EnableDetail(self, value):
        self.detail_enabled = bool(value)

    def isEnableRetainDetail(self):
        return self.retain_enabled

    def set_EnableRetainDetail(self, value):
        self.retain_enabled = bool(value)

    def get_detail_view_range(self):
        return self.detail_range

    def set_detail_view_range(self, value):
        self.detail_range = float(value)

    def get_meadow_view_range(self):
        return self.meadow_range

    def set_meadow_view_range(self, full, detail, fade, lod1=-1.0):
        self.meadow_range = (float(full), float(detail), float(fade), float(full if lod1 == -1.0 else lod1))


class FakeMeadow:
    def __init__(self):
        self.view_range = (120.0, 90.0, 60.0, 45.0)

    def get_view_range(self):
        return self.view_range

    def set_view_range(self, full, detail, fade, lod1):
        self.view_range = (float(full), float(detail), float(fade), float(lod1))


class FakeScene:
    def __init__(self):
        self.landscape = FakeLandscape()
        self.meadow = FakeMeadow()
        self.vegetation_enable = True
        self.vegetation_density = 1.0
        self.veg_range = 150.0

    def get_vegetation_visible_range(self):
        return self.veg_range

    def set_vegetation_visible_range(self, value):
        self.veg_range = float(value)


class NoGrassTests(unittest.TestCase):
    def test_disable_and_restore_v155_grass(self):
        source = SCRIPT.read_text(encoding='utf-8')
        source = source.split('R"POSEIDON_NOGRASS(\n', 1)[1].rsplit('\n)POSEIDON_NOGRASS"', 1)[0]
        callbacks = []
        bigworld = types.ModuleType('BigWorld')
        bigworld.callback = lambda delay, fn: callbacks.append((delay, fn))
        scene = FakeScene()
        world = types.ModuleType('world')
        world.get_active_scene = lambda: scene

        ac_resets = []
        deleted_timers = []
        restarted_timers = []

        class iAntiCheating:
            def __init__(self):
                self._iAntiCheating__timerCheckFixValue = 777

            def startImportantValueFix(self):
                restarted_timers.append('restarted')
                self._iAntiCheating__timerCheckFixValue = 778

            def fixImportantValue(self):
                ac_resets.append('reset')
                scene.landscape.set_meadow_view_range(120.0, 90.0, 60.0, 45.0)

        class FakePlayer(iAntiCheating):
            pass

        player = FakePlayer()
        bigworld.player = lambda: player
        ac_mod = types.ModuleType('entities.iAntiCheating')
        ac_mod.iAntiCheating = iAntiCheating
        timer_mod = types.ModuleType('Timer')
        timer_mod.delTimer = lambda tid: deleted_timers.append(tid)

        with tempfile.TemporaryDirectory() as directory, patch.dict(
                sys.modules, {'BigWorld': bigworld, 'world': world,
                              'entities.iAntiCheating': ac_mod, 'Timer': timer_mod}):
            cfg = Path(directory) / 'aim_cfg.txt'

            def write_cfg(enabled):
                values = ['0'] * 100
                values[42] = str(time.time())
                values[77] = '1' if enabled else '0'
                cfg.write_text(' '.join(values), encoding='ascii')

            write_cfg(True)
            scope = {'_POSEIDON_DIR': directory}
            exec(compile(source, str(SCRIPT), 'exec'), scope)

            # Terrain detail textures/height/range MUST stay untouched so ground never collapses.
            self.assertTrue(scene.landscape.detail_enabled)
            self.assertTrue(scene.landscape.retain_enabled)
            self.assertEqual(scene.landscape.detail_range, 180.0)
            self.assertEqual(scene.landscape.meadow_range, (0.0, 0.0, 0.0, 0.0))
            self.assertEqual(scene.meadow.view_range, (0.0, 0.0, 0.0, 0.0))
            self.assertFalse(scene.vegetation_enable)
            self.assertEqual(scene.vegetation_density, 0.0)
            self.assertEqual(scene.veg_range, 0.0)
            # Pre-existing bound AC repeat timer must be cancelled AND fixImportantValue suppressed.
            self.assertEqual(deleted_timers, [777])
            self.assertIsNone(player._iAntiCheating__timerCheckFixValue)
            player.fixImportantValue()
            self.assertEqual(ac_resets, [])
            self.assertEqual(scene.landscape.meadow_range, (0.0, 0.0, 0.0, 0.0))

            # Turn No Grass off -> cleanly restores all original values and restarts AC timer.
            write_cfg(False)
            callbacks.pop(0)[1]()
            self.assertTrue(scene.landscape.detail_enabled)
            self.assertTrue(scene.landscape.retain_enabled)
            self.assertEqual(scene.landscape.detail_range, 180.0)
            self.assertEqual(scene.landscape.meadow_range, (120.0, 90.0, 60.0, 45.0))
            self.assertEqual(scene.meadow.view_range, (120.0, 90.0, 60.0, 45.0))
            self.assertTrue(scene.vegetation_enable)
            self.assertEqual(scene.vegetation_density, 1.0)
            self.assertEqual(scene.veg_range, 150.0)
            self.assertEqual(restarted_timers, ['restarted'])
            player.fixImportantValue()
            self.assertEqual(ac_resets, ['reset'])


if __name__ == '__main__':
    unittest.main()
