#include "util.h"

void d12_2();

void d12() {
    auto lines = ReadFileByLines("12e.txt");
    MYU auto W = int(~lines[0]);
    MYU auto H = int(~lines);
    printf("");
    AI2 startpos, endpos;
    for (int r = 0; r < H; ++r) {
        auto p = lines[r].find("S");
        if (p != string::npos) {
            lines[r][p] = 'a';
            startpos = AI2{r, int(p)};
        }
        p = lines[r].find("E");
        if (p != string::npos) {
            lines[r][p] = 'z';
            endpos = AI2{r, int(p)};
        }
    }
    vector<AI2> ps = {startpos};
    set<AI2> reached;
    reached.insert(startpos);
    int steps = 0;
    bool found = false;
    for (; !found; ++steps) {
        set<AI2> neighbors;
        for (auto p : ps) {
            auto h = lines[p[0]][p[1]];
            for (AI2 dp : {AI2{-1, 0}, AI2{1, 0}, AI2{0, -1}, AI2{0, 1}}) {
                auto newp = p + dp;
                if (0 <= newp[0] && newp[0] < H && 0 <= newp[1] && newp[1] < W
                    && !reached.contains(newp)) {
                    auto newh = lines[newp[0]][newp[1]];
                    if (newh <= h + 1) {
                        neighbors.insert(newp);
                    }
                }
            }
        }
        for (auto nb : neighbors) {
            reached.insert(nb);
            if (nb == endpos) {
                found = true;
            }
        }
        ps.assign(BE(neighbors));
    }
    printf("p1 %d\n", steps);
    d12_2();
}

void d12_2() {
    auto lines = ReadFileByLines("12.txt");
    MYU auto W = int(~lines[0]);
    MYU auto H = int(~lines);
    printf("");
    AI2 startpos;
    for (int r = 0; r < H; ++r) {
        auto p = lines[r].find("S");
        if (p != string::npos) {
            lines[r][p] = 'a';
        }
        p = lines[r].find("E");
        if (p != string::npos) {
            lines[r][p] = 'z';
            startpos = AI2{r, int(p)};
        }
    }
    vector<AI2> ps = {startpos};
    set<AI2> reached;
    reached.insert(startpos);
    int steps = 0;
    bool found = false;
    for (; !found; ++steps) {
        set<AI2> neighbors;
        for (auto p : ps) {
            auto h = lines[p[0]][p[1]];
            for (AI2 dp : {AI2{-1, 0}, AI2{1, 0}, AI2{0, -1}, AI2{0, 1}}) {
                auto newp = p + dp;
                if (0 <= newp[0] && newp[0] < H && 0 <= newp[1] && newp[1] < W
                    && !reached.contains(newp)) {
                    auto newh = lines[newp[0]][newp[1]];
                    if (h <= newh + 1) {
                        neighbors.insert(newp);
                    }
                }
            }
        }
        for (auto nb : neighbors) {
            reached.insert(nb);
            if (lines[nb[0]][nb[1]] == 'a') {
                found = true;
            }
        }
        ps.assign(BE(neighbors));
    }
    printf("p2 %d\n", steps);
}

// 25
// 29
