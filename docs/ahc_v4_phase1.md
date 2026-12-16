# AHC v4 — Phase 1（軽量基本テンプレート）

## 目的

AHC037で学んだ実装方法を、理解して改変できる短いコードにする。
基本テンプレートには探索エンジンを入れず、必要な機能だけを追加する。共通マクロは `templates/common_base.hpp.in` から生成する。

## ファイルとprefix

| ファイル | 用途 | prefix |
|---|---|---|
| `heuristic/v4/base.cpp` | 単一ファイルの基本テンプレート | `ahc` / `mahc` / `ahc_v4` |
| `heuristic/v4/base.cpp.in` | 基本テンプレートの原本 | — |
| `templates/common_debug.hpp.in` | 共通debug（基本版に内蔵） | — |
| `heuristic/v4/timer.hpp` | 単独Timer（基本版に内蔵） | `ahc_timer` |
| `heuristic/rng.hpp` | 共通RNG原本 | `rng` / `RNG` |
| `heuristic/v4/best.hpp` | 最良完成解管理 | `ahc_best` |

`ahc_v4` と `ahc_best` は併用可能。基本テンプレートにTimer/RNGが既にあるので、`ahc_timer` や `rng` を重ねて展開しない。
従来のv3（`ahc_v3`）とv4を同じ翻訳単位に混ぜない。定義の重複を防ぐため、一つのスニペットは一度だけ展開する。

## 基本テンプレート

入力と不変の前計算はグローバル変数でもよい。State/Actionは必要になった時に定義する。`using Answer = vector<P>` は仮設定なので問題に合わせて変更する。
`input()`、`preprocess()`、`solve()` の3関数を置き、出力は `solve()` またはそこから呼ぶ関数で行う。

- `int` は32bit、`ll` は `long long`。コストや積は必要に応じて64bitにする。例：`1LL * a * b`。
- `chmin/chmax` は同じ型だけを受け付ける。混在型を使う際は範囲を確認したうえで明示的に変換する。
- `rep` / `rrep` / `drep` / `nfor` / `dfor` はALGOと同じ反復範囲。上端を一度だけ評価する。反復数はintに収まることが前提。反復中にコンテナのサイズを増減させない。
- `floor_div` / `ceil_div` は符号付き64bit整数を扱う。除数0と `LLONG_MIN / -1` は例外で拒否する。
- `endl` のマクロ置換は行わない。
- `INF/INF64` は便宜的な番兵値であり、任意の問題の上界ではない。
- `pq_min/pq_max` は通常の大小順で、独自の `operator<` を反転させると意味が逆になることに注意。
- ALGOと同じ基本マクロ・mint系を除く型エイリアスと[共通debug](templates.md#共通debug)を内蔵。`debug(x)` は変数名と値をstderrに出す。LOCAL未定義時には式も評価しない。
- `<bits/stdc++.h>` を用いるGCC系C++20向け。ACLは必要な問題で別途読み込む。

## 検査の方針

検査例は対応する探索スニペット内に置く。重い検査は `#ifdef LOCAL` で囲む。`assert` は `NDEBUG` で無効になるため、必須の副作用を書かない。浮動小数点の比較では許容誤差を使う。

## TimerとRNG

```cpp
// mainでreset済み。TIME_LIMITは問題に合わせて変更する。
while (timer.elapsed() < TIME_LIMIT) {
    int i = rng.uniform_int(0, N); // 0 <= i < N（N > 0）
    double u = rng.uniform01();   // [0, 1)
    // 1回の探索（残り時間を超えないように管理する）
}
```

全戦略で同じTimerを共有し、途中でresetしない。各戦略のdeadlineは絶対秒で渡す。
時計を見た直後に重い処理を始めると時間超過するので、安全マージンや処理内部の確認が必要。TIME_LIMITの初期値1.9は2秒制限向けの例。
RNGは既存 `heuristic/rng.hpp` と同じ固定初期値、棄却法、範囲の仕様を維持する。

## 最良解管理（基本は覚書の形）

```cpp
Answer best = initial_solution();
ll best_score = calc_score(best);
Answer ans = greedy();
if (chmax(best_score, calc_score(ans))) best = move(ans);
output(best);
```

最小化なら `calc_cost` と `chmin` に変更する。初期解は合法な完成解とする。上記は `solve()` 内にコメントとして収録済み。

## 最良解管理（ahc_best、任意）

`BestAnswer<Answer, Value>` は完成済みの合法解とその比較指標を保持する。合法性判定は呼び出し側の責任。
比較方向を `Goal::Minimize` / `Goal::Maximize` で明示する。

```cpp
// Answerは基本テンプレートで定義済み
BestAnswer<Answer> best(Goal::Minimize);

// 初期の合法解を必ず保存してから探索を開始する。
Answer initial = /* 問題固有の初期解 */ {};
ll initial_cost = 100; // 実際にはcalc_cost(initial)
best.consider(initial_cost, move(initial));

// 以下の処理は各探索戦略で共通。
Answer ans = /* 問題固有の合法解 */ {};
ll cost = 80; // 実際にはcalc_cost(ans)
best.consider(cost, move(ans));

// best.answerが存在することを確認して出力する。
assert(best.answer);
// output(*best.answer);
```

`consider` は同点を採用せず、不採用の場合はコピーもmoveもしない。採用時のみ `Answer` を保存する。番兵値に依存しない。
完成解の生成が重い場合は `if (best.improves(cost)) best.consider(cost, complete_solution(state));` のように先に比較する。
`best.value` は `best.answer` が存在するときだけ意味を持つ。`Value` は64bit整数が既定。浮動小数点ならNaNを比較対象に含めない。

探索用evalと出力の比較指標は区別する。AHC037では完成コストを最小化するが、別の問題では公式スコアを最大化することがある。

## 生成・テスト

パッケージルートから実行する。

```bash
python3 tools/sync_templates.py
python3 tools/sync_snippets.py
python3 tools/render_ahc_v4.py --base-only --check
python3 tests/test_ahc_v4_phase1.py --base-only
python3 tests/test_ahc_v4_phase1.py
```

各Phaseのテストは既定で統合版 `snippets/cpp.code-snippets` を展開する。`--base-only` ではC++原本を検証する。

## 次の段階

Phase 2: [探索スニペット](ahc_v4_phase2.md)（収録済み）。
Phase 3: [焼きなまし・詳細debug](ahc_v4_phase3.md)（収録済み）。
Extra: 木上ビーム等による高速化、二分木の焼きなまし。
