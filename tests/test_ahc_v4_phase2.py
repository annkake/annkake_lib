#!/usr/bin/env python3
"""展開した覚書に例題の処理を補い検証する。"""
from ahc_v4_cases import example_base, run, sources

FIXTURE = r'''
struct State { ll eval = 0; Hash hash = 0; int mask = 0; };
struct Action { int i; ll gain; };
const ll weights[] = {4, 30, 8, 20, 16, 12};
bool early = false;
bool is_complete(const State& s) { return popcount(s.mask) == 3 || (early && s.mask == 2); }
vector<Action> enumerate_actions(const State& s) {
    vector<Action> res;
    if (!is_complete(s)) rep(i, 6) if (!(s.mask >> i & 1)) res.pb({i, weights[i]});
    return res;
}
ll calc_next_eval(const State& s, const Action& a) { return s.eval + a.gain; }
Hash calc_next_hash(const State& s, const Action& a) { return s.hash ^ splitmix64(a.i); }
void apply_action(State& s, const Action& a) {
    assert(!(s.mask >> a.i & 1));
    s.eval = calc_next_eval(s, a); s.hash = calc_next_hash(s, a); s.mask |= 1 << a.i;
    ll val = 0; Hash h = 0;
    rep(i, 6) if (s.mask >> i & 1) { val += weights[i]; h ^= splitmix64(i); }
    assert(s.eval == val && s.hash == h);
}
Answer make_answer(const State& s) { return {{s.mask, 0}}; }
ll calc_score(const Answer& ans) {
    ll res = 0;
    rep(i, 6) if (ans[0].fi >> i & 1) res += weights[i];
    if (early && ans[0].fi == 2) res += 100;
    return res;
}
Answer random_greedy(double epsilon, double deadline) {
    (void)epsilon; (void)deadline; return {{(1<<1)|(1<<3)|(1<<4), 0}};
}
'''
TEST = r'''
int main() {
    timer.reset(); RNG r;
    rep(t, 1000) {
        State s{0,0,r.uniform_int(0,64)};
        vector<ll> ref;
        for (auto a : enumerate_actions(s)) ref.pb(a.gain);
        sort(rall(ref));
        rep(k,9) {
            auto got = find_top_actions(s,k);
            assert(got.size() == min(size_t(k),ref.size()));
            rep(i,got.size()) assert(got[i].gain == ref[i]);
        }
    }
    assert(pair_hash(-1,2) != pair_hash(2,-1));
    Hash h = pair_hash(1,2) ^ pair_hash(3,4);
    h ^= pair_hash(1,2) ^ pair_hash(3,4) ^ pair_hash(1,4);
    assert(h == pair_hash(1,4));
    Answer fallback{{(1<<0)|(1<<2)|(1<<5),0}};
    State greedy; bool done = greedy_complete(greedy,10);
    assert(done && calc_score(make_answer(greedy)) == 66);
    for (int b : {1,3,30}) assert(calc_score(beam_search({},fallback,b,10)) == 66);
    assert(calc_score(greedy_playout({},fallback,3,2,10)) == 66);
    assert(beam_search({},fallback,3,-1) == fallback);
    assert(greedy_playout({},fallback,3,2,-1) == fallback);
    State incomplete; assert(!greedy_complete(incomplete,-1));
    early = true;
    assert(calc_score(beam_search({},fallback,5,10)) == 130);
    assert(calc_score(greedy_playout({},fallback,3,2,10)) == 130);
    early = false;
    assert(calc_score(multistart(fallback,timer.elapsed()+0.01)) == 66);
    assert(multistart(fallback,-1) == fallback);
    cout << "ok\n";
}
'''


def main():
    base, parts = sources('hash', 'topk', 'beam', 'playout', 'multistart')
    source = example_base(base) + parts['hash'] + FIXTURE
    source += '\n'.join(parts[n] for n in ['topk', 'beam', 'playout', 'multistart']) + TEST
    for local in (False, True):
        result = run(source, local)
        assert result.stdout == 'ok\n' and not result.stderr
        print('Phase 2:', 'LOCAL' if local else 'release', 'OK')


if __name__ == '__main__':
    main()
