// 参照URL: https://github.com/annkake/annkake_lib
// 覚書: State{eval, ...}, Move, Answer。合法な完成状態から開始。eval最大化。
// random_move(state) -> optional<Move>（合法手なしならnullopt）。
// apply_move(state, move) -> Undo（差分更新）、undo_move(state, move, backup)。
// make_answer, calc_score(Answer), calc_state_score(State) を実装。
// calc_state_score(s) = calc_score(make_answer(s))。可能なら差分で高速化。
Answer simulated_annealing(State state, Answer best, double T0, double T1, double deadline) {
    assert(isfinite(T0) && isfinite(T1) && T0 > 0 && T1 > 0);
    ll best_score = calc_score(best);
    auto record = [&] {
        if (chmax(best_score, calc_state_score(state))) {
            best = make_answer(state);
#ifdef LOCAL
            assert(best_score == calc_score(best));
            // assert(is_valid(best));
#endif
        }
    };
    record();
    double start = timer.elapsed();
    while (timer.elapsed() < deadline) {
        double t = clamp((timer.elapsed() - start) / (deadline - start), 0.0, 1.0);
        double T = T0 * pow(T1 / T0, t); // 指数冷却。普通は T0 >= T1 > 0
        auto m = random_move(state);
        if (!m) break;
        auto old_eval = state.eval;
#ifdef LOCAL
        // auto before = debug_snapshot(state); // 全可変情報を値コピー（tieはNG）
        // assert(is_legal_move(state, *m));
#endif
        auto backup = apply_move(state, *m);
#ifdef LOCAL
        assert(isfinite(state.eval));
        // assert(state.eval == calc_eval(state)); // 整数。浮動小数点は誤差を許す。
        // assert(state.hash == calc_hash(state)); // hashがある場合
#endif
        long double delta = static_cast<long double>(state.eval) - old_eval;
        record(); // evalとscoreが違う場合、棄却する候補も最良解になり得る
        if (delta < 0 && rng.uniform01_open() >= exp(delta / T)) {
            undo_move(state, *m, backup);
#ifdef LOCAL
            assert(state.eval == old_eval); // evalも元の値を保存・復元する
            // assert(debug_snapshot(state) == before); // hash・盤面・キャッシュ等も
#endif
        }
    }
    return best;
}
// 高速化: 採用判定用deltaを先に計算できるなら、採用時だけapplyする方法もある。
// ただしevalとscoreが異なる場合、未適用の棄却候補は採点していないことに注意。
// 温度は悪化量の典型値に合わせ、採用率・近傍別の改善をcerrで計測する。
// assertの中に必須の更新を入れない。重い再計算・復元検査はLOCAL内だけ。
// 受理した操作のundoも小ケースのapply→undoテストで検証する。
