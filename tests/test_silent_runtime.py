"""Run with: python -m unittest discover -s tests -p test_silent_runtime.py -v.

Load function definitions without bootstrapping the iOS entity/timer loop.
These are host regressions, not a substitute for a v155 device check.
"""
import ast
from collections import namedtuple
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time
import types
import unittest
from unittest.mock import patch


Vec = namedtuple('Vec', 'x y z')
SOURCE = Path(__file__).resolve().parents[1] / 'python' / '0xposeidon_allyours.py'


class SilentRuntimeTests(unittest.TestCase):
    def setUp(self):
        tree = ast.parse(SOURCE.read_text(encoding='utf-8'))
        functions = [node for node in tree.body if isinstance(node, ast.FunctionDef)]
        self.ns = {}
        exec(compile(ast.Module(body=functions, type_ignores=[]), str(SOURCE), 'exec'), self.ns)
        self.cfg = [0.] * 100
        self.cfg[2], self.cfg[8], self.cfg[9], self.cfg[11] = 50., 200., 200., 100.
        self.cfg[13], self.cfg[14], self.cfg[47] = 0., 1., 1.
        self.cfg[42], self.cfg[54] = time.time(), 1.
        self.me = self.entity(1, Vec(0., 0., 0.))
        self.a = self.entity(2, Vec(0., 0., -100.))
        self.b = self.entity(3, Vec(0., 0., -200.))
        self.world = types.SimpleNamespace(
            entities={e.id: e for e in (self.me, self.a, self.b)}, player=lambda: self.me)
        self.rail = types.SimpleNamespace(weaponID=1)
        self.player = types.SimpleNamespace(entity=self.me)
        self.weapon = types.SimpleNamespace(_curRail=self.rail, holder=self.player)
        self.manager = types.SimpleNamespace(_weapon=self.weapon)
        self.player.GetComponent = lambda name: self.manager if name == 'WeaponManager' else None
        self.ns.update(BigWorld=self.world,
                       _PB_NRS={'sil': True, 'config': self.cfg},
                       _PB_SIL={'n': 0}, _PB_SIL_FRAME={},
                       _pb_aimcfg=lambda: self.cfg,
                       _pb_target_alive=lambda e: e.alive,
                       _pb_enemy=lambda me, e: int(e is not me),
                       _pb_vis=lambda me, e, cam: e.visible,
                       _pb_knocked=lambda e, cfg: e.knocked,
                       _pb_silent_point=lambda e, pos, bone: tuple(pos),
                       _pb_w2s_get=lambda: (1, lambda p: (100. + p.x, 100. + p.y)),
                       _pb_aim_screen=lambda p, w, h, metrics: p)
        self.math3d = types.SimpleNamespace(vector=Vec)
        self.module_patch = patch.dict(sys.modules, {
            'math3d': self.math3d, 'Globals': types.SimpleNamespace(player=self.player)})
        self.module_patch.start()
        self.addCleanup(self.module_patch.stop)

    @staticmethod
    def entity(eid, position):
        e = types.SimpleNamespace(id=eid, position=position, alive=True,
                                  visible=True, knocked=False, spaceID=1, hp=100)
        e.getViewPos = lambda: e.position
        return e

    def select(self):
        allc = [(e, e.knocked, e.visible, e.position, abs(e.position.z)) for e in (self.a, self.b)]
        cands = [(e, (100., 100.), (100., 90.), kn, vis, p, d) for e, kn, vis, p, d in allc]
        self.ns['_pb_silent'](self.me, cands, allc)

    def retarget(self):
        return self.ns['_pb_retarget_silent']()

    def test_360_selects_behind_camera_without_projection(self):
        self.ns['_pb_w2s_get'] = lambda: self.fail('360 must not require projection')
        self.select()
        self.assertIs(self.ns['_PB_SIL']['entity'], self.a)

    def test_regular_mode_enforces_fov(self):
        self.cfg[13] = 1.
        self.cfg[14] = 0.
        self.a.position = Vec(51., 0., -100.)
        self.b.position = Vec(50., 0., -200.)
        self.select()
        self.assertIs(self.ns['_PB_SIL']['entity'], self.b)
        self.b.position = Vec(51., 0., -200.)
        self.assertFalse(self.retarget())

    def test_regular_mode_keeps_fov_with_conflicting_360_and_target_flags(self):
        self.cfg[13] = self.cfg[14] = 1.
        self.cfg[48] = self.a.id
        self.a.position = Vec(51., 0., -100.)
        self.b.position = Vec(52., 0., -200.)
        self.select()
        self.assertIsNone(self.ns['_PB_SIL']['t'])

    def test_offscreen_point_is_rejected_even_with_large_fov(self):
        self.cfg[13], self.cfg[14], self.cfg[2] = 1., 0., 500.
        self.a.position = self.b.position = Vec(101., 0., -100.)
        self.select()
        self.assertIsNone(self.ns['_PB_SIL']['t'])

    def test_trigger_truth_table(self):
        self.me.camCtrlComp = types.SimpleNamespace(isScoped=False)
        for mode in range(4):
            self.cfg[1] = mode
            for scoped in (False, True):
                for firing in (False, True):
                    with self.subTest(mode=mode, scoped=scoped, firing=firing):
                        self.me.camCtrlComp.isScoped = scoped
                        self.rail._isFiring = firing
                        expected = (True, scoped, firing, scoped or firing)[mode]
                        self.assertEqual(self.ns['_pb_silent_trigger_allowed'](self.me, self.cfg), expected)

    def test_v155_scope_mode_is_recognized(self):
        self.cfg[1] = 1.
        constants = types.SimpleNamespace(OperateModeType=types.SimpleNamespace(SCOPE_SHOOT=7))
        sys.modules['Globals'].operateMode = 7
        with patch.dict(sys.modules, {'const': constants}):
            self.assertTrue(self.ns['_pb_silent_trigger_allowed'](self.me, self.cfg))
            sys.modules['Globals'].operateMode = 8
            self.assertFalse(self.ns['_pb_silent_trigger_allowed'](self.me, self.cfg))

    def test_trigger_release_stops_all_silent_modes_at_ray_use(self):
        original = (Vec(0., 0., 0.), Vec(1., 0., 0.))
        wrapped = self.ns['_pb_wray'](lambda owner, count, rail: iter((original,)))
        for normal, wide, selected in ((1., 0., 0.), (0., 1., 0.), (0., 1., self.a.id)):
            with self.subTest(normal=normal, selected=selected):
                self.cfg[13], self.cfg[14], self.cfg[48] = normal, wide, selected
                self.cfg[1] = 2.
                self.rail._isFiring = True
                self.select()
                before = self.ns['_PB_SIL']['n']
                self.rail._isFiring = False
                self.assertEqual(list(wrapped(None, 1, self.rail)), [original])
                self.assertIsNone(self.ns['_PB_SIL']['t'])
                self.assertEqual(self.ns['_PB_SIL']['n'], before)

    def test_fixed_bones_use_the_requested_joint_at_selection_and_ray_use(self):
        tree = ast.parse(SOURCE.read_text(encoding='utf-8'))
        actual_point = next(n for n in tree.body if isinstance(n, ast.FunctionDef) and n.name == '_pb_silent_point')
        exec(compile(ast.Module(body=[actual_point], type_ignores=[]), str(SOURCE), 'exec'), self.ns)
        joints = (Vec(10., 1., -100.), Vec(20., 2., -100.), Vec(30., 3., -100.))
        self.ns['_pb_head_pos'] = lambda entity, scale: joints[0]
        self.ns['_pb_boneworld'] = lambda entity, key: joints[{'chest': 1, 'pelvis': 2}[key]]
        for mode in range(3):
            with self.subTest(bone=mode):
                self.cfg[7] = mode
                self.select()
                self.assertEqual(self.ns['_PB_SIL']['bone'], mode)
                self.assertEqual(self.ns['_PB_SIL']['t'], tuple(joints[mode]))
                self.assertTrue(self.retarget())
                self.assertEqual(self.ns['_PB_SIL']['t'], tuple(joints[mode]))

    def test_dynamic_bone_uses_actual_joints_and_reselects_at_ray_use(self):
        self.cfg[13], self.cfg[14], self.cfg[7] = 1., 0., 3.
        self.b.alive = False
        joints = [Vec(40., 0., -100.), Vec(5., 0., -100.), Vec(20., 0., -100.)]
        self.ns['_pb_silent_point'] = lambda entity, pos, bone: tuple(joints[bone])
        self.select()
        self.assertEqual(self.ns['_PB_SIL']['bone'], 1)
        joints[:] = [Vec(1., 0., -100.), Vec(35., 0., -100.), Vec(45., 0., -100.)]
        self.assertTrue(self.retarget())
        self.assertEqual(self.ns['_PB_SIL']['bone'], 0)
        self.assertEqual(self.ns['_PB_SIL']['t'], tuple(joints[0]))

    def test_dynamic_360_uses_chest_when_projection_is_unavailable(self):
        self.cfg[7] = 3.
        self.ns['_pb_w2s_get'] = lambda: (0, None)
        self.select()
        self.assertEqual(self.ns['_PB_SIL']['bone'], 1)
        self.assertTrue(self.retarget())
        self.assertEqual(self.ns['_PB_SIL']['bone'], 1)

    def test_selected_player_change_applies_at_next_ray(self):
        self.select()
        self.cfg[48] = self.b.id
        self.assertTrue(self.retarget())
        self.assertIs(self.ns['_PB_SIL']['entity'], self.b)

    def test_distance_change_invalidates_cached_target(self):
        self.select()
        self.cfg[11] = 5.
        self.assertFalse(self.retarget())
        self.assertIsNone(self.ns['_PB_SIL']['t'])

    def test_visibility_and_knocked_changes_reselect(self):
        self.cfg[5] = self.cfg[6] = 1.
        self.select()
        self.a.visible = False
        self.assertTrue(self.retarget())
        self.assertIs(self.ns['_PB_SIL']['entity'], self.b)
        self.b.knocked = True
        self.assertFalse(self.retarget())

    def test_camera_origin_refreshes(self):
        self.select()
        self.me.position = Vec(10., 20., 30.)
        self.assertTrue(self.retarget())
        self.assertEqual(self.ns['_PB_SIL']['cam'], tuple(self.me.position))

    def test_disabling_settings_before_nrs_tick_stops_redirection(self):
        self.select()
        self.cfg[13] = self.cfg[14] = self.cfg[47] = 0.
        self.assertFalse(self.retarget())

    def test_expired_frame_and_replaced_local_are_rejected(self):
        self.select()
        self.ns['_PB_SIL_FRAME']['ts'] = time.time() - 1.
        self.assertFalse(self.retarget())
        self.select()
        old_me = self.me
        self.me = self.entity(1, old_me.position)
        self.assertFalse(self.retarget())

    def test_dead_or_removed_target_reselects(self):
        self.select()
        self.a.alive = False
        self.assertTrue(self.retarget())
        self.assertIs(self.ns['_PB_SIL']['entity'], self.b)
        del self.world.entities[self.b.id]
        self.assertFalse(self.retarget())

    def test_evaluator_in_neutral_module_is_hooked_once(self):
        module = types.ModuleType('poseidon_test_neutral_module')
        class PathSource:
            def getRayTrajectory(self):
                return (Vec(0., 0., 0.), Vec(1., 0., 0.))
        module.PathSource = PathSource
        with patch.dict(sys.modules, {module.__name__: module}):
            self.ns['_pb_nrs_install']()
            wrapped = PathSource.getRayTrajectory
            self.assertEqual(getattr(wrapped, '_pb_silent_version', None), 3)
            self.ns['_pb_nrs_install']()
            self.assertIs(PathSource.getRayTrajectory, wrapped)
            self.select()
            origin, direction = PathSource().getRayTrajectory()
            self.assertEqual(origin, Vec(0., 0., 0.))
            self.assertEqual(direction, Vec(0., 0., -1.))
            self.assertEqual(self.ns['_PB_NRS']['ray_calls'], 1)

    def test_generator_keeps_origin_and_redirects_direction(self):
        self.select()
        ray = iter((Vec(0., 0., 0.), Vec(1., 0., 0.)))
        result = list(self.ns['_pb_silgen'](ray, None, None, None, None, 0.))
        self.assertEqual(result, [Vec(0., 0., 0.), Vec(0., 0., -1.)])

    def test_disabled_wrapper_preserves_result(self):
        original = (Vec(0., 0., 0.), Vec(1., 0., 0.))
        self.ns['_PB_NRS']['sil'] = False
        wrapped = self.ns['_pb_wray'](lambda owner: original)
        self.assertIs(wrapped(None), original)

    def test_owner_check_accepts_current_local_rail(self):
        self.select()
        self.assertTrue(self.ns['_pb_owner_ray_valid'](self.rail))

    def test_owner_check_rejects_other_rail(self):
        self.select()
        self.assertFalse(self.ns['_pb_owner_ray_valid'](types.SimpleNamespace(weaponID=2)))

    def test_owner_check_rejects_expired_or_future_config(self):
        self.select()
        now = time.time()
        for timestamp in (now - 6., now + 6.):
            self.cfg[42] = timestamp
            self.assertFalse(self.ns['_pb_owner_ray_valid'](self.rail))


class NativeConfigIntegrationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = os.environ.get('CXX') or shutil.which('c++') or shutil.which('g++')
        if not compiler:
            raise unittest.SkipTest('C++17 compiler required for native config integration')
        cls.build = tempfile.TemporaryDirectory(prefix='poseidon-config-')
        cls.addClassCleanup(cls.build.cleanup)
        cls.fixture = Path(cls.build.name) / ('emit-config.exe' if os.name == 'nt' else 'emit-config')
        root = SOURCE.parents[1]
        subprocess.run([compiler, '-std=c++17', '-I' + str(root / 'src'),
                        str(root / 'tests' / 'emit_aim_config.cpp'),
                        str(root / 'src' / 'CheatConfig.cpp'), '-o', str(cls.fixture)], check=True)

    def config(self, mode, now, target_id=0):
        text = subprocess.check_output([str(self.fixture), str(mode), repr(now), str(target_id)], text=True)
        values = [float(value) for value in text.split()]
        self.assertEqual(len(values), 100)
        return values

    def test_epoch_and_large_target_ids_round_trip_exactly(self):
        for now in (1797372000.125, 1797379999.875, 1797380000.25):
            values = self.config(3, now, 123456789)
            self.assertEqual(values[42], now)
            self.assertEqual(int(values[48]), 123456789)
            self.assertEqual(values[54], 1.)

    def test_target_only_uses_silent_distance(self):
        values = self.config(3, time.time(), 3)
        self.assertEqual(values[13], 0.)
        self.assertEqual(values[14], 1.)
        self.assertEqual(values[11], 100.)

    def test_each_native_mode_redirects_with_production_owner_validation(self):
        for mode in (1, 2, 3):
            with self.subTest(mode=mode):
                runtime = SilentRuntimeTests()
                runtime.setUp()
                try:
                    now = time.time()
                    runtime.cfg = self.config(mode, now, runtime.b.id)
                    runtime.ns['_PB_NRS']['config'] = runtime.cfg
                    runtime.rail._isFiring = True
                    runtime.select()
                    original = (Vec(0., 0., 0.), Vec(1., 0., 0.))
                    wrapped = runtime.ns['_pb_wray'](lambda owner, count, rail: iter((original,)))
                    result = list(wrapped(None, 1, runtime.rail))
                    self.assertEqual(result, [(Vec(0., 0., 0.), Vec(0., 0., -1.))])
                    self.assertEqual(runtime.ns['_PB_SIL']['n'], 1)
                    expected = runtime.b if mode == 3 else runtime.a
                    self.assertIs(runtime.ns['_PB_SIL']['entity'], expected)
                finally:
                    runtime.doCleanups()


if __name__ == '__main__':
    unittest.main()
