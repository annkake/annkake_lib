// 参照URL: https://github.com/annkake/annkake_lib
#include <bits/stdc++.h>
using namespace std;

#define int long long

/*=========================================mint=======================================*/
const int mintMod = 998244353; // ここを変更
class mint
{
    int x;

public:
    mint(int x = 0) : x((x % mintMod + mintMod) % mintMod) {}
    int val() const { return x; } 
    mint operator-() const
    {
        return mint(-x);
    }
    mint &operator+=(const mint &a)
    {
        if ((x += a.x) >= mintMod)
            x -= mintMod;
        return *this;
    }
    mint &operator-=(const mint &a)
    {
        if ((x += mintMod - a.x) >= mintMod)
            x -= mintMod;
        return *this;
    }
    mint &operator*=(const mint &a)
    {
        (x *= a.x) %= mintMod;
        return *this;
    }
    mint operator+(const mint &a) const
    {
        mint res(*this);
        return res += a;
    }
    mint operator-(const mint &a) const
    {
        mint res(*this);
        return res -= a;
    }
    mint operator*(const mint &a) const
    {
        mint res(*this);
        return res *= a;
    }
    mint pow(int t) const
    {
        if (!t)
            return 1;
        mint a = pow(t >> 1);
        a *= a;
        if (t & 1)
            a *= *this;
        return a;
    }
    // for prime mod
    mint inv() const
    {
        return pow(mintMod - 2);
    }
    mint &operator/=(const mint &a)
    {
        return (*this) *= a.inv();
    }
    mint operator/(const mint &a) const
    {
        mint res(*this);
        return res /= a;
    }

    friend ostream &operator<<(ostream &os, const mint &m)
    {
        os << m.x;
        return os;
    }
    friend istream &operator>>(istream &is, mint &m)
    {
        int v;
        is >> v;
        m = mint(v);
        return is;
    }
};
/*========================================================================================*/

// BEGIN GENERATED COMMON
// 参照URL: https://github.com/annkake/annkake_lib
// ALGO・ICPC・AHC共通。整数型・比較・出力の方針は別管理。
using ll = long long;
using ull = unsigned long long;
using P = pair<int, int>;
template<class T> using vc = vector<T>;
template<class T> using vv = vector<vector<T>>;
using vl = vc<int>;
using vvl = vv<int>;
using vP = vc<P>;
using ld = long double;
using bl = bool;
using vvvl = vv<vl>;
using vvvvl = vv<vvl>;
using vs = vc<string>;
using vvs = vv<string>;
using vb = vc<bl>;
using vvb = vv<bl>;
using vvvb = vv<vb>;
using vld = vc<ld>;
using vvld = vv<ld>;
using vvvld = vv<vld>;
using vvP = vc<vP>;
using vvvP = vv<vP>;
constexpr int64_t MOD1 = 1000000007, MOD2 = 998244353;
constexpr int INF = sizeof(int) >= 8 ? static_cast<int>(2'000'000'000'000'000'000LL) : (1 << 30);
constexpr int64_t INF64 = 1LL << 60;

// 上端は一度だけ評価。rrep: 1..n、drep: n-1..0、dfor: s-1..n。
#define rep(i, n) for (int i = 0, i##_end = static_cast<int>(n); i < i##_end; ++i)
#define rrep(i, n) for (int i = 0, i##_end = static_cast<int>(n); i < i##_end && (++i, true); )
#define drep(i, n) for (int i = max(0, static_cast<int>(n)); i > 0 && (--i, true); )
#define nfor(i, s, n) for (int i = (s), i##_end = (n); i < i##_end; ++i)
#define dfor(i, s, n) for (int i = (s), i##_end = (n); i > i##_end && (--i, true); )
#define all(v) (v).begin(), (v).end()
#define rall(v) (v).rbegin(), (v).rend()
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
#define eps 1e-9
#define PI acos(-1)
#define popcount(x) __builtin_popcountll(static_cast<ull>(x))
#define fix(n) (cout << fixed << setprecision(n))
#define YES (cout << "Yes\n")
#define NO (cout << "No\n")
#define YN { cout << "Yes\n"; } else { cout << "No\n"; } // if (ok) YN;
#define dame (cout << "-1\n")

constexpr string_view DIR = "DRUL";
constexpr array<int, 4> di{1, 0, -1, 0}, dj{0, 1, 0, -1};
inline bool out_grid(int i, int j, int h, int w) {
    return i < 0 || i >= h || j < 0 || j >= w;
}

