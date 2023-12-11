#include "util.h"

using AJ2 = array<int64_t, 2>;

int manhattan(AI2 x, AI2 y) {
    auto d = x - y;
    return abs(d[0]) + abs(d[1]);
}
int64_t manhattan(AJ2 x, AJ2 y) {
    auto d = x - y;
    return std::abs(d[0]) + std::abs(d[1]);
}

void d11_2();

void d11() {
    vector<int> emptyrs, emptycs;
    auto lines = ReadFileByLines("11.txt");
    vector<string> tines;
    const int R = int(~lines);
    const int C = int(~lines[0]);
    vector<bool> vb;
    vb.resize(C);
    for (int c = 0; c < C; ++c) {
        bool gal = false;
        for (int r = 0; r < R; ++r) {
            if (lines[r][c] != '.') {
                gal = true;
                break;
            }
        }
        vb[c] = gal;
        if (!gal) {
            emptycs.push_back(c);
        }
    }
    for (int r = 0; r < R; ++r) {
        if (lines[r].find('#') == string::npos) {
            emptyrs.push_back(r);
        }
    }
    for (auto& x : lines) {
        string t;
        for (int c = 0; c < C; ++c) {
            t += x[c];
            if (!vb[c]) {
                t += x[c];
            }
        }
        tines.push_back(t);
        if (x.find('#') == string::npos) {
            tines.push_back(t);
        }
    }
    for (auto& t : tines) {
        printf("%s\n", t.c_str());
    }
    MYU const int U = int(~tines);
    MYU const int V = int(~tines[0]);
    vector<AI2> gxs;
    for (int r = 0; r < U; ++r) {
        for (int c = 0; c < V; ++c) {
            if (tines[r][c] == '#') {
                gxs.push_back(AI2{r, c});
            }
        }
    }
    int sum = 0;
    for (int i = 0; i < int(~gxs) - 1; ++i) {
        for (int j = i + 1; j < int(~gxs); ++j) {
            sum += manhattan(gxs[i], gxs[j]);
        }
    }
    printf("p1 %d\n", sum);
    d11_2();
}

void d11_2() {
    vector<int> emptyrs, emptycs;
    auto lines = ReadFileByLines("11.txt");
    vector<string> tines;
    const int R = int(~lines);
    const int C = int(~lines[0]);
    for (int c = 0; c < C; ++c) {
        bool gal = false;
        for (int r = 0; r < R; ++r) {
            if (lines[r][c] != '.') {
                gal = true;
                break;
            }
        }
        if (!gal) {
            emptycs.push_back(c);
        }
    }
    for (int r = 0; r < R; ++r) {
        if (lines[r].find('#') == string::npos) {
            emptyrs.push_back(r);
        }
    }
    vector<AJ2> gxs;
    int64_t N = 1000000 - 1;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (lines[r][c] == '#') {
                MYU auto er = int(lower_bound(BE(emptyrs), r) - emptyrs.begin());
                MYU auto ec = int(lower_bound(BE(emptycs), c) - emptycs.begin());
                gxs.push_back(AJ2{r + N * er, c + N * ec});
            }
        }
    }
    int64_t sum = 0;
    for (int i = 0; i < int(~gxs) - 1; ++i) {
        for (int j = i + 1; j < int(~gxs); ++j) {
            sum += manhattan(gxs[i], gxs[j]);
        }
    }
    printf("p2 %lld\n", sum);
}

// 14
// 28

// low 325120190
