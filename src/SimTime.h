#pragma once
#include <chrono>

struct Time {
    static float dt() {
        static auto last = std::chrono::steady_clock::now();
        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<float> d = now - last;
        last = now;
        return d.count();
    }
};