template<class T> using pq_min = priority_queue<T, vector<T>, greater<T>>;
template<class T> using pq_max = priority_queue<T, vector<T>>;
template<class T> using set_asc = set<T>;
template<class T> using set_desc = set<T, greater<T>>;
#define floor_div(a, b) template_detail::divide((a), (b), false)
#define ceil_div(a, b) template_detail::divide((a), (b), true)
// ALGO・ICPC・AHC v3 用の追加定義。原本は templates/common.hpp.in。
#ifdef LOCAL
#define endl "\n"
// main 内で sync_with_stdio(false) の後に生成する。
// 通常終了時、両ストリームを元の cerr へ順番にまとめて表示する。
class LocalOutput {
    ostringstream out, err;
    streambuf *old_out, *old_err;
public:
    LocalOutput()
        : old_out(cout.rdbuf(out.rdbuf())), old_err(cerr.rdbuf(err.rdbuf())) {}
    ~LocalOutput() {
        cout.flush();
        cerr.flush();
        cout.rdbuf(old_out);
        cerr.rdbuf(old_err);
        const auto errors = err.str(), answers = out.str();
        cerr << "[cerr]\n" << errors;
        if (!errors.empty() && errors.back() != '\n') cerr << '\n';
        cerr << "[cout]\n" << answers;
        if (!answers.empty() && answers.back() != '\n') cerr << '\n';
        cerr.flush();
    }
    LocalOutput(const LocalOutput&) = delete;
    LocalOutput& operator=(const LocalOutput&) = delete;
};
#endif

// 異なる整数型はテンプレートの int にそろえて比較する。
template<class A, class B>
requires (is_integral_v<A> && is_integral_v<B> && !is_same_v<A, B>)
int max(A a, B b) {
    return std::max<int>(static_cast<int>(a), static_cast<int>(b));
}
template<class A, class B>
requires (is_integral_v<A> && is_integral_v<B> && !is_same_v<A, B>)
int min(A a, B b) {
    return std::min<int>(static_cast<int>(a), static_cast<int>(b));
}
template<class T, class U>
requires (is_integral_v<T> && is_integral_v<U>)
bool chmax(T& x, U y) {
    int a = static_cast<int>(x), b = static_cast<int>(y);
    if (a >= b) return false;
    x = static_cast<T>(b);
    return true;
}
template<class T, class U>
requires (is_integral_v<T> && is_integral_v<U>)
bool chmin(T& x, U y) {
    int a = static_cast<int>(x), b = static_cast<int>(y);
    if (a <= b) return false;
    x = static_cast<T>(b);
    return true;
}
// 浮動小数点など、同じ非整数型での既存の使い方も維持する。
template<class T> requires (!is_integral_v<T>)
bool chmax(T& x, const T& y) { if (x < y) { x = y; return true; } return false; }
template<class T> requires (!is_integral_v<T>)
bool chmin(T& x, const T& y) { if (y < x) { x = y; return true; } return false; }

template <class T>
istream &operator>>(istream &s, vector<T> &v)
{
    for (auto &e : v)
        s >> e;
    return s;
}
template <class T>
ostream &operator<<(ostream &s, const vector<T> &v)
{
    for (auto &e : v)
        s << e << ' ';
    return s;
}
template <class T, class U>
ostream &operator<<(ostream &s, const pair<T, U> &p)
{
    s << p.first << ' ' << p.second;
    return s;
}

