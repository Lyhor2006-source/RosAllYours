import ast
from collections import namedtuple
from pathlib import Path
import sys
import types
import unittest
from unittest.mock import patch


class ModelScaleTests(unittest.TestCase):
    def test_verified_appearance_paths_and_scale_restoration(self):
        source = Path(__file__).resolve().parents[1] / 'python' / '0xposeidon_allyours.py'
        functions = [node for node in ast.parse(source.read_text(encoding='utf-8')).body
                     if isinstance(node, ast.FunctionDef) and
                     node.name in {'_pb_scale_components', '_pb_same_scale', '_pb_restore_model_scale',
                                   '_pb_clear_model_scales', '_pb_sync_model_scales', '_pb_try_model_scale'}]
        state = {'_PB_MODEL_SCALES': {}, '_PB_MODEL_SCALE_LAST_TICK': None,
                 '_PB_MODEL_SCALE_SESSION_STARTED': 10.,
                 '_pb_target_alive': lambda entity: True}
        exec(compile(ast.Module(body=functions, type_ignores=[]), str(source), 'exec'), state)

        Vector = namedtuple('Vector', 'x y z')

        class PlayerTPAppear:
            pass

        class PlayerFPAppear:
            pass

        def attach(entity, cls, baseline):
            appearance = cls()
            transform = types.SimpleNamespace(localScale=Vector(*baseline))
            appearance.gameObject = types.SimpleNamespace(entity=entity, transform=transform)
            return appearance, transform

        local, enemy = types.SimpleNamespace(), types.SimpleNamespace()
        local.appear, player_tp = attach(local, PlayerTPAppear, (1, 1, 1))
        enemy.appear, enemy_tp = attach(enemy, PlayerTPAppear, (1, 2, 1))
        first, player_fp = attach(local, PlayerFPAppear, (1, 1, 1))
        game = types.SimpleNamespace(player=types.SimpleNamespace(GetComponent=lambda name: first))
        modules = {'Globals': game,
                   'player.appearance.PlayerTPAppear': types.SimpleNamespace(PlayerTPAppear=PlayerTPAppear),
                   'player.appearance.PlayerFPAppear': types.SimpleNamespace(PlayerFPAppear=PlayerFPAppear)}
        config = [0.] * 100
        config[42], config[70], config[71] = 10., 1.5, .5
        sync = state['_pb_sync_model_scales']
        with patch.dict(sys.modules, modules):
            config[42] = 9.9
            sync(config, local, {1: enemy}, 10.)
            self.assertEqual(enemy_tp.localScale, (1, 2, 1))
            self.assertEqual(player_tp.localScale, (1, 1, 1))
            config[42] = 10.
            sync(config, local, {1: enemy}, 10.)
            self.assertEqual(enemy_tp.localScale, (1.5, 3., 1.5))
            self.assertEqual(player_tp.localScale, (.5, .5, .5))
            self.assertEqual(player_fp.localScale, (.5, .5, .5))
            sync(config, local, {1: enemy}, 10.5)
            self.assertEqual(enemy_tp.localScale, (1.5, 3., 1.5))

            config[70] = 4.
            sync(config, local, {1: enemy}, 10.75)
            self.assertEqual(enemy_tp.localScale, (4., 8., 4.))

            # A replaced appearance releases the previous transform.
            enemy.appear, replacement = attach(enemy, PlayerTPAppear, (2, 2, 2))
            sync(config, local, {1: enemy}, 11.)
            self.assertEqual(enemy_tp.localScale, (1., 2., 1.))
            self.assertEqual(replacement.localScale, (8., 8., 8.))

            config[70] = 1.
            sync(config, local, {1: enemy}, 11.5)
            self.assertEqual(replacement.localScale, (2., 2., 2.))
            player_fp.localScale = Vector(4, 4, 4)
            sync(config, local, {1: enemy}, 16.)
            self.assertEqual(player_tp.localScale, (1., 1., 1.))
            self.assertEqual(player_fp.localScale, (4., 4., 4.))
            self.assertFalse(state['_PB_MODEL_SCALES'])

            class PartialWriteTransform:
                def __init__(self, raise_on_write):
                    self.value = Vector(1, 2, 1)
                    self.raise_on_write = raise_on_write

                @property
                def localScale(self):
                    return self.value

                @localScale.setter
                def localScale(self, value):
                    if value.x > 1:
                        self.value = Vector(value.x, self.value.y, self.value.z)
                        if self.raise_on_write:
                            raise ValueError('partial write')
                    else:
                        self.value = value

            config[42], config[70], config[71] = 17., 2., 1.
            for raise_on_write, now in ((True, 17.), (False, 17.5)):
                with self.subTest(raise_on_write=raise_on_write):
                    transform = PartialWriteTransform(raise_on_write)
                    enemy.appear.gameObject.transform = transform
                    sync(config, local, {1: enemy}, now)
                    self.assertEqual(transform.localScale, (1, 2, 1))
                    self.assertFalse(state['_PB_MODEL_SCALES'])
