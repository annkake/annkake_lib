# Phase 3 — 焼きなまし・詳細debug

`ahc_v4` の上に必要なものだけ追加する。探索骨格は問題ごとに編集する覚書。

| prefix | 内容 | 依存 |
|---|---|---|
| `ahc_sa` | 焼きなまし・温度・差分更新・undo・最良解保存 | State, Move, Answer, 下記の関数 |
| `ahc` / `mahc` / `ahc_v4` | 共通debugを含む基本テンプレート | 追加展開不要 |

## 焼きなまし

- 合法な完成解から開始。探索用evalは整数または小数。
- `random_move(state)` は合法な近傍を `optional<Move>` で返す。合法手なしなら `nullopt`（一時的に無効な乱数近傍なら再抽選）。
- `apply_move(state, move)` は差分更新してUndoを返す。`undo_move(state, move, backup)` で復元。
- eval最大化。delta = new_eval - old_eval。改善・同点は採用、悪化は exp(delta/T) の確率で採用。
- `calc_state_score(s)` は最終比較指標（例ではll）。`calc_score(make_answer(s))` と一致させ、可能なら差分更新。探索用evalと同じとは限らない。
- 最良完成解を別保存し、期限で返す。

```cpp
Answer ans = simulated_annealing(initial_state, best, T0, T1, TIME_LIMIT);
if (chmax(best_score, calc_score(ans))) best = move(ans);
```

T0/T1は正の有限値（通常T0>=T1）。評価値の悪化量に合わせる。温度比が極端でない範囲で調整する。共通timerの絶対deadlineを使う。重い近傍生成・採点が期限を超えないよう余裕を持つ。最終scoreが小数なら型を変更、cost最小化なら比較方向を統一する。採用率や近傍別の改善量はstderrに記録する。

## 検査（SAスニペット内）

- apply後：evalと全再計算の一致、必要ならhash、合法性。小数のevalは絶対・相対誤差を考慮（例: `abs(a-b) <= 1e-9 * max({1.0, abs(a), abs(b)})`、許容誤差は問題に合わせる）。
- undo後：全可変情報の復元。`debug_snapshot()` は `tuple{board, eval, hash, cache}` のような値コピー（tieは不可）。小数evalも古い値を保存して復元する。
- 採用操作もapply→undoの往復テストで検査する。重い検査はLOCAL内、assertに必須の副作用を書かない。

## 詳細debug

[共通debug](templates.md#共通debug) は基本テンプレートに内蔵。`debug(x)` はLOCAL時に変数名と値をstderrに出す。stdoutは変更しない。非LOCALでは引数も評価しない。

```cpp
struct State {
    vector<int> board;
    double eval;
    auto debug_fields() const { return tie(board, eval); } // 表示用なので参照可
};
State state{{1, 20}, 3.5};
debug(state);       // [DEBUG] state = ({1, 20}, 3.5)
debug(state.board); // [DEBUG] state.board = 1 20
```

optional・variantにも対応。priority_queueの中身を表示するには、コピーを取り、要素をvectorなどに移して表示する。

## テスト

`python3 tests/test_ahc_v4_phase3.py` は架空の小問題でLOCAL/非LOCAL、小数eval、64bit score、棄却時の最良完成解保存、期限切れ、全近傍の復元、詳細debugを検査する。コメントの再計算・snapshot検査も例題に合わせて有効化する。実際のAHC035のスコア・速度検証ではない。
