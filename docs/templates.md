# テンプレート（C++20）

- `rep(i,n)`: 0〜n-1、`rrep(i,n)`: 1〜n、`drep(i,n)`: n-1〜0。n <= 0 はいずれも0回です。
- `nfor(i,s,n)`: s〜n-1、`dfor(i,s,n)`: s-1〜n。上下限が逆転している場合は0回です。境界式は一度だけ評価します。境界値は `int` で表現できる整数を指定してください。
- `popcount(x)`: 64bit整数の立っているビット数。
- `floor_div(a,b)` / `ceil_div(a,b)`: 符号付き整数の除算の切り下げ／切り上げ。負の除数にも対応します。ゼロ除算と結果の範囲外は例外にします。標準の `std::floor` / `std::ceil` と衝突しない名前です。
- `fix(n)`: `cout << fixed << setprecision(n)`。
- `pq_max<T>` / `pq_min<T>`: `top()` が最大／最小になる優先度付きキュー。旧 `pq` / `pq_g` は置き換えてください。
- `ll` は `long long`、`vl` の要素型は各テンプレートの `int` です。

| テンプレート | int | 整数のchmin/chmax | LOCAL時の出力 |
|---|---|---|---|
| AtCoder・ICPC | 64bit | 混在型対応 | LocalOutput |
| AHC v3（`ahc_v3`） | 32bit | 32bitに変換して比較 | LocalOutput |
| AHC v4（`ahc` / `mahc` / `ahc_v4`） | 32bit | 同一型のみ | 解答はstdout、debugはstderr |

[v4](ahc_v4_phase1.md) は標準のmin/maxとendlを使います。共通の型エイリアスには `vs` / `vvs`、`vb` / `vvb` / `vvvb`、`vvvl` / `vvvvl`、`vld` / `vvld` / `vvvld`、`vvP` / `vvvP` も含みます。v4はACLに依存せず、mint系の型を定義しません。

## 共通debug

全テンプレートに内蔵しています。`debug(x)` は `[DEBUG] x = 値` を標準エラーに出し、式を渡すと式そのものを値の前に表示します。`AHC_DEBUG(enabled, x)` は条件が真のときだけ表示します。`LOCAL` 未定義時は、どちらも条件式を含むすべての引数を評価しません。

- `vector`・`array`・C配列は、一次元なら空白区切り、二次元なら変数名の行に続けて1行ずつ表示します。全セルを文字列に変換し、最長のセルに合わせて右揃えします。長さの異なる行や空行も扱えます。文字列はそのまま表示します。幅は `std::string::size()` のバイト数で測るため、全角文字を含むと端末上で列がずれる場合があります。
- 三次元以上や構造体の中の配列は波括弧で再帰表示します。pair・tupleは丸括弧、set・mapは波括弧です。optional・variant・`debug_fields()`・`val()` にも対応します。
- `print_debug(x, os)` は名前を付けず、同じ配列書式で出力します。出力先を省略すると `cerr` です。`debug_print_value(os, x)` は複合型の要素と同じ形式で、末尾の改行を付けずに出力します。両関数は `LOCAL` に依存しません。

```cpp
vvl grid{{1, -20}, {}, {300}};
debug(grid);
debug(grid[0]);
```

```text
[DEBUG] grid =
  1 -20

300
[DEBUG] grid[0] = 1 -20
```

## ローカル実行と出力分離（AtCoder・ICPC・AHC v3）

```sh
g++ -std=c++20 -O2 -DLOCAL templates/atcoder.cpp -o a.out
./a.out < input.txt
```

`LOCAL` 指定時はC++内で出力を保持し、通常終了時に `[cerr]`、`[cout]` の順で元の標準エラーへまとめて表示します。Pythonの実行は不要です。各ストリーム内の順序は保持します。大量の出力はメモリを使用し、異常終了時は表示されない場合があります。対話型問題では `LocalOutput` の生成を外してください。

`LOCAL` 指定時のみ `#define endl "\n"` を定義します。未指定時は標準の `std::endl` を使い、出力の分離も行いません。提出時は `-DLOCAL` を外してください。

## 異なる整数型の比較（AtCoder・ICPC・AHC v3）

`max(a,b)` / `min(a,b)` は異なる整数型をテンプレートの `int` に変換して比較します。同型の値や明示的な `std::max` / `std::min` は標準関数が処理します。`chmax` / `chmin` は整数を同様に変換して比較し、更新の有無を返します。変換先と代入先に値が収まることが前提です。同じ非整数型同士の `chmax` / `chmin` も利用できます。

**v3の既知の制約**　整数の `chmax` / `chmin` と異なる整数型の `max` / `min` は、64bitの値も比較時に32bitへ切り詰めます。範囲を超えるスコアには同じ64bit型同士で直接比較してください。

ACL の配列の戻り値は `auto z = z_algorithm(s);` のように受け取ります。

## 共通定義の管理

マクロ・基礎型・コンテナ・グリッドの原本は `templates/common_base.hpp.in` です。debugの原本は `templates/common_debug.hpp.in` です。AtCoder・ICPC・v3の追加定義は `templates/common.hpp.in` で管理します。この3種は生成範囲外のsolveやmainを保持します。

v4は `heuristic/v4/base.cpp.in` に共通定義・debug・Timer・RNGを組み込んで `heuristic/v4/base.cpp` 全体を生成します。原本の修正後は次のコマンドで同期します。

```sh
python3 tools/sync_templates.py
python3 tools/sync_snippets.py
python3 tools/sync_templates.py --check
python3 tools/sync_snippets.py --check
python3 tests/test_templates.py
python3 tests/test_common_debug.py
```

提出用ファイルには定義を展開済みなので、提出時の追加ヘッダーは不要です。

- `floor_div` / `ceil_div` の引数はAtCoder・ICPC・v3では各テンプレートの `int`、v4では `ll` の範囲内で指定してください。
- `INF` はAtCoder・ICPCが `2'000'000'000'000'000'000LL`、AHCが `1 << 30` です。`INF64` は双方で `1LL << 60` です。
- 方向文字列は `DIR`（`string_view`）に統一しました。`di` / `dj` は `constexpr array<int,4>` で、添字で参照できます。
- `YES` / `NO` / `YN` / `dame` は改行のみで、flushを行いません。
- AHC v3でもALGOと同じ型エイリアス・入出力補助・マクロを利用できます。`mint` / `vmint` / `vvmint` / `vvvmint` はACLが使える場合のみ定義します。ICPCは自前mintを使います。
- AHC v3の探索機能は従来どおり `ahc` 名前空間にあります。

## ライブラリ用スニペットのヘッダー

ライブラリ用スニペットは `#include` と `#pragma once` を取り除いて生成します。AtCoder / ICPC / AHCの各テンプレートが `<bits/stdc++.h>` を読み込むので、追加時に標準ヘッダーが重複しません。テンプレート自身のincludeは維持します。スニペットをテンプレート以外へ展開する場合は必要な標準ヘッダーを先に読み込んでください。単独include用の `algo/` 内のヘッダーは従来どおり必要なincludeを保持します。
