#!/usr/bin/env python3
"""Phase 1: 単体・展開後・型安全・乱数・最良解・出力分離を検証。"""
from ahc_v4_cases import ROOT, V4, example_base, run, sources

BODY = r'''
struct Tracked {
    static inline int copies = 0, moves = 0;
    int id;
    explicit Tracked(int id): id(id) {}
    Tracked(const Tracked& a): id(a.id) { ++copies; }
    Tracked(Tracked&& a): id(a.id) { ++moves; }
};
template<class T, class U>
concept CanChmin = requires(T& a, U b) { chmin(a, b); };
template<class T, class U>
concept CanChmax = requires(T& a, U b) { chmax(a, b); };
template<class T, class U>
concept CanMinMax = requires(T a, U b) { min(a, b); max(a, b); };
static_assert(CanChmin<ll, ll> && !CanChmin<int, ll>);
static_assert(CanChmax<ll, ll> && !CanChmax<ll, int>);
static_assert(CanMinMax<ll, ll> && !CanMinMax<ll, int>);
#ifdef endl
#error v4 must leave endl unchanged
#endif
static_assert(sizeof(int) == 4);
int main() {
    ll cost = 4'000'000'000LL;
    assert(chmin(cost, 3'000'000'000LL));
    assert(chmax(cost, 5'000'000'000LL));
    assert(!chmin(cost, 6'000'000'000LL));
    assert(cost == 5'000'000'000LL);
    set_desc<P> st{{1, 1}, {2, 0}, {1, 2}};
    assert(*st.begin() == P(2, 0));
    pq_min<int> mn; pq_max<int> mx;
    for (int i : {5, 2, 8}) { mn.push(i); mx.push(i); }
    assert(mn.top() == 2 && mx.top() == 8);
    int total = 0; rep(i, 4) total += i;
    assert(total == 6);
    vector<int> seq;
    nfor(i, 2, 5) seq.pb(i);
    assert((seq == vector<int>{2, 3, 4}));
    seq.clear(); rrep(i, 3) seq.pb(i);
    assert((seq == vector<int>{1, 2, 3}));
    seq.clear(); drep(i, 3) seq.pb(i);
    assert((seq == vector<int>{2, 1, 0}));
    seq.clear(); dfor(i, 3, -1) seq.pb(i);
    assert((seq == vector<int>{2, 1, 0, -1}));
    assert(popcount(1ULL << 63) == 1);
    assert(floor_div(-5, 2) == -3 && ceil_div(-5, 2) == -2);
    assert(floor_div(5, -2) == -3 && ceil_div(5, -2) == -2);
    assert(floor_div(5'000'000'000LL, 2) == 2'500'000'000LL);
    bool divide_threw = false;
    try { floor_div(1, 0); } catch (const domain_error&) { divide_threw = true; }
    assert(divide_threw);
    divide_threw = false;
    try { ceil_div(LLONG_MIN, -1); } catch (const overflow_error&) { divide_threw = true; }
    assert(divide_threw);
    assert(DIR == "DRUL" && di[0] == 1 && dj[3] == -1);
    assert(out_grid(-1, 0, 2, 2) && !out_grid(0, 0, 2, 2));
    Answer sample{{1, 2}}, candidate{{3, 4}};
    ll best_score = 3;
    if (chmax(best_score, 7LL)) sample = move(candidate);
    assert(sample.front() == P(3, 4));
    Timer t; t.reset(); double before = t.elapsed();
    assert(before >= 0 && t.elapsed() >= before);
    RNG a, b;
    rep(i, 1000) assert(a.next_u64() == b.next_u64());
    rep(i, 1000) {
        int v = a.uniform_int(-5, 7);
        assert(-5 <= v && v < 7);
        int wide = a.uniform_int(INT_MIN, INT_MAX);
        assert(wide < INT_MAX);
        double p = a.uniform01(), q = a.uniform01_open();
        assert(0 <= p && p < 1 && 0 < q && q < 1);
    }
    bool threw = false;
    try { a.uniform_int(2, 2); } catch (const invalid_argument&) { threw = true; }
    assert(threw);
    BestAnswer<Tracked> best(Goal::Minimize);
    assert(!best.answer && best.improves(LLONG_MAX));
    Tracked ans(7);
    assert(best.consider(4'000'000'000LL, ans));
    assert(Tracked::copies == 1 && Tracked::moves == 0);
    assert(!best.consider(4'000'000'000LL, move(ans)));
    assert(!best.consider(5'000'000'000LL, ans));
    assert(Tracked::copies == 1 && Tracked::moves == 0);
    assert(best.consider(3'000'000'000LL, Tracked(9)));
    assert(best.answer->id == 9 && best.value == 3'000'000'000LL);
    assert(Tracked::moves == 1);
    BestAnswer<unique_ptr<int>> mx_ans(Goal::Maximize);
    assert(mx_ans.consider(LLONG_MIN, make_unique<int>(3)));
    assert(mx_ans.consider(-1, make_unique<int>(8)));
    assert(**mx_ans.answer == 8);
    int side = 0;
    debug(++side);
#ifdef LOCAL
    assert(side == 1);
#else
    assert(side == 0);
#endif
    cout << "ok\n";
}
'''


def main():
    base, parts = sources('best', 'timer')
    for local in (False, True):
        result = run(base, local)
        assert result.stdout == result.stderr == ''
        result = run(example_base(base) + '\n' + parts['best'] + BODY, local)
        assert result.stdout == 'ok\n'
        assert result.stderr == ('[DEBUG] ++side = 1\n' if local else '')
        print('Phase 1: base + best', 'LOCAL' if local else 'release', 'OK')
    # 共通部品がALGOのintマクロ下でも使えることを確認する。
    common = (ROOT / 'templates/common_base.hpp.in').read_text()
    algo_check = '#include <bits/stdc++.h>\nusing namespace std;\n#define int long long\n' + common + r'''
static_assert(sizeof(int) == 8);
static_assert(sizeof(P::first_type) == 8);
static_assert(INF > 5'000'000'000LL);
signed main(){
    vector<int> a;
    nfor(i, 2, 5) a.pb(i);
    assert((a == vector<int>{2,3,4}));
    set_desc<int> st{2, 5'000'000'000LL};
    assert(*st.begin() == 5'000'000'000LL);
    assert(popcount(1ULL << 63) == 1);
}
'''
    run(algo_check)
    print('shared common ALGO int64: OK')
    timer = (V4 / 'timer.hpp').read_text().replace('#pragma once\n', '')
    test = '\n#include <cassert>\nint main(){Timer t; t.reset(); assert(t.elapsed() >= 0);}\n'
    result = run(timer + test)
    assert result.stdout == result.stderr == ''
    if parts['timer'] != timer:
        result = run('#include <bits/stdc++.h>\n' + parts['timer'] + test)
        assert result.stdout == result.stderr == ''
    print('timer standalone: OK')


if __name__ == '__main__':
    main()
