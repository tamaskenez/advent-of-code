#include "util.h"

int64_t GetNext(const std::vector<int64_t>& v) {
    if (v.empty()) {
        return 0;
    }
    if (v.size() == 1) {
        return v[0];
    }
    auto nonzero = find_if_not(BE(v), [](int64_t x) {
        return x == 0;
    });
    if (nonzero == v.end()) {
        // All zero.
        return 0;
    }
    std::vector<int64_t> u;
    u.reserve(v.size() - 1);
    for (size_t i = 1; i < v.size(); ++i) {
        u.push_back(v[i] - v[i - 1]);
    }
    auto unext = GetNext(u);
    return v.back() + unext;
}

void d9() {
    auto lines = ReadFileByLines("09.txt");
    {
        int64_t sum = 0;
        for (auto& l : lines) {
            auto v = StringsToInt64s(Split(l, " "));
            auto n = GetNext(v);
            sum += n;
        }
        printf("p1 %lld\n", sum);
    }
    {
        int64_t sum = 0;
        for (auto& l : lines) {
            auto v = StringsToInt64s(Split(l, " "));
            reverse(BE(v));
            auto n = GetNext(v);
            sum += n;
        }
        printf("p2 %lld\n", sum);
    }
}

// 2382245591 high

// 24 bad function
