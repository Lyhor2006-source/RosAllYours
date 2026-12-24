"""Check native X-Ray remains enabled; OS capture visibility is not tested here."""
import ast
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import types
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]


class XRayRecordingChecks(unittest.TestCase):
    def test_native_sync_is_not_paused_and_does_not_hook_screenshots(self):
        source = ROOT / 'python' / '0xposeidon_allyours.py'
        tree = ast.parse(source.read_text(encoding='utf-8'))
        definitions = [node for node in tree.body if isinstance(node, (ast.FunctionDef, ast.ClassDef))]
        runtime = {}
        exec(compile(ast.Module(body=definitions, type_ignores=[]), str(source), 'exec'), runtime)
        calls = []
        runtime['_PB_XRAY'] = types.SimpleNamespace(sync=lambda *args: calls.append(args))
        runtime['_PB_XRAY_PAUSE_UNTIL'] = float('inf')
        shot = lambda: 'image'
        module = types.SimpleNamespace(screenshot=shot)
        config = [0.] * 100
        config[68] = 1.
        local = object()
        entities = {}
        with patch.dict(sys.modules, {'render': module}):
            runtime['_pb_xray_sync'](config, local, entities)
            self.assertIs(module.screenshot, shot)
        self.assertEqual(calls, [(config, local, entities)])

    def test_production_config_matrix(self):
        compiler = os.environ.get('CXX') or shutil.which('c++') or shutil.which('g++')
        if not compiler:
            self.skipTest('C++17 compiler required')
        with tempfile.TemporaryDirectory(prefix='poseidon-xray-') as directory:
            executable = Path(directory) / ('check.exe' if os.name == 'nt' else 'check')
            subprocess.run([compiler, '-std=c++17', '-I' + str(ROOT / 'src'),
                            str(ROOT / 'tests' / 'xray_capture_check.cpp'),
                            str(ROOT / 'src' / 'CheatConfig.cpp'), '-o', str(executable)], check=True)
            subprocess.run([str(executable)], check=True)


if __name__ == '__main__':
    unittest.main()
