#include "util.h"

void d5() {
    auto lines = ReadFileByLinesNoTrim("05.txt");
    auto it = lines.begin();
    vector<vector<char>> vvc;
    for (; it != lines.end(); ++it) {
        auto& l = *it;
        if (isdigit(l[1])) {
            ++it;
            break;
        }
        for (int i = 0; 1 + 4 * i < int(~l); ++i) {
            char c = l[1 + 4 * i];
            if (!isalpha(c)) {
                continue;
            }
            if (int(~vvc) < i + 1) {
                vvc.resize(i + 1, vector<char>());
            }
            vvc[i].push_back(c);
        }
    }
    for (auto& x : vvc) {
        reverse(BE(x));
    }
    assert(it != lines.end());
    auto vvd = vvc;
    for (; it != lines.end(); ++it) {
        auto& l = *it;
        if (l.empty()) {
            continue;
        }
        auto nn = StringsToInts(GetDigitGroups(l));
        assert(~nn == 3);
        int count = nn[0];
        int from = nn[1] - 1;
        int to = nn[2] - 1;
        for (int i = 0; i < count; ++i) {
            assert(!vvc[from].empty());
            auto c = vvc[from].back();
            vvc[from].pop_back();
            vvc[to].push_back(c);
        }
        assert(int(~vvd[from]) >= count);
        vvd[to].insert(vvd[to].end(), vvd[from].begin() + ~vvd[from] - count, vvd[from].end());
        vvd[from].resize(~vvd[from] - count);
    }
    string p1, p2;
    for (auto& x : vvc) {
        assert(!x.empty());
        p1 += x.back();
    }
    for (auto& x : vvd) {
        assert(!x.empty());
        p2 += x.back();
    }
    printf("p1 %s\n", p1.c_str());
    printf("p2 %s\n", p2.c_str());
}

// 19
// 23
