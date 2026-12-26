"""Regressions for measured All-Yours Character velocity/position semantics."""
from pathlib import Path
import json
import subprocess
import sys
import tempfile
import types
import unittest
from unittest.mock import patch
ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / 'src/MovementScript.inc'
SOURCE = SCRIPT.read_text().split('R"POSEIDON_MOVE(\n', 1)[1].rsplit('\n)POSEIDON_MOVE"', 1)[0]

class Vec:
    def __init__(self, x=0, y=0, z=0):
        self.x, self.y, self.z = x, y, z

class Character:
    __slots__ = ('position', 'velocity', 'filter', 'group', 'verticalVelocity')
    def __init__(self):
        self.position, self.velocity = Vec(10, 20, 30), Vec(6, -3, 2)
        self.filter, self.group, self.verticalVelocity = 255, 2, -3
    def getWalkDirection(self):
        return self.velocity
    def setWalkDirection(self, v):
        self.velocity = Vec(v.x * 60, v.y * 60, v.z * 60)

class Wrapper:
    __slots__ = ('_char',)
    def __init__(self, cc):
        self._char = cc

class MovementTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.directory = Path(self.tmp.name)
        self.clock = [1000.0]
        self.cc = Character()
        self.player = types.SimpleNamespace(gameObject=types.SimpleNamespace(_phys=Wrapper(self.cc)))
        bw, timer, game3d = (types.ModuleType(n) for n in ('BigWorld', 'Timer', 'game3d'))
        bw.player = lambda: self.player
        self.timers, self.animation_rates = {}, []
        timer.addRepeatTimer = lambda delay, fn: self.timers.setdefault(1, fn) and 1
        timer.delTimer = lambda key: self.timers.pop(key, None)
        game3d.set_global_speed_rate = self.animation_rates.append
        game3d.get_global_speed_rate = lambda: 1
        modules = patch.dict(sys.modules, {'BigWorld': bw, 'Timer': timer, 'game3d': game3d})
        modules.start()
        self.addCleanup(modules.stop)
        clock = patch('time.time', side_effect=lambda: self.clock[0])
        clock.start()
        self.addCleanup(clock.stop)
        self.ns = {'_POSEIDON_DIR': str(self.directory)}
        self.cfg()
        exec(compile(SOURCE, str(SCRIPT), 'exec'), self.ns)
    def cfg(self, speed=1, wall=False, timestamp=None):
        values = [0] * 100
        values[42] = self.clock[0] if timestamp is None else timestamp
        values[79], values[80] = speed, int(wall)
        (self.directory / 'aim_cfg.txt').write_text(' '.join(map(str, values)))
    def tick(self, dt=0):
        self.clock[0] += dt
        self.ns['_pb_move_tick']()
    def test_speed_adds_excess_without_changing_animation_or_input(self):
        self.cfg(4)
        self.tick()
        self.tick(.05)
        self.assertAlmostEqual(self.cc.position.x, 10.9)
        self.assertAlmostEqual(self.cc.position.z, 30.3)
        self.assertEqual(self.cc.position.y, 20)
        self.assertEqual(self.cc.velocity.x, 6)
        self.tick(.05)
        self.assertAlmostEqual(self.cc.position.x, 11.8)
        self.assertEqual(self.animation_rates, [])

    def test_speed_stops_at_wall_raycast_and_follows_slope(self):
        math3d = types.ModuleType('math3d')
        math3d.vector = lambda x, y, z: Vec(x, y, z)
        sc = types.SimpleNamespace()
        self.cc.position = Vec(10.0, 20.9, 30.0)
        def fake_ray(start, end):
            # Horizontal ray -> wall at x=10.5
            if abs(start.y - end.y) < 0.01:
                return (True, Vec(10.5, start.y, start.z), Vec(-1.0, 0.0, 0.0), 0.5, 0, None)
            # Downward ray at current pos (x=10.0) -> ground at y=20.0 (foot_offset=0.9)
            if abs(start.x - 10.0) < 0.01:
                return (True, Vec(start.x, 20.0, start.z), Vec(0.0, 1.0, 0.0), 0.3, 0, None)
            # Downward ray at target pos -> uphill slope at y=20.3 -> center should be 21.2
            return (True, Vec(start.x, 20.3, start.z), Vec(0.0, 1.0, 0.0), 0.2, 0, None)
        sc.hit_by_ray = fake_ray
        world = types.ModuleType('world')
        world.get_active_scene = lambda: types.SimpleNamespace(scene_col=sc)
        with patch.dict(sys.modules, {'math3d': math3d, 'world': world}):
            self.cfg(4)
            self.tick()
            self.tick(.05)
            # Clamped 0.45m before wall at x=10.5 (so x <= 10.1), and climbed slope preserving 0.9m capsule offset
            self.assertLessEqual(self.cc.position.x, 10.1)
            self.assertAlmostEqual(self.cc.position.y, 21.2)

    def test_wall_native_terrain_mask_keeps_ground_collision(self):
        pm = types.ModuleType('PhysicsMask')
        pm.GROUP_TERRAIN = 1
        pm.GROUP_STATIC = 4
        pm.GROUP_VOID_STATIC = 8
        pm.GROUP_AVATAR = 16
        pm.GROUP_DIRT = 512
        pm.GROUP_GRASS = 8192
        pm.GROUP_WOOD = 32768
        pm.GROUP_MATERIAL = 512 | 8192 | 32768
        self.cc.filter = 1 | 4 | 8 | 16 | 512 | 8192 | 32768
        with patch.dict(sys.modules, {'PhysicsMask': pm}):
            self.cfg(1, True)
            self.tick()
            self.tick(.05)
            # Collides ONLY with GROUP_TERRAIN (1), so ALL walls/objects pass through while ground stays solid
            self.assertEqual((self.cc.filter, self.cc.group), (1, 2))
            self.assertEqual((self.cc.position.x, self.cc.position.y, self.cc.position.z), (10, 20, 30))
            self.cfg(1, False)
            self.tick(.05)
            self.assertEqual((self.cc.filter, self.cc.group), (1 | 4 | 8 | 16 | 512 | 8192 | 32768, 2))

    def test_pose_hooks_temporarily_restore_filter_during_checkStand_and_changePose(self):
        seen_filters = []
        cc = self.cc
        class PosePlayer:
            def __init__(self, go):
                self.gameObject = go
            def checkStand(self):
                seen_filters.append(('checkStand', cc.filter))
                return cc.filter == (1 | 4 | 8 | 16 | 512 | 8192 | 32768)
            def changePose(self, pose):
                seen_filters.append(('changePose', cc.filter))
                return self.checkStand()
            def setCameraPitchWithNewPose(self, pitch, pose):
                seen_filters.append(('camera', cc.filter))
        pm = types.ModuleType('PhysicsMask')
        pm.GROUP_TERRAIN = 1
        pm.GROUP_STATIC = 4
        pm.GROUP_VOID_STATIC = 8
        pm.GROUP_AVATAR = 16
        pm.GROUP_DIRT = 512
        pm.GROUP_GRASS = 8192
        pm.GROUP_WOOD = 32768
        orig = 1 | 4 | 8 | 16 | 512 | 8192 | 32768
        self.cc.filter = orig
        self.player = PosePlayer(types.SimpleNamespace(_phys=Wrapper(self.cc)))
        with patch.dict(sys.modules, {'PhysicsMask': pm}):
            self.cfg(1, True)
            self.tick()
            self.assertEqual(self.cc.filter, 1)
            # Moving the camera must NOT trigger pose grace or restore orig_filter
            self.player.setCameraPitchWithNewPose(0.5, 0)
            self.assertEqual(self.cc.filter, 1)
            # Calling changePose / checkStand restores orig_filter for 0.35s grace window
            # (covering multi-frame standCheckCor), then re-applies wall filter after 0.35s
            self.assertTrue(self.player.changePose(0))
            self.assertEqual(seen_filters, [('camera', 1), ('changePose', orig), ('checkStand', orig)])
            self.assertEqual(self.cc.filter, orig)
            self.tick(0.1)
            self.assertEqual(self.cc.filter, orig)
            self.tick(0.3)
            self.assertEqual(self.cc.filter, 1)
    def test_wall_traverses_blocked_motion_and_holds_altitude(self):
        self.cfg(2, True)
        self.tick()
        self.cc.position = Vec(10, -5, 30)
        self.tick(.05)
        self.assertAlmostEqual(self.cc.position.x, 10.6)
        self.assertAlmostEqual(self.cc.position.z, 30.2)
        self.assertEqual(self.cc.position.y, 20)
        self.assertEqual((self.cc.filter, self.cc.group), (0, 2))
        self.assertEqual(self.cc.verticalVelocity, 0)
        self.cfg()
        self.tick(.05)
        self.assertEqual((self.cc.filter, self.cc.group), (255, 2))
    def test_stale_and_missing_config_restore(self):
        for missing in (False, True):
            self.cfg(3, True)
            self.tick()
            if missing:
                (self.directory / 'aim_cfg.txt').unlink()
            else:
                self.cfg(3, True, self.clock[0] - 10)
            self.tick(.05)
            self.assertEqual((self.cc.filter, self.cc.group), (255, 2))
    def test_player_loss_restores_previous_controller(self):
        self.cfg(2, True)
        self.tick()
        self.player = None
        self.tick(.05)
        self.assertEqual((self.cc.filter, self.cc.group), (255, 2))
    def test_replaced_controller_does_not_inherit_anchor(self):
        self.cfg(2, True)
        self.tick()
        old = self.cc
        self.cc = Character()
        self.cc.position = Vec(90, 80, 70)
        self.player.gameObject._phys._char = self.cc
        self.tick(.05)
        self.assertEqual((old.filter, old.group), (255, 2))
        self.assertEqual(self.cc.position.x, 90)
        self.assertEqual(self.cc.position.y, 80)
    def test_missing_controller_reports_without_selecting_unrelated_character(self):
        self.player = types.SimpleNamespace()
        self.cfg(2, True)
        self.tick()
        self.assertIsNone(self.ns['_PB_MOVE_STATE']['cc'])
        data = json.loads((self.directory / 'movement-state.json').read_text())
        self.assertIn('unavailable', data['error'])
        self.assertEqual(self.cc.filter, 255)
    def test_suspend_and_backwards_clock_are_bounded(self):
        self.cfg(2, True)
        self.tick()
        self.clock[0] += 20
        self.cfg(2, True)
        self.tick()
        self.assertAlmostEqual(self.cc.position.x, 11.2)
        self.clock[0] -= 1
        self.cfg(2, True)
        self.tick()
        self.assertAlmostEqual(self.cc.position.x, 11.2)
    def test_invalid_speed_is_disabled(self):
        for speed in (float('nan'), float('inf'), -5, 0):
            self.cfg(speed)
            self.tick(.05)
            self.assertEqual(self.cc.position.x, 10)
    def test_nonfinite_velocity_restores_and_reports(self):
        self.cfg(2, True)
        self.tick()
        self.cc.velocity.x = float('nan')
        self.tick(.05)
        self.assertEqual(self.cc.filter, 255)
        self.assertIn('non-finite', self.ns['_PB_MOVE_STATE']['error'])
    def test_reinstall_has_one_timer(self):
        exec(compile(SOURCE, str(SCRIPT), 'exec'), self.ns)
        self.assertEqual(len(self.timers), 1)
    def test_native_descriptor_component_container_for_both_features(self):
        cc = self.cc
        class NativePlayer:
            __slots__ = ()
            @property
            def movementComponents(self):
                return {'active': [Wrapper(cc)]}
        self.player = NativePlayer()
        self.cfg(2, True)
        self.tick()
        self.assertIs(self.ns['_PB_MOVE_STATE']['cc'], cc)
        self.assertIn('movementComponents.active.0._char', self.ns['_PB_MOVE_STATE']['path'])
        fly_source = (ROOT / 'src/FlyScript.inc').read_text().split('R"POSEIDON_FLY(\n', 1)[1].rsplit('\n)POSEIDON_FLY"', 1)[0]
        exec(compile(fly_source, '<fly>', 'exec'), self.ns)
        found = self.ns['_pb_fly_get_char_ctrl'](self.player)
        self.assertIs(found, cc)
    def test_failed_lookup_records_native_component_inventory(self):
        class NativePlayer:
            __slots__ = ()
            @property
            def movementComponents(self):
                return {'unsupported': object()}
        self.player = NativePlayer()
        self.cfg(2, True)
        self.tick()
        data = json.loads((self.directory / 'movement-state.json').read_text())
        self.assertEqual(data['revision'], 'wall-pose-grace-6')
        self.assertEqual(data['config_status'], 'fresh')
        self.assertEqual(data['player_type'], 'NativePlayer')
        self.assertTrue(any('movementComponents' in row['members'] for row in data['lookup_trace']))
    def test_diagnostics_contain_input_and_readback(self):
        self.cfg(2, True)
        self.tick()
        data = json.loads((self.directory / 'movement-state.json').read_text())
        self.assertEqual(data['velocity'], [6, -3, 2])
        self.assertEqual(data['requested'], data['readback'])
        self.assertEqual(data['ticks'], 1)
    def test_cpp_raw_string_syntax(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'check.cpp'
            path.write_text('const char* s =\n' + SCRIPT.read_text() + ';\n')
            subprocess.run(['g++', '-std=c++17', '-fsyntax-only', str(path)], check=True)
if __name__ == '__main__':
    unittest.main()
