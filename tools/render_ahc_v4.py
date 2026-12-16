#!/usr/bin/env python3
"""v4単一ファイル版を生成する。スニペットは sync_snippets.py で同期する。"""
from pathlib import Path
import argparse
import re

ROOT = Path(__file__).resolve().parents[1]
V4 = ROOT / 'heuristic/v4'


def strip_header(source):
    return re.sub(r'^\s*#\s*(?:pragma once|include[^\n]*)\s*\n', '', source, flags=re.M).strip() + '\n'


def render_base():
    source = (V4 / 'base.cpp.in').read_text()
    for key, path in [('COMMON BASE', ROOT / 'templates/common_base.hpp.in'),
                      ('COMMON DEBUG', ROOT / 'templates/common_debug.hpp.in'),
                      ('TIMER', V4 / 'timer.hpp'), ('RNG', ROOT / 'heuristic/rng.hpp')]:
        start = f'// BEGIN GENERATED {key}\n'
        end = f'// END GENERATED {key}\n'
        before, rest = source.split(start, 1)
        _, after = rest.split(end, 1)
        source = before + start + strip_header(path.read_text()) + end + after
    return source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true')
    parser.add_argument('--base-only', action='store_true', help='基本テンプレートのみ生成（既定、単独版との互換用）')
    args = parser.parse_args()
    base = render_base()
    path = V4 / 'base.cpp'
    if not path.exists() or path.read_text() != base:
        if args.check:
            print('未同期:', path.relative_to(ROOT))
            return 1
        path.write_text(base)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
