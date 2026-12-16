# annkake_lib

C++20向けのアルゴリズム・ヒューリスティック用ライブラリです。各アルゴリズムのヘッダーにはDoxygen形式の説明と使用例があります。

参照URL: https://github.com/annkake/annkake_lib

ライブラリ・テンプレート・使用例のコードには参照URLをコメントで記載しています。生成するC++スニペットにも引き継がれるため、提出コードへコピーする際はこのコメントを残してください。

```text
algo/                 アルゴリズムのヘッダー
  data_structure/     BIT・セグ木・遅延セグ木
  dp/                 桁DP・LIS
  graph/              グラフ・木・DSU・ダブリング
  math/               整数・剰余・行列
  string/             Trie・ハッシュ・次出現位置
  technique/          座標圧縮・ランレングス符号化
templates/            AtCoder / ICPCテンプレート・共通定義の原本
heuristic/            AHCの共通部品・開発版・単一ファイル提出版
snippets/             VS Code用C++スニペット
examples/cheats/       既存CheetCode（内容は維持）
docs/                 利用方法・API一覧・権利確認記録
provenance/           旧実装の出典・置換記録
LICENSES/             ライセンス条文
tools/                同期・生成・公開用ZIP作成
tests/                自動検証
dist/                 生成した公開用ZIP（Git対象外）
```

- [アルゴリズム一覧とAPI](docs/algorithms.md)
- [テンプレートとローカル実行](docs/templates.md)
- AHC v4 の[基本テンプレート](docs/ahc_v4_phase1.md)・[探索](docs/ahc_v4_phase2.md)・[焼きなましと詳細debug](docs/ahc_v4_phase3.md)
- [AHCコーディング規約](docs/ahc_coding_rules.md)
- [AHC v3の使い方](docs/heuristic.md)
- [公式スコア関数の取り込み](docs/official_score.md)
- [桁DPのtransitionとbase](docs/digit_dp.md)
- [ディレクトリ構成と旧パスとの対応](docs/layout.md)
- [GitHubへの公開手順](docs/publishing.md)
- [ライセンスの適用範囲](LICENSE) / [出典調査](docs/licensing.md)

## 利用

以下のコマンドはリポジトリのルートで実行します。公開用ZIPを展開した場合は展開先が同じルートになります。

```cpp
#include "algo/graph/dsu.hpp"
#include "algo/string/calc_next.hpp"

DSU dsu(5);
dsu.unite(0,2);
auto next = calc_next("abac");
```

AtCoder用は `templates/atcoder.cpp`、ICPC用は `templates/icpc.cpp`、AHC v4は `heuristic/v4/base.cpp` を使用します。従来のv3は `heuristic/submit.cpp` に残しています。

## C++スニペット

`snippets/cpp.code-snippets` をVS Codeのユーザースニペット用フォルダー、または公開先プロジェクトの `.vscode/` にコピーしてください。C++の `cpp.json` に内容をコピーすることもできます。

- `atcoder`（`ma` / `m`）と `icpc`（`ICPC`）は64bitのint・混在整数比較・LOCAL時のLocalOutputを使います。
- `ahc` / `mahc` / `ahc_v4` は軽量なv4です。intは32bit、chmin/chmaxは同一型で使い、LOCALでも解答はstdoutに出します。
- v4の最良解は `chmax` / `chmin` と `move` で保存します。`ahc_best` は任意です。TimerとRNGは内蔵済みなので `ahc_timer` と `rng` は別のコードで単独利用するときだけ展開します。
- v4の探索は問題固有の型・関数を補って使います。`ahc_beam` の前に `ahc_hash`、`ahc_playout` の前に `ahc_topk` を展開します。`ahc_multistart`、`ahc_sa` も必要に応じて追加できます。検査例は各探索内にあります。
- `ahc_v3` で従来版を展開できます。公式評価の全体例は `ahc_official`、接続部だけをv3に追加する場合は `ahc_official_bridge` です。接続部はv3の `Goal`・`BestOutput` に依存します。
- 乱数生成器だけを使う場合: `rng`（別名 `RNG`）。`#define int long long` にも対応します。
- ライブラリ: `dsu`、`digit_dp`、`calc_next` などファイル名と同じprefix。
- 関数・クラス定義はsolve/mainの外側へ挿入します。全prefixの対応表はAtCoder・ICPC・AHC v3の各テンプレート末尾にあります。
- ライブラリ用スニペットは `#include` を含みません。テンプレートが読み込む `<bits/stdc++.h>` を利用します。テンプレートを使わない場合は、標準ヘッダーを先に読み込むか、必要な `.hpp` を直接includeしてください。`algo/` のヘッダーは単独でも使えます。v4の探索用 `.hpp` は問題固有の定義を補って使う覚書です。
- `comb` の前に `mod_pow`、`modint` の前に `mod_inv` / `mod_pow` を各1回だけ挿入します。
- 定義は原本から生成します。スニペットファイルを直接編集する必要はありません。

## 共通debug

AtCoder・ICPC・AHC v3/v4 は共通の `debug` を内蔵しています。追加用の `ahc_debug` は廃止しました。v4でも `vs`、`vb`、`vvb`、`vvvl`、`vld`、`vvP` などの型エイリアスを使えます。

```cpp
vl score{1, 20, -300};
vvl board{{1, 20, -3}, {100, 2, 456}, {-99, 0, 8}};
debug(score);
debug(board);
```

`-DLOCAL` での標準エラー出力は次の形式です。

```text
[DEBUG] score = 1 20 -300
[DEBUG] board =
  1  20  -3
100   2 456
-99   0   8
```

`LOCAL` 未定義時は `debug(x)` と `AHC_DEBUG(enabled, x)` の引数を評価しません。常に表示するには `print_debug(x)` を使います。[複合型と配列の表示方法](docs/templates.md#共通debug) も参照してください。

## 更新と検証

マクロ・基礎型・コンテナ・グリッドの原本は `templates/common_base.hpp.in`、debugの原本は `templates/common_debug.hpp.in` です。v4本体は `heuristic/v4/base.cpp.in` を編集します。スニペットは統合版だけを使用してください。`test_snippets.py` は統合版から展開したコードでもPhase 1〜3の例題を検証します。

```sh
python3 tools/sync_templates.py
python3 tools/sync_snippets.py
python3 tools/sync_templates.py --check
python3 tools/sync_snippets.py --check
python3 tools/render_ahc_v4.py --base-only --check
python3 tests/test_ahc_v4_phase1.py --base-only
python3 tests/test_ahc_v4_phase2.py --base-only
python3 tests/test_ahc_v4_phase3.py --base-only
python3 tests/test_algo.py
python3 tests/test_snippets.py
python3 tests/test_templates.py
python3 tests/test_common_debug.py
python3 tests/test_rng.py
python3 tests/test_official_score.py
python3 tests/test_package.py
g++ -std=c++20 -O2 tests/heuristic_test.cpp -o /tmp/annkake_heuristic_test
/tmp/annkake_heuristic_test
```

## 公開用パッケージ

```sh
python3 tools/package.py
```

`dist/annkake_lib.zip` に公開対象だけを収録します。`../.local/notes/` と `../.local/reference/` は収録しません。ZIP内の `release-manifest.json` に収録ファイルとSHA-256を記録します。

非公開資料はリポジトリの外側にある `../.local/` に保持しています。防御用に `.gitignore` と `git archive` の設定でも `.local/` を除外します。

`examples/cheats/` は指定により公開パッケージへ含めますが、既存コードの個別の権利確認は今回行っていません。CC0の一括適用対象ではありません。
