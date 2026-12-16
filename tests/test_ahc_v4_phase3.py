#!/usr/bin/env python3
"""SAの覚書に小さな例題を補い、展開・採用/棄却・復元・出力を検証。"""
from ahc_v4_cases import example_base, run, sources

FIXTURE = r'''
// 評価値は小数。真のscoreとは異なる。x=1は棄却されるが最良の完成解。
struct State { int x = 0; double eval = 0; ll score = 0; };
struct Move { int to; };
int tries = 0, applied = 0, undone = 0;
vector<int> visited;
const double evals[] = {0.0, -100.5, 1.25};
const ll scores[] = {0, 5'000'000'000LL, 2};
double calc_eval(const State& s) { return evals[s.x]; }
ll calc_state_score(const State& s) { return s.score; }
Answer make_answer(const State& s) { return {{s.x, 0}}; }
ll calc_score(const Answer& a) { return scores[a[0].fi]; }
auto debug_snapshot(const State& s) { return tuple{s.x, s.eval, s.score}; }
bool is_legal_move(const State& s, const Move& m) { return 0 <= m.to && m.to < 3 && m.to != s.x; }
optional<Move> random_move(const State& s) {
    visited.pb(s.x);
    if (tries == 2) return nullopt;
    return Move{++tries};
}
State apply_move(State& s, const Move& m) {
    ++applied; State old = s;
    s.x = m.to; s.eval = calc_eval(s); s.score = scores[s.x];
    return old;
}
void undo_move(State& s, const Move&, const State& old) { ++undone; s = old; }
struct Example {
    int n = 9; vector<P> a{{1,2},{3,4}};
    auto debug_fields() const { return tie(n,a); }
};
'''
TEST = r'''
int main() {
    timer.reset();
    Answer fallback{{0,0}};
    assert(simulated_annealing({},fallback,0.01,0.001,-1) == fallback);
    assert(tries == 0);
    // 一手目のeval悪化は確実に棄却（乱数の最小値より採用確率が小さい）。
    auto best = simulated_annealing({},fallback,0.01,0.001,10);
    assert(calc_score(best) == 5'000'000'000LL);
    assert(applied == 2 && undone == 1);
    assert((visited == vector<int>{0,0,2}));
    // 初期Stateも評価する。期限切れでも有効。
    assert(calc_score(simulated_annealing({2,1.25,2},fallback,1,1,-1)) == 2);
    // 全近傍のapply/undo往復を別途検査（採用される近傍も含む）。
    rep(x,3) rep(y,3) if (x != y) {
        State s{x,evals[x],scores[x]}; Move m{y};
        auto before = debug_snapshot(s);
        auto backup = apply_move(s,m);
        assert(s.eval == calc_eval(s));
        undo_move(s,m,backup);
        assert(debug_snapshot(s) == before);
    }
    int side = 0;
    debug(++side);
    debug(Example{});
    AHC_DEBUG(true, (vector<vector<int>>{{1,2},{3}}));
#ifdef LOCAL
    assert(side == 1);
#else
    assert(side == 0);
#endif
    cout << "ok\n";
}
'''


def main():
    base, parts = sources('sa', 'debug')
    sa = parts['sa']
    # 例題に合わせ、コメントの重い検査を有効化して動作を確認する。
    for expr in ['auto before = debug_snapshot(state);', 'assert(is_legal_move(state, *m));',
                 'assert(state.eval == calc_eval(state));', 'assert(debug_snapshot(state) == before);']:
        assert '// ' + expr in sa
        sa = sa.replace('// ' + expr, expr)
    source = example_base(base) + parts['debug'] + FIXTURE + sa + TEST
    for local in (False, True):
        result = run(source, local)
        assert result.stdout == 'ok\n'
        expected = ('++side = 1\nExample{} = (9, {(1, 2), (3, 4)})\n'
                    '(vector<vector<int>>{{1,2},{3}}) = {{1, 2}, {3}}\n')
        assert result.stderr == (expected if local else ''), result.stderr
        print('Phase 3:', 'LOCAL' if local else 'release', 'OK')


if __name__ == '__main__':
    main()
