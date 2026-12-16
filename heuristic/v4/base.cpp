// 参照URL: https://github.com/annkake/annkake_lib
// AHC v4: 実装の覚書。必要なスニペットを追加・編集する。
#include <bits/stdc++.h>
using namespace std;

// BEGIN GENERATED COMMON BASE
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
constexpr ll MOD1 = 1000000007, MOD2 = 998244353;
constexpr int INF = sizeof(int) >= 8 ? static_cast<int>(2'000'000'000'000'000'000LL) : (1 << 30);
constexpr ll INF64 = 1LL << 60;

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
// END GENERATED COMMON BASE

static_assert(sizeof(int) == 4); // AHCではintを64bit化しない

// 符号付き整数の切り下げ・切り上げ（64bitまで）。
namespace template_detail {
inline ll divide(ll a, ll b, bool upward) {
    if (b == 0) throw domain_error("division by zero");
    if (a == LLONG_MIN && b == -1) throw overflow_error("integer division overflow");
    ll q = a / b, r = a % b;
    if (r != 0) q += upward ? ((r > 0) == (b > 0)) : -((r > 0) != (b > 0));
    return q;
}
}

template<class T> bool chmin(T& x, const T& y) {
    if (y < x) { x = y; return true; }
    return false;
}
template<class T> bool chmax(T& x, const T& y) {
    if (x < y) { x = y; return true; }
    return false;
}

// BEGIN GENERATED COMMON DEBUG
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
// END GENERATED COMMON DEBUG

// BEGIN GENERATED TIMER
// 参照URL: https://github.com/annkake/annkake_lib
// 全戦略で共有する。deadlineはresetからの絶対秒数。
struct Timer {
    using Clock = std::chrono::steady_clock;
    Clock::time_point start = Clock::now();
    void reset() { start = Clock::now(); }
    double elapsed() const {
        return std::chrono::duration<double>(Clock::now() - start).count();
    }
};
// END GENERATED TIMER
// BEGIN GENERATED RNG
// 参照URL: https://github.com/annkake/annkake_lib
/**
 * @file rng.hpp
 * @brief AHC共通部から単独利用できるようにしたxorshift128乱数生成器。
 * @details 状態は固定幅の符号なし整数で保持する。整数の一様分布は棄却法で剰余の偏りを除く。
 * 各操作は期待O(1)、空間O(1)。既定の初期状態では毎回同じ列を生成する。
 * uniform_intの区間は[lo,hi)。intをlong longに置き換えた環境でも利用できる。
 * 標準ヘッダーはintのマクロ定義より前に読み込むこと。
 * @note 既存AHCコードと同じライセンス範囲。docs/licensing.mdを参照。
 * @par 使用例
 * @code{.cpp}
 * RNG rng;
 * int index = rng.uniform_int(0, 10); // 0以上10未満
 * double probability = rng.uniform01(); // [0,1)
 * double positive = rng.uniform01_open(); // (0,1)、logの引数にも使える
 * std::uint64_t bits = rng.next_u64();
 * (void)index; (void)probability; (void)positive; (void)bits;
 * @endcode
 */
struct RNG {
    std::uint32_t x = 123456789, y = 362436069, z = 521288629, w = 88675123;

    std::uint32_t next_u32() {
        std::uint32_t t = x ^ (x << 11);
        x = y; y = z; z = w;
        return w = (w ^ (w >> 19)) ^ (t ^ (t >> 8));
    }
    std::uint64_t next_u64() {
        const std::uint64_t high = next_u32();
        return (high << 32) | next_u32();
    }
    std::uint32_t uniform_u32(std::uint32_t bound) {
        if (!bound) throw std::invalid_argument("乱数範囲が空");
        const std::uint32_t threshold = static_cast<std::uint32_t>(-bound) % bound;
        for (;;) {
            auto value = next_u32();
            if (value >= threshold) return value % bound;
        }
    }
    std::uint64_t uniform_u64(std::uint64_t bound) {
        if (!bound) throw std::invalid_argument("乱数範囲が空");
        const std::uint64_t threshold = static_cast<std::uint64_t>(-bound) % bound;
        for (;;) {
            auto value = next_u64();
            if (value >= threshold) return value % bound;
        }
    }
    int uniform_int(int lo, int hi) {
        if (lo >= hi) throw std::invalid_argument("乱数の上下限が不正");
        // 符号付きのhi-loは64bitの両端付近でオーバーフローするため計算しない。
        const std::uint64_t width = static_cast<std::uint64_t>(hi) - static_cast<std::uint64_t>(lo);
        return static_cast<int>(static_cast<__int128>(lo) + uniform_u64(width));
    }
    double uniform01() { return next_u32() * (1.0 / 4294967296.0); }
    double uniform01_open() { return (next_u32() + 0.5) * (1.0 / 4294967296.0); }
};
// END GENERATED RNG

constexpr double TIME_LIMIT = 1.9; // 問題に合わせて変更する
Timer timer;
RNG rng;

// 入力・不変の前計算
void input() {}
void preprocess() {}

// 問題に合わせて変更（例: vector<int>, vector<Edge>）
using Answer = vector<P>;

// 覚書: initial_solution / calc_score / greedy / output を実装する。
// eval・gain・scoreは最大化、costは最小化。合法な完成解で比較する。
void solve() {
    // Answer best = initial_solution();
    // ll best_score = calc_score(best);
    // Answer ans = greedy(); // beam_search(), greedy_playout(), SAなど
    // if (chmax(best_score, calc_score(ans))) best = move(ans);
    // output(best);
    // cost最小化なら calc_cost と chmin に置き換える。
}

int main() {
    timer.reset();
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    input();
    preprocess();
    solve();
}