// 参照URL: https://github.com/annkake/annkake_lib
// ALGO / AHC 共通。標準ヘッダーの後に展開する。stdoutは変更しない。
namespace debug_detail {
template<class T> struct SeqDepth : std::integral_constant<unsigned, 0> {};
template<class T, class A> struct SeqDepth<std::vector<T,A>>
    : std::integral_constant<unsigned, 1 + SeqDepth<T>::value> {};
template<class T, std::size_t N> struct SeqDepth<std::array<T,N>>
    : std::integral_constant<unsigned, 1 + SeqDepth<T>::value> {};
template<class T, std::size_t N> struct SeqDepth<T[N]>
    : std::integral_constant<unsigned, std::is_same_v<std::remove_cv_t<T>, char> ? 0 : 1 + SeqDepth<T>::value> {};
template<class T> constexpr auto depth = SeqDepth<std::remove_cvref_t<T>>::value;

template<class T> struct IsOptional : std::false_type {};
template<class T> struct IsOptional<std::optional<T>> : std::true_type {};
template<class T> struct IsVariant : std::false_type {};
template<class... T> struct IsVariant<std::variant<T...>> : std::true_type {};

// 複合型の要素も再帰表示する（matrixのセルにも使う）。
template<class T> void print_value(std::ostream& os, const T& x) {
    using V = std::remove_cvref_t<T>;
    if constexpr (requires { x.val(); }) print_value(os, x.val());
    else if constexpr (std::is_convertible_v<const T&, std::string_view>) os << std::string_view(x);
    else if constexpr (requires { x.debug_fields(); }) print_value(os, x.debug_fields());
    else if constexpr (IsOptional<V>::value) {
        if (x) { os << "some("; print_value(os, *x); os << ')'; }
        else os << "nullopt";
    } else if constexpr (IsVariant<V>::value) {
        os << "variant#" << x.index() << '(';
        std::visit([&](const auto& a) { print_value(os, a); }, x);
        os << ')';
    } else if constexpr (depth<T> == 0 && requires { std::tuple_size<V>::value; }) {
        os << '(';
        bool first = true;
        std::apply([&](const auto&... a) {
            ((os << (first ? "" : ", "), first = false, print_value(os, a)), ...);
        }, x);
        os << ')';
    } else if constexpr (requires { std::begin(x); std::end(x); }) {
        os << '{';
        bool first = true;
        for (const auto& a : x) {
            if (!first) os << ", ";
            first = false;
            print_value(os, a);
        }
        os << '}';
    } else if constexpr (requires { os << x; }) os << x;
    else os << "<表示不可: debug_fields() または operator<< が必要>";
}

template<class T> void print_sequence(std::ostream& os, const T& x) {
    bool first = true;
    for (const auto& a : x) {
        if (!first) os << ' ';
        first = false;
        print_value(os, a);
    }
    os << '\n';
}

template<class T> void print_matrix(std::ostream& os, const T& x) {
    std::vector<std::vector<std::string>> cells;
    std::size_t width = 0;
    for (const auto& row : x) {
        auto& dst = cells.emplace_back();
        for (const auto& a : row) {
            std::ostringstream ss;
            ss.flags(os.flags()); ss.precision(os.precision()); ss.imbue(os.getloc());
            print_value(ss, a);
            dst.push_back(ss.str());
            width = std::max(width, dst.back().size());
        }
    }
    for (const auto& row : cells) {
        bool first = true;
        for (const auto& cell : row) {
            if (!first) os << ' ';
            first = false;
            os << std::string(width - cell.size(), ' ') << cell;
        }
        os << '\n';
    }
}
} // namespace debug_detail

// 従来の呼び出し方も維持する。
template<class T> void debug_print_value(std::ostream& os, const T& x) {
    debug_detail::print_value(os, x);
}
template<class T> void print_debug(const T& x, std::ostream& os = std::cerr) {
    if constexpr (debug_detail::depth<T> == 1) debug_detail::print_sequence(os, x);
    else if constexpr (debug_detail::depth<T> == 2) debug_detail::print_matrix(os, x);
    else { debug_print_value(os, x); os << '\n'; }
}
template<class T> void debug_named(const char* name, const T& x) {
    std::cerr << "[DEBUG] " << name << " =";
    if constexpr (debug_detail::depth<T> == 2) std::cerr << '\n';
    else std::cerr << ' ';
    print_debug(x);
}
#ifdef LOCAL
#define debug(expr) do { debug_named(#expr, (expr)); } while (false)
#define AHC_DEBUG(enabled, expr) do { if (enabled) { debug(expr); } } while (false)
#else
#define debug(expr) do {} while (false)
#define AHC_DEBUG(enabled, expr) do {} while (false)
#endif

namespace template_detail {
inline int divide(int a, int b, bool upward) {
    if (b == 0) throw domain_error("division by zero");
    if (a == numeric_limits<int>::min() && b == -1)
        throw overflow_error("integer division overflow");
    int q = a / b, r = a % b;
    if (r != 0) {
        if (upward) q += ((r > 0) == (b > 0));
        else q -= ((r > 0) != (b > 0));
    }
    return q;
}
}

// ICPC用の自前mintは共通定義の前で定義する。
using vmint = vc<mint>;
using vvmint = vv<mint>;
using vvvmint = vv<vmint>;
// END GENERATED COMMON

