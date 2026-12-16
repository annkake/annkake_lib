# Phase 2 — 探索のコード付き覚書

`ahc_v4` を展開し、問題固有の `State` / `Action` / `Answer` と関数を定義した後、solveの前に必要なスニペットを置く。完成した汎用エンジンではない。最大化（eval/gain/score）を標準とする。最小化なら比較方向を一貫して変更する。

| prefix | 役割 | 必要なもの |
|---|---|---|
| ahc_topk | 上位K候補をheapで管理 | State, Action.gain, enumerate_actions |
| ahc_hash | SplitMix64、座標hash | 標準整数型 |
| ahc_beam | 候補を評価してからStateをコピー | ahc_hash, State.eval/hash, Action, 遷移予測とapply_action, 完成判定・復元・採点 |
| ahc_playout | K候補を貪欲に完成、最良完成解を保持 | ahc_topk, State/Action, apply_action, 完成判定・復元・採点 |
| ahc_multistart | 乱数を混ぜた貪欲法の繰り返し | random_greedy, calc_score |

## 使う順序

```cpp
// 1. 入力・不変の前計算（グローバル可）
// 2. State, Action, 初期化・候補列挙・apply_action
// 3. calc_score, is_complete, make_answer
// 4. 必要なスニペットを展開して編集
// 5. solveで合法な初期解と比較
```

beam / playout / multistartには合法な完成解を `best` として渡す。時間切れのときも保持した解を返す。`is_complete` は合法な完成状態の判定で、単に候補がないこととは区別する。AHC037のように残りを直接接続できる場合は、問題に合わせて `make_answer` や `record` を変更する。公式採点指標の型は例では `ll`。浮動小数点を使うなら型やassertの比較を修正する。

## 覚えておくこと

- topk: K個揃うまで順位で枝刈りしない。上界が非増加ならbreak、そうでなければcontinue。現在の骨格は全列挙を行い、枝刈りは列挙・評価を一体化するときに入れる。
- hash: 座標や値など状態間で共通の意味を持つものを使う。XORは集合向け、加算は多重集合向け。順序・将来の遷移に必要な情報を含める。衝突の可能性は残る。
- beam: 差分eval/hash → sort → 重複除去 → resize → 選んだものだけコピー。終端状態は記録する。evalとscoreが異なる場合、同一hashの代表選択が将来の目的に適合することを確認し、必要なら枝刈り前の完成候補も記録する。
- playout: 候補をコピーして貪欲に完成。採用する初手と出力する完成解を別に保存。K=1専用関数や間隔で高速化する。
- multistart: 乱数は探索評価だけに混ぜ、最終解は真のスコアで比較。素朴な貪欲を初期bestにする。
- assert: 対応する部品に検査例を置く。重い全体再計算はLOCAL内、必須の更新はassert内に書かない。焼きなましのundo検査はPhase 3のSA覚書に配置。
- 時間: 共通timerの絶対deadlineを使う。列挙やsortなどの重い処理はチェック直後でも期限を超え得る。必要なら処理内部にもチェックを追加。

## 検証

`python3 tests/test_ahc_v4_phase2.py` は架空の小問題を使い、実際のVS Codeスニペットを展開して一緒にコンパイルする。上位Kの全ソートとの比較、差分hash/evalの再計算、重複経路・早期終端、期限切れのフォールバックなどを検査する。公式AHC037の性能テストではない。
