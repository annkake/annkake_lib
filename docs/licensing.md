# 旧コードの出典調査・置換記録

確認日: 2026-10-17（日本時間）。対象はALGOの28ファイル。所有者から「出典の記載がないものにも他所からのコピーがある」との回答を得たため、出典不明を自作とは扱っていません。

## 実施内容と適用範囲

28個の旧実装を除去し、一般的なアルゴリズム仕様に基づく今回の置換実装へ変更しました。旧ファイルと新ファイルの対応、旧ファイルのSHA-256、元々あったURLは [algo_originals.json](../provenance/algo_originals.json) に残しています。旧コードそのものは調査資料として再収録していません。

置換実装は所有者の指定によりCC0-1.0を適用します。これは今回作成した部分について放棄可能な権利に限る宣言です。以前の転載コードをCC0へ変更したとの主張や、外部コードの権利を処分する宣言ではありません。

旧実装と参照ページを確認してから置換しており、クリーンルーム手続きを実施したものではありません。名称変更・整形・書き換えだけで第三者の権利問題が必ず解消されるとも判断していません。第三者由来の保護される表現が残存すると分かった場合は、その部分の利用許諾確認または除去が必要です。

## 出典URLがあった旧ファイル

| 旧ファイル | 記載されていた参照先 | 今回確認できたこと | 処置 |
|---|---|---|---|
| `Graph/Warshall` | [記録されたURL](https://qiita.com/okaryo/items/8e6cd73f8a676b7a5d75) | 記事を閲覧。記事本文で個別のライセンス表示は確認できず。Qiita規約には登録ユーザー間のコード利用許諾条項があるが、CC0再配布への同意として扱わない。 | 旧実装を除去し置換 |
| `Math/Comv` | [記録されたURL](https://drken1215.hatenablog.com/entry/2018/06/08/210000) | 記事を閲覧。確認した本文にライセンス・自由利用の明示は見つからず。サイト全体・著者の別途許諾まで否定するものではない。 | 旧実装を除去し置換 |
| `Math/fast_PFD` | [記録されたURL](https://qiita.com/drken/items/3beb679e54266f20ab63) | 記事を閲覧。記事本文で個別のライセンス表示は確認できず。Qiita規約には登録ユーザー間のコード利用許諾条項があるが、CC0再配布への同意として扱わない。 | 旧実装を除去し置換 |
| `Math/isPrime` | [記録されたURL](https://qiita.com/drken/items/3beb679e54266f20ab63) | 記事を閲覧。記事本文で個別のライセンス表示は確認できず。Qiita規約には登録ユーザー間のコード利用許諾条項があるが、CC0再配布への同意として扱わない。 | 旧実装を除去し置換 |
| `String/Hash` | [記録されたURL](https://atcoder.jp/contests/abc287/submissions/73642738) | ブラウズツールでは提出ページを取得できず。著者・ライセンス・所有者本人の提出かは未確認。 | 旧実装を除去し置換 |
| `String/Trie` | [記録されたURL](https://atcoder.jp/contests/abc287/submissions/73648581) | ブラウズツールでは提出ページを取得できず。著者・ライセンス・所有者本人の提出かは未確認。 | 旧実装を除去し置換 |

その他の22ファイルは出典の記載がなく、元の著者・条件を確認できませんでした。同様に旧実装を除去して置換し、旧版を許諾済みとする表示は付けていません。

## 参照した一次情報

- [Qiita利用規約](https://qiita.com/terms): 投稿コードについて登録ユーザー間の利用許諾条項があります。「自由にCC0へ再ライセンスできる」という確認には用いていません。
- [Qiitaコミュニティガイドライン](https://help.qiita.com/ja/articles/qiita-community-guideline): 他者のソースコード等の掲載では権利者の許諾や配布条件に従う旨が示されています。
- [AtCoderのコンテストルール](https://info.atcoder.jp/overview/contest/rules): ライセンス上利用可能なコードの利用に関する説明があります。公開ページにあることだけを利用許可の証拠とはしていません。
- [CC0の公式説明](https://creativecommons.org/publicdomain/zero/1.0/) / [法的条項](https://creativecommons.org/publicdomain/zero/1.0/legalcode): 放棄できる権利の範囲に限って適用するものです。第三者の権利を消すものではありません。
- [AtCoder LibraryのLICENSE](https://github.com/atcoder/ac-library/blob/master/LICENSE): ACL自体はCC0-1.0です。他のユーザーの提出やブログにこの条件が自動的に適用されるわけではありません。今回の置換実装にACLのソースは同梱していません。

## 今回未解消の範囲

- `examples/cheats/`（旧CheetCode）、`templates/`、`../.local/notes/`、AHC、その他の既存ファイルは今回の権利確認・CC0適用対象外です。ライブラリ全体が権利確認済みになったという意味ではありません。
- 作業環境で履歴を参照できるGitリポジトリは確認できませんでした。公開先に以前のコミット、配布物、別ブランチがある場合、それらの転載コードは今回の置換では除去されません。
- 不明な旧版の著者からの個別許諾取得は行っていません。追加の出典が分かればこの記録を更新してください。

この文書は実施した調査と変更の記録であり、法的適合やAtCoderでの利用可否を保証するものではありません。

## 今回追加した外部実装

- `algo/dp/lis.hpp`: Ryo Suzuki (Reputeless) 氏の [最長増加部分列 (LIS)](https://zenn.dev/reputeless/books/standard-cpp-for-competitive-programming/viewer/lis) に由来する `LIS<Strict,Type>` の復元実装。既存 `CheetCode/DP/Other/LIS.cpp` の関数部分から移植し、関数の処理・名前を維持しています。main・入出力例を外し、ヘッダー化して使用例を追加しました。CheetCode原本は変更していません。
- [書籍トップ](https://zenn.dev/reputeless/books/standard-cpp-for-competitive-programming) で記事中のソースコードをCC0-1.0とする表記を確認（2026-10-17）。コードの利用・改変・再配布の許諾を確認できた追加実装として扱い、本文の説明文までCC0と推定していません。記事ページの本文コードはブラウズツールで取得できなかったため、最新本文との一致までは確認していません。
- `algo/graph/euler_tour.hpp`、`algo/graph/doubling.hpp`、`algo/data_structure/lazy_segtree.hpp` は今回作成した追加実装です。遅延セグ木はACL本体をコピーせず、同種の設定関数を使う反復ではない再帰型の実装にしています。
- `DataStructure/lazy_segtree.md` は提供された設定例の参考資料です。記載のAtCoder提出について個別の許諾を確認したものではなく、今回のCC0宣言の対象外です。元のMarkdownは変更していません。

## calc_nextとスニペットの整備（2026-10-17）

`algo/string/calc_next.hpp` の追加前実装も出典不明との指定を受け、旧コードを除去しました。今回の実装は、文字の出現位置が最初の候補になる開始位置の区間を前向きに埋めます。逆順に行をコピーしていた旧実装の本体・コメントは引き継いでいません。旧ファイルのSHA-256は [calc_next_provenance.json](../provenance/calc_next.json) に記録しています。今回作成した部分はCC0-1.0の対象に追加します。既に旧実装を閲覧しているので、クリーンルーム手続きや旧版の許諾確認を実施したという意味ではありません。

`snippets/cpp.code-snippets` は現行ライブラリ・テンプレートから再生成し、古い転載実装のbodyを置き換えました。対応する原本のない旧custom_hashは削除しました。スニペットにしたことで適用ライセンスが変わるわけではなく、LISは原著者のCC0条件、テンプレートは従来の権利確認範囲を維持します。

## ディレクトリ整理後の公開範囲

Notesは `../.local/notes/`、参考資料は `../.local/reference/` に移し、公開用パッケージから除外しました。CheetCodeは所有者の指定で `examples/cheats/` として公開対象に含めますが、内容や個別の利用許諾の確認状態は変更していません。これらをCC0に再ライセンスしたという意味ではありません。

出典記録は `provenance/`、CC0条文は `LICENSES/` に移しました。履歴上の旧名は旧名として残しています。配置変更によるライセンス適用範囲の拡大はありません。

## 公式スコア接続テンプレートの追加

ユーザー提供のahc_patch_v4を統合し、[取り込み元とSHA-256](../provenance/official_score_import.json) を記録しました。変換元の指定は [AHC071 A](https://atcoder.jp/contests/ahc071/tasks/ahc071_a) です。問題ページ・公式ツールの本文をブラウズツールで取得できず、配布条件は未確認です。同梱例の形式はローカルAHC070ツールと対応し、指定のAHC071とは異なりました。ローカルAHC070のRust製visと30ケースの採点一致を確認し、参照元とバイナリのSHA-256を記録しています。`examples/official_score/` と `heuristic/official_bridge.hpp`、それらを含む生成物・スニペットへCC0を一括適用していません。原本の配布条件が確認できた時点で必要なライセンス表示を追加する対象として残しています。

## AHC v4

提供された `ahc_v4_phase4` の[取り込み元とSHA-256](../provenance/ahc_v4_import.json) を記録しました。
`heuristic/v4/`、`templates/common_base.hpp.in`、生成ツール、テスト、解説・コーディング規約と統合版スニペットは公開用ZIPの収録対象です。
乱数生成器は提供版と一致した既存の `heuristic/rng.hpp` を使用しています。単独配布用JSONは照合のみに使いました。
提供物の個別の許諾・第三者由来の部分は未確認です。今回の統合でCC0の適用範囲は拡大せず、生成物にも各原本の扱いを引き継ぎます。

## 共通debug

`templates/common_debug.hpp.in` は提供された `ahc_debug_update` の同名ファイルを使用しています。`aliases.in` にある型エイリアスは `templates/common_base.hpp.in` に移しました。共通原本と生成物に対するライセンスの扱いは従来のテンプレートと同じです。
