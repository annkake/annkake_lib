#!/usr/bin/env python3
"""生成済みの各テンプレートで共通aliasとdebugの書式・出力先を検証する。"""
from pathlib import Path
import re
import subprocess
import sys

from ahc_v4_cases import run

ROOT = Path(__file__).resolve().parents[1]

BODY = r'''
    static_assert(is_same_v<vvs, vector<vs>> && is_same_v<vvvb, vector<vvb>>);
    static_assert(is_same_v<vvvvl, vector<vvvl>> && is_same_v<vvvld, vector<vvld>>);
    static_assert(is_same_v<vvvP, vector<vvP>> && is_same_v<vvP, vector<vP>>);
    static_assert(is_same_v<vb, vector<bool>> && is_same_v<vld, vector<long double>>);
    static_assert(is_same_v<vl, vector<int>> && is_same_v<P, pair<int, int>>);

    int side = 0, checks = 0;
    debug(++side);
    AHC_DEBUG(++checks == 0, ++side);
    AHC_DEBUG(true, side);
#ifdef LOCAL
    assert(side == 1 && checks == 1);
#else
    assert(side == 0 && checks == 0);
#endif
    vl a{1,20,-300,4};
    vvl b{{1,20,-3},{100,2,456},{-99,0,8}};
    [[maybe_unused]] array<array<int,2>,2> c{{{1,-12},{123,4}}};
    [[maybe_unused]] int d[2][2] = {{1,2},{-999,4}};
    vb e{true,false};
    vvb f{{true},{false,true},{}};
    vs words{"a","bc"};
    vP pairs{{1,2},{3,4}};
    vvvl cube{{{1,2}},{{3}}};
    [[maybe_unused]] array<int,2> row{-1,2};
    [[maybe_unused]] int raw[]{7,8};
    [[maybe_unused]] optional<int> opt = 4;
    variant<int,string> value = string("ok");
    set<int> keys{2,1};
    map<int,string> names{{1,"one"},{2,"two"}};
    struct S {
        vl data{1,2};
        auto debug_fields() const { return tie(data); }
    };
    debug(a); debug(b); debug(c); debug(d); debug(e); debug(f);
    debug(row); debug(raw); debug(words); debug("hello");
    debug(vl{}); debug(vvl{}); debug(cube);
    debug(pairs); debug(make_tuple(1, "two")); debug(keys); debug(names);
    debug(opt); debug(optional<int>{}); debug(value); debug(S{});
#ifdef int
    debug(mint(42));
#endif
    // 明示呼び出しはLOCALに依存しない。表示幅は書式適用後の全セルで決める。
    ostringstream out;
    out << fixed << setprecision(2);
    print_debug(vvld{{1.5L,-12.25L},{0},{}}, out);
    debug_print_value(out, make_pair(3,4));
    assert(out.str() == "  1.50 -12.25\n  0.00\n\n(3, 4)");
    print_debug(a);
    cout << "answer\n";
'''

EXPECTED = """[DEBUG] ++side = 1
[DEBUG] side = 1
[DEBUG] a = 1 20 -300 4
[DEBUG] b =
  1  20  -3
100   2 456
-99   0   8
[DEBUG] c =
  1 -12
123   4
[DEBUG] d =
   1    2
-999    4
[DEBUG] e = 1 0
[DEBUG] f =
1
0 1

[DEBUG] row = -1 2
[DEBUG] raw = 7 8
[DEBUG] words = a bc
[DEBUG] "hello" = hello
[DEBUG] vl{} =\x20
[DEBUG] vvl{} =
[DEBUG] cube = {{{1, 2}}, {{3}}}
[DEBUG] pairs = (1, 2) (3, 4)
[DEBUG] make_tuple(1, "two") = (1, two)
[DEBUG] keys = {1, 2}
[DEBUG] names = {(1, one), (2, two)}
[DEBUG] opt = some(4)
[DEBUG] optional<int>{} = nullopt
[DEBUG] value = variant#1(ok)
[DEBUG] S{} = ({1, 2})
"""


def main():
    subprocess.run([sys.executable, str(ROOT / 'tools/sync_templates.py'), '--check'], check=True)
    templates = [('heuristic/v4/base.cpp', 4), ('templates/icpc.cpp', 8)]
    acl = subprocess.run(['g++', '-std=c++20', '-x', 'c++', '-fsyntax-only', '-'],
                         input='#include <atcoder/all>\n', text=True, capture_output=True)
    if acl.returncode == 0:
        templates.append(('templates/atcoder.cpp', 8))
    else:
        print('SKIP AtCoder (ACL unavailable)')
    for path, width in templates:
        # 元のmainとLocalOutputをそのまま実行するため、solveの冒頭に例題を挿入。
        body = f'\n    static_assert(sizeof(int) == {width});\n' + BODY
        source, count = re.subn(r'(?:void|bool) solve\(\)\s*\{', lambda m: m[0] + body,
                                (ROOT / path).read_text())
        assert count == 1, path
        for local in (False, True):
            result = run(source, local)
            stderr = EXPECTED if local else ''
            if local and width == 8:
                stderr += '[DEBUG] mint(42) = 42\n'
            stderr += '1 20 -300 4\n'
            stdout = 'answer\n'
            if local and width == 8:
                stderr = '[cerr]\n' + stderr + '[cout]\n' + stdout
                stdout = ''
            assert result.stdout == stdout, (path, result.stdout)
            assert result.stderr == stderr, (path, result.stderr)
            print(path, 'LOCAL' if local else 'release', 'OK')


if __name__ == '__main__':
    main()
