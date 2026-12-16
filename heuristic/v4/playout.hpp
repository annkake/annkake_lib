// 参照URL: https://github.com/annkake/annkake_lib
// 覚書: ahc_topkを利用。State, Action, Answer, apply_action, is_complete,
// make_answer, calc_score を実装する。gain・score最大化。
// 途中で打ち切る可能性があるので完成したかを返す。
bool greedy_complete(State& state, double deadline) {
    while (!is_complete(state) && timer.elapsed() < deadline) {
        auto actions = find_top_actions(state, 1); // 頻出なら専用関数で高速化
        if (actions.empty()) break;
        apply_action(state, actions[0]);
    }
    return is_complete(state);
}
Answer greedy_playout(State state, Answer best, int K, int interval, double deadline) {
    assert(K > 0 && interval > 0);
    ll best_score = calc_score(best);
    int turn = 0;
    while (!is_complete(state) && timer.elapsed() < deadline) {
        bool rollout = turn % interval == 0;
        auto actions = find_top_actions(state, rollout ? K : 1);
        if (actions.empty()) break;
        int best_id = -1;
        ll local_score = LLONG_MIN;
        if (rollout) {
            rep(i, actions.size()) {
                if (timer.elapsed() >= deadline) break;
                State next = state;
                apply_action(next, actions[i]);
                if (!greedy_complete(next, deadline)) continue;
                Answer ans = make_answer(next);
                ll score = calc_score(ans);
#ifdef LOCAL
                // assert(is_valid(ans));
                // assert(next.eval == calc_eval(next));
#endif
                if (best_id == -1 || score > local_score) {
                    best_id = i; local_score = score;
                }
                // 初手だけ採用しても、発見した完成解は捨てない。
                if (chmax(best_score, score)) best = move(ans);
            }
            if (best_id == -1) break;
        } else best_id = 0;
        if (timer.elapsed() >= deadline) break;
        assert(0 <= best_id && best_id < int(actions.size()));
        apply_action(state, actions[best_id]);
        ++turn;
    }
    if (is_complete(state)) {
        Answer ans = make_answer(state);
        if (chmax(best_score, calc_score(ans))) best = move(ans);
    }
    return best;
}
// 初期bestは合法な完成解。部分状態も完成可能なら期限内に記録してよい。
// 正のgainだけで止めるのは問題固有の証明がある場合に限る。
// K、間隔、序盤/終盤の配分を実測で調整する。
