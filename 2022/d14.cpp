#include "util.h"

void Print(const vector<string>& M) {
    int mx = INT_MAX;
    for (auto& l : M) {
        auto it = find_if_not(BE(l), [](char c) {
            return c == ' ';
        });
        if (it != l.end()) {
            auto z = it - l.begin();
            mx = min(mx, int(z));
        }
    }
    bool printing = false;
    int row = 0;
    for (auto& l : M) {
        if (int(~l) > mx) {
            auto ll = l.substr(mx);
            printf("%04d:%s\n", row, ll.c_str());
            printing = true;
        } else if (printing) {
            printf("\n");
        }
        ++row;
    }
}

void Set(vector<string>& M, int x, int y, char c) {
    if (int(~M) <= y) {
        M.resize(y + 1);
    }
    if (int(~M[y]) <= x) {
        M[y] += string(x - M[y].size() + 1, ' ');
    }
    M[y][x] = c;
}

char Get(vector<string>& M, AI2 p) {
    if (is_between_co(p[1], 0, int(~M)) && is_between_co(p[0], 0, int(~M[p[1]]))) {
        return M[p[1]][p[0]];
    }
    return ' ';
}

char Get(int wally, vector<string>& M, AI2 p) {
    if (p[1] == wally) {
        return '#';
    }
    if (is_between_co(p[1], 0, int(~M)) && is_between_co(p[0], 0, int(~M[p[1]]))) {
        return M[p[1]][p[0]];
    }
    return ' ';
}

void Draw(vector<string>& M, AI2 a, AI2 b) {
    if (a[0] == b[0]) {
        for (int y = min(a[1], b[1]); y <= max(a[1], b[1]); ++y) {
            Set(M, a[0], y, '#');
        }
    } else if (a[1] == b[1]) {
        for (int x = min(a[0], b[0]); x <= max(a[0], b[0]); ++x) {
            Set(M, x, a[1], '#');
        }
    } else {
        assert(false);
    }
}

void d14_2();
void d14() {
    auto lines = ReadFileByLines("14.txt");
    vector<string> M;
    for (auto& l : lines) {
        auto cs = StringToInts(l);
        assert(IsEven(~cs));
        optional<AI2> prev;
        for (int i = 0; i < int(~cs); i += 2) {
            auto a = AI2{cs[i], cs[i + 1]};
            if (prev) {
                Draw(M, *prev, a);
            }
            prev = a;
        }
    }
    // Print(M);
    int units = 0;
    Set(M, 500, 0, '+');
    for (bool done = false; !done; ++units) {
        // printf("--- %d ---\n",units);
        // Print(M);
        auto sand = AI2{500, 0};
        for (;;) {
            if (Get(M, AI2{sand[0], sand[1] + 1}) == ' ') {
                ++sand[1];
            } else if (Get(M, AI2{sand[0] - 1, sand[1] + 1}) == ' ') {
                ++sand[1];
                --sand[0];
            } else if (Get(M, AI2{sand[0] + 1, sand[1] + 1}) == ' ') {
                ++sand[1];
                ++sand[0];
            } else {
                Set(M, sand[0], sand[1], 'O');
                break;
            }
            if (sand[1] >= int(~M)) {
                done = true;
                break;
            }
        }
    }
    // Print(M);
    printf("p1 %d\n", units - 1);
    d14_2();
}

void d14_2() {
    auto lines = ReadFileByLines("14.txt");
    vector<string> M;
    for (auto& l : lines) {
        auto cs = StringToInts(l);
        assert(IsEven(~cs));
        optional<AI2> prev;
        for (int i = 0; i < int(~cs); i += 2) {
            auto a = AI2{cs[i], cs[i + 1]};
            if (prev) {
                Draw(M, *prev, a);
            }
            prev = a;
        }
    }
    // Print(M);
    int units = 1;
    Set(M, 500, 0, '+');
    int wally = int(~M + 1);
    for (bool done = false; !done; ++units) {
        // printf("--- %d ---\n",units);
        // Print(M);
        auto sand = AI2{500, 0};
        for (;;) {
            if (Get(wally, M, AI2{sand[0], sand[1] + 1}) == ' ') {
                ++sand[1];
            } else if (Get(wally, M, AI2{sand[0] - 1, sand[1] + 1}) == ' ') {
                ++sand[1];
                --sand[0];
            } else if (Get(wally, M, AI2{sand[0] + 1, sand[1] + 1}) == ' ') {
                ++sand[1];
                ++sand[0];
            } else {
                Set(M, sand[0], sand[1], 'O');
                if (sand[1] == 0) {
                    done = true;
                }
                break;
            }
            if (sand[1] >= int(~M + 1)) {
                assert(false);
            }
        }
        // Print(M);
    }
    printf("p2 %d\n", units - 1);
}

// 127 low

// ?
// 60