bool solve()
{
    /*終了条件*/
    return false;

    return true;
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
#ifdef LOCAL
    LocalOutput local_output;
#endif
    while (solve());
    return 0;
}

// BEGIN GENERATED SNIPPET INDEX
// C++スニペット prefix対応表（原本: snippets/cpp.code-snippets）
// 更新: python3 tools/sync_snippets.py
// 関数・クラス定義はsolve/mainの外へ展開する。依存prefixは先に各1回だけ挿入。
// ライブラリ用はincludeなし。テンプレートの<bits/stdc++.h>を前提とする。
// 通常は一覧の先頭prefixを使う。括弧内は別名。
// atcoder (ma, m)                : AtCoder用テンプレート（ACL使用）
// icpc (ICPC)                    : ICPC用テンプレート（ACL不要）
// ahc (mahc, ahc_v4)             : AHC v4（Timer・RNG・共通debug内蔵）
// ahc_v3                         : AHC v3（従来の単一ファイル版）
// ahc_official                   : AHC v3の公式スコア接続例（case Bの入出力は問題ごとに変更）
// bit                            : 0始まりのFenwick木による加算と区間和。
// lazy_segtree                   : 遅延評価セグメント木と加算/代入×和/最小値の4構成。
// segtree (seg)                  : 一点更新・区間最小値の反復型セグメント木。
// digit_dp (digitDP)             : dp[桁数][小さいことが確定したか] の構成を保つ桁DPテンプレート。
// lis                            : 最長増加部分列のインデックスを復元する（狭義・広義を選択可能）。
// bfs                            : 無重みグラフの単一始点最短距離。
// dfs                            : 明示的なスタックによる深さ優先探索。
// dijkstra                       : 非負重みグラフのDijkstra法。
// doubling                       : 各頂点からの一意な遷移を二分持ち上げで繰り返す。
// dsu                            : 経路圧縮とサイズによる併合を使う素集合データ構造。
// euler_tour                     : 木のDFS訪問順・オイラー巡回順と部分木の半開区間。
// floyd (warshall)               : Floyd法による全点対最短距離。
// lca (LCA)                      : 二分持ち上げによる木の最近共通祖先。
// scc                            : 反復DFSによる強連結成分分解と縮約DAG。
// comb (comv)                    : 階乗テーブルによる二項係数の剰余計算。 / 先に: mod_pow
// div_ceil (ceil)                : 符号付き整数除算の切り上げ。
// div_floor (floor)              : 符号付き整数除算の切り下げ。
// divisors                       : 正の約数の昇順列挙。
// ext_gcd (extGCD)               : 拡張Euclid法によるBezout係数。
// factor (PFD)                   : 試し割りによる素因数分解。
// gcd (GCD)                      : 非負の最大公約数。
// gf2                            : GF(2)上の連立一次方程式と行列ランク。
// mat_pow (matrixpow)            : 正方行列の剰余べき乗。
// mod_inv                        : 拡張Euclid法による剰余逆元。
// mod_pow (modpow)               : 二分累乗による剰余べき乗。
// modint                         : コンパイル時に法を指定する剰余整数型。 / 先に: mod_inv, mod_pow
// prime_sieve (isprime)          : エラトステネスの篩による素数判定表。
// sieve                          : 最小素因数表による繰り返し素因数分解。
// calc_next                      : 各位置以降で小文字英字が最初に出現する位置を前計算する。
// rolling_hash (Hash)            : 2つの法を使う文字列のローリングハッシュ。
// trie (Trie)                    : 小文字英字のTrieと共有接頭辞長の検索。
// compress (Compress)            : 任意の比較可能な値の座標圧縮。
// rle (runlength)                : 文字列のランレングス符号化と復元。
// ahc_official_bridge            : 公式スコアと最良解の接続（ahc_v3の共通部が必要）
// rng (RNG)                      : AHCの乱数生成器（単独版・intのlong long置換に対応）
// ahc_best                       : 最良完成解の保持（任意）
// ahc_timer                      : 単独Timer（v4本体には内蔵済み）
// ahc_hash                       : SplitMix64と差分hash
// ahc_topk                       : 上位K候補の覚書
// ahc_beam                       : コピー遅延型ビームの覚書 / 先に: ahc_hash
// ahc_playout                    : 貪欲プレイアウトの覚書 / 先に: ahc_topk
// ahc_multistart                 : 多スタートの覚書
// ahc_sa                         : 焼きなまし・差分更新・undoの覚書
// END GENERATED SNIPPET INDEX
