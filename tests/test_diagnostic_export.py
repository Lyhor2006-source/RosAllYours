"""Exercise the production native reader with a trace larger than 8 KiB."""
import json
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class DiagnosticExportTests(unittest.TestCase):
    def test_complete_trace_and_explicit_limit(self):
        with tempfile.TemporaryDirectory() as directory:
            directory = Path(directory)
            source = directory / 'check.cpp'
            executable = directory / ('check.exe' if os.name == 'nt' else 'check')
            source.write_text('''#include "DiagnosticFile.h"
#include <iostream>
int main(int argc, char** argv) {
    std::string output;
    const size_t limit = argc > 2 ? std::stoull(argv[2]) : 1024 * 1024;
    const bool found = Poseidon::AppendDiagnosticFile(output, "[movement-state.json]", argv[1], limit);
    std::cout << output;
    return found ? 0 : 3;
}
''')
            subprocess.run(['g++', '-std=c++17', '-I' + str(ROOT / 'src'),
                            str(source), '-o', str(executable)], check=True)
            trace = directory / 'trace.json'
            document = {'code': 'a' * 30000, 'requests': [{'result': False}, {'result': True}]}
            trace.write_text(json.dumps(document))
            result = subprocess.run([str(executable), str(trace)], check=True,
                                    capture_output=True, text=True)
            self.assertEqual(json.loads(result.stdout.split('\n', 1)[1]), document)
            capped = subprocess.run([str(executable), str(trace), '8192'], check=True,
                                    capture_output=True, text=True)
            self.assertIn('[export truncated after 8192 bytes;', capped.stdout)
            exact = subprocess.run([str(executable), str(trace), str(trace.stat().st_size)],
                                   check=True, capture_output=True, text=True)
            self.assertEqual(exact.stdout, result.stdout)
            for path in (directory / 'missing.json', directory / 'empty.json'):
                if path.name == 'empty.json':
                    path.write_text('')
                missing = subprocess.run([str(executable), str(path)], capture_output=True, text=True)
                self.assertEqual(missing.returncode, 3)
                self.assertEqual(missing.stdout, '')


if __name__ == '__main__':
    unittest.main()
