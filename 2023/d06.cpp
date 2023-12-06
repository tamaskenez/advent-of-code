#include "util.h"

void d6() {
    auto lines = ReadFileByLines("06.txt");

    auto trs = StringToInts(lines[0]);
    auto drs = StringToInts(lines[1]);
    assert(~trs == ~drs);
    int prod = 1;
    for (int i = 0; i < int(~trs); ++i) {
        int count = 0;
        auto tr = trs[i];
        auto dr = drs[i];
        // tb + rt * tb - tb * tb - rd > 0
        for (int tb = 0; tb <= tr; ++tb) {
            auto dist = (tr - tb) * tb;
            if (dist > dr) {
                ++count;
            }
        }
        prod *= count;
    }
    string l0, l1;
    for (auto c : lines[0]) {
        if (isdigit(c)) {
            l0 += c;
        }
    }
    for (auto c : lines[1]) {
        if (isdigit(c)) {
            l1 += c;
        }
    }
    printf("p1: %d\n", prod);

    {
        int64_t count = 0;
        auto tr = must_from_chars<int64_t>(l0);
        auto dr = must_from_chars<int64_t>(l1);
        // tb + rt * tb - tb * tb - rd > 0
        for (int tb = 0; tb <= tr; ++tb) {
            auto dist = (tr - tb) * tb;
            if (dist > dr) {
                ++count;
            }
        }
        printf("p2: %lld\n", count);
    }
}

// 13
// 16
