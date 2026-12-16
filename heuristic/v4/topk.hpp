// 参照URL: https://github.com/annkake/annkake_lib
// 覚書: State, Action{...; ll gain;} と enumerate_actions(state) を先に定義。
// gain最大化。heapのtopは保持中の最小gain。K=1なら変数1個でもよい。
vector<Action> find_top_actions(const State& state, int K) {
    if (K <= 0) return {};
    auto cmp = [](const Action& a, const Action& b) { return a.gain > b.gain; };
    priority_queue<Action, vector<Action>, decltype(cmp)> pq(cmp);
    for (const Action& a : enumerate_actions(state)) {
        // 列挙と評価を一体化するなら、評価前に次の条件で枝刈り。
        // if (int(pq.size()) == K && upper_bound <= pq.top().gain) continue;
        // breakにするのは後続の上界も非増加だと証明できる場合だけ。
        // ペア列挙なら j > i とする（i == j、順序違いを除外）。
        if (int(pq.size()) < K) pq.push(a);
        else if (a.gain > pq.top().gain) { pq.pop(); pq.push(a); }
    }
    vector<Action> res;
    while (!pq.empty()) { res.pb(pq.top()); pq.pop(); }
    reverse(all(res)); // 良い順。同点の順序は不定。
#ifdef LOCAL
    assert(int(res.size()) <= K);
    rep(i, int(res.size()) - 1) assert(res[i].gain >= res[i+1].gain);
    // 全列挙→sortの上位K個とgain列が一致するか小ケースで検査。
#endif
    return res;
}
