// 参照URL: https://github.com/annkake/annkake_lib
#pragma once
#include <optional>
#include <utility>

// 完成済みの合法解だけを渡す。評価値ではなく最終比較指標で比較する。
enum class Goal { Minimize, Maximize };

template<class Answer, class Value = long long>
struct BestAnswer {
    Goal goal;
    std::optional<Answer> answer;
    Value value{}; // answerが存在するときだけ有効

    explicit BestAnswer(Goal goal) : goal(goal) {}

    bool improves(Value v) const {
        return !answer || (goal == Goal::Minimize ? v < value : v > value);
    }

    // 不採用ならコピーもmoveも発生しない。同点では先の解を残す。
    template<class A>
    bool consider(Value v, A&& a) {
        if (!improves(v)) return false;
        answer.emplace(std::forward<A>(a));
        value = v;
        return true;
    }
};
