"""同じ例題をv4原本と統合版スニペットの両方に適用する。"""
import argparse
import json
from pathlib import Path
import re
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
V4 = ROOT / 'heuristic/v4'


def sources(*names):
    parser = argparse.ArgumentParser()
    parser.add_argument('--base-only', action='store_true', help='原本だけで検証する')
    args = parser.parse_args()
    subprocess.run([sys.executable, str(ROOT / 'tools/render_ahc_v4.py'), '--base-only', '--check'], check=True)
    base = (V4 / 'base.cpp').read_text()
    if args.base_only:
        return base, {name: (V4 / f'{name}.hpp').read_text().replace('#pragma once\n', '') for name in names}

    subprocess.run([sys.executable, str(ROOT / 'tools/sync_snippets.py'), '--check'], check=True)
    entries = json.loads((ROOT / 'snippets/cpp.code-snippets').read_text())

    def decode(name):
        return '\n'.join(re.sub(r'\\([\\$}])', r'\1', line) for line in entries[name]['body']) + '\n'

    expanded = decode('base')
    assert expanded == base
    return expanded, {name: decode(name) for name in names}


def example_base(base):
    # 通常関数に変更すると main の暗黙の return 0 が失われる。
    return base.replace('int main() {', 'int template_main() {', 1).replace(
        '    solve();\n}', '    solve();\n    return 0;\n}', 1)


def run(code, local=False):
    with tempfile.TemporaryDirectory() as directory:
        src, exe = Path(directory) / 'test.cpp', Path(directory) / 'test'
        src.write_text(code)
        subprocess.run(['g++', '-std=c++20', '-O1', '-Wall', '-Wextra', '-Werror',
                        '-fsanitize=undefined', '-fno-sanitize-recover=all',
                        *(['-DLOCAL'] if local else []), str(src), '-o', str(exe)], check=True)
        return subprocess.run([str(exe)], capture_output=True, text=True, check=True)
