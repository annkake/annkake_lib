// 参照URL: https://github.com/annkake/annkake_lib
// 覚書: random_greedy(epsilon, deadline) は合法な完成解を返すよう実装。
// 初期bestは合法解。calc_scoreは実際の最大化指標（乱数を混ぜない）。
Answer multistart(Answer best, double deadline) {
    ll best_score = calc_score(best);
    while (timer.elapsed() < deadline) {
        double epsilon = 0.01 * rng.uniform01(); // 問題に合わせて調整
        Answer ans = random_greedy(epsilon, deadline);
#ifdef LOCAL
        // assert(is_valid(ans));
#endif
        if (chmax(best_score, calc_score(ans))) best = move(ans);
    }
    return best;
}
// 候補評価例: gain * (1 + epsilon * (2*rng.uniform01()-1))
// 同じ候補の評価を比較中に再乱数化しない。epsilon=0を基準に比較。
// 残り時間を超える処理は内部で中断し、合法解を完成させる。
