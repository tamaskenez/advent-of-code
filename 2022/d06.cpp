#include "util.h"

void d6_2() {
    auto lines = ReadFileByLinesNoTrim("06.txt");
    auto x = lines[0];

    optional<int> firstIdx;
    for (int i = 0; i < int(~x) - 14; ++i) {
        auto ss = x.substr(i, 14);
        set<char> s(BE(ss));
        if (~s == 14) {
            firstIdx = i + 14;
            break;
        }
    }

    assert(firstIdx);

    int p2 = *firstIdx;
    printf("p2 %d\n", p2);
}

void d6() {
    auto lines = ReadFileByLinesNoTrim("06.txt");
    auto x = lines[0];

    optional<int> firstIdx;
    for (int i = 0; i < int(~x) - 4; ++i) {
        auto ss = x.substr(i, 4);
        set<char> s(BE(ss));
        if (~s == 4) {
            firstIdx = i + 4;
            break;
        }
    }

    assert(firstIdx);

    int p1 = *firstIdx;
    printf("p1 %d\n", p1);
    d6_2();
}

// 7.5
// 8.44
