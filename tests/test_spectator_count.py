import ast
from pathlib import Path
import sys
import types
import unittest
from unittest.mock import patch


class SpectatorCountTests(unittest.TestCase):
    def test_v155_panel_callback_and_player_lifecycle(self):
        path = Path(__file__).resolve().parents[1] / 'python' / '0xposeidon_allyours.py'
        tree = ast.parse(path.read_text(encoding='utf-8'))
        names = {'_pb_install_spectator_hook', '_pb_spectator_count', '_pb_empty'}
        methods = [node for node in tree.body if isinstance(node, ast.FunctionDef) and node.name in names]
        player = types.SimpleNamespace(spaceID=7)
        world = types.SimpleNamespace(player=lambda: player)
        state = {'BigWorld': world, '_PB_SPEC_REPORT': [None], '_PB_EMPTY': True,
                 '_PB_SPEC_LAST_HOOK_CHECK': None,
                 '_pb_gameplay_player': lambda entity: True}
        exec(compile(ast.Module(body=methods, type_ignores=[]), str(path), 'exec'), state)
        count = state['_pb_spectator_count']
        self.assertEqual(count(player), 0)

        class UIPanelMain:
            def onObserversCntChanged(self, count):
                return count

        module = types.SimpleNamespace(UIPanelMain=UIPanelMain)
        with patch.dict(sys.modules, {'ui.UIBattlegroundsInGame': module}):
            install = state['_pb_install_spectator_hook']
            install(10.)
            hooked = UIPanelMain.onObserversCntChanged
            install(11.)
            self.assertIs(UIPanelMain.onObserversCntChanged, hooked)
            replacement = type('ReloadedPanel', (), {'onObserversCntChanged': lambda self, count: count})
            module.UIPanelMain = replacement
            install(11.5)
            self.assertFalse(getattr(replacement.onObserversCntChanged, '_pb_spectator_hook', False))
            install(12.)
            self.assertTrue(replacement.onObserversCntChanged._pb_spectator_hook)
            panel = UIPanelMain()
            self.assertEqual(panel.onObserversCntChanged(count=3), 3)
            self.assertEqual(count(player), 3)
            panel.onObserversCntChanged(-1)
            self.assertEqual(count(player), 3)
            panel.onObserversCntChanged(0)
            self.assertEqual(count(player), 0)
            panel.onObserversCntChanged(5)
            player.spaceID = 8
            self.assertEqual(count(player), 0)
            panel.onObserversCntChanged(4)
            state['_pb_empty']()
            self.assertEqual(count(player), 0)
            panel.onObserversCntChanged(2)
            player = types.SimpleNamespace(spaceID=8)
            self.assertEqual(count(player), 0)
