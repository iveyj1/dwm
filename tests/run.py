#!/usr/bin/env python3
"""Test command entry without X or real applications."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class Run(unittest.TestCase):
    def run_command(self, command, status=0, wrapper=True):
        with tempfile.TemporaryDirectory() as directory:
            tmp = Path(directory)
            home = tmp / 'home with spaces'
            home.mkdir()
            menu = tmp / ('dmenu-font' if wrapper else 'dmenu')
            menu.write_text('#!/bin/sh\nprintf "%s\\n" "$INPUT"\nexit "$STATUS"\n')
            menu.chmod(0o755)
            env = dict(os.environ, PATH=str(tmp), HOME=str(home),
                       INPUT=command, STATUS=str(status))
            result = subprocess.run(['/bin/sh', str(ROOT / 'dwm-run')],
                                    cwd=tmp, env=env, capture_output=True,
                                    text=True, timeout=5)
            output = home / 'result'
            return result, output.read_text() if output.exists() else None

    def test_shell_command_and_home(self):
        for wrapper in (True, False):
            result, output = self.run_command(
                'test "$PWD" = "$HOME" && printf "%s" "hello world" > result',
                wrapper=wrapper)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(output, 'hello world')

    def test_cancel_and_blank(self):
        for command, status in [('printf bad > result', 1), ('', 0), ('  \t', 0)]:
            result, output = self.run_command(command, status)
            self.assertEqual(result.returncode, 0)
            self.assertIsNone(output)

    def test_no_interactive_stdin(self):
        result, output = self.run_command('read value || printf eof > result')
        self.assertEqual(result.returncode, 0)
        self.assertEqual(output, 'eof')


if __name__ == '__main__':
    unittest.main()
