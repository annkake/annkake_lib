// 参照URL: https://github.com/annkake/annkake_lib
#pragma once
#include <chrono>

// 全戦略で共有する。deadlineはresetからの絶対秒数。
struct Timer {
    using Clock = std::chrono::steady_clock;
    Clock::time_point start = Clock::now();
    void reset() { start = Clock::now(); }
    double elapsed() const {
        return std::chrono::duration<double>(Clock::now() - start).count();
    }
};
