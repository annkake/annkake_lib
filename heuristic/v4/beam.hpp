// 参照URL: https://github.com/annkake/annkake_lib
// 覚書: State{ll eval; Hash hash; ...}, Action, Answer を先に定義。
// enumerate_actions, calc_next_eval/hash, apply_action, is_complete, make_answer,
// calc_score は問題固有。eval・score最大化。hash不要なら関連行を削除。
// 初期の合法な完成解bestを渡す。deadlineは共通timerの絶対秒。
Answer beam_search(State initial, Answer best, int B, double deadline) {
    assert(B > 0);
    struct Candidate { ll eval; Hash hash; int parent_id; Action action; };
    ll best_score = calc_score(best);
    auto record = [&](const State& s) {
        if (!is_complete(s)) return;
        Answer ans = make_answer(s);
#ifdef LOCAL
        // assert(is_valid(ans));
#endif
        if (chmax(best_score, calc_score(ans))) best = move(ans);
    };
    vector<State> beam;
    beam.pb(move(initial));
    record(beam[0]);
    while (!beam.empty() && timer.elapsed() < deadline) {
        vector<Candidate> candidates;
        rep(i, beam.size()) {
            if (timer.elapsed() >= deadline) break;
            if (is_complete(beam[i])) continue;
            for (const Action& a : enumerate_actions(beam[i])) {
                candidates.pb({calc_next_eval(beam[i], a),
                               calc_next_hash(beam[i], a), i, a});
            }
        }
        if (candidates.empty() || timer.elapsed() >= deadline) break;
        sort(all(candidates), [](const Candidate& a, const Candidate& b) {
            return a.eval > b.eval;
        });
        unordered_set<Hash> seen; // 世代ごとに初期化
        int j = 0;
        for (const auto& c : candidates) {
            if (j == B) break;
            if (!seen.insert(c.hash).second) continue;
            candidates[j++] = c;
        }
        candidates.resize(j); // K/B未満でも必ず縮める
        vector<State> next_beam;
        next_beam.reserve(candidates.size());
        for (const auto& c : candidates) {
            if (timer.elapsed() >= deadline) break;
            State next = beam[c.parent_id]; // 採用候補だけコピー
            apply_action(next, c.action);
#ifdef LOCAL
            assert(next.eval == c.eval && next.hash == c.hash);
            // assert(next.eval == calc_eval(next)); // 全体再計算
            // assert(next.hash == calc_hash(next));
#endif
            record(next);
            next_beam.pb(move(next));
        }
        beam = move(next_beam);
    }
    return best;
}
// 部分状態も合法に完成できるならrecord内でcomplete_solutionを使う。
// evalと最終scoreが違うなら、枝刈り前の完成候補も必要に応じて記録する。
// AHC037のように単調改善・同じ終了深さ・evalと完成scoreが一致する場合は
// 最後のbeam[0]から完成させる簡略化も可（空beam・時間切れに注意）。
// 重い列挙やsortの途中で期限を超えることもある。余裕を持つ。
