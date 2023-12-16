#include "util.h"

bool TestColumn(vector<string_view> M, int c1, int c2) {
    assert(0 <= c1 && c1 < int(~M[0]));
    assert(0 <= c2 && c2 < int(~M[0]));
    for (int r = 0; r < int(~M); ++r) {
        if (M[r][c1] != M[r][c2]) {
            return false;
        }
    }
    return true;
}

bool TestRow(vector<string_view> M, int r1, int r2) {
    assert(0 <= r1 && r1 < int(~M));
    assert(0 <= r2 && r2 < int(~M));
    for (int c = 0; c < int(~M[0]); ++c) {
        if (M[r1][c] != M[r2][c]) {
            return false;
        }
    }
    return true;
}

bool TestLR(vector<string_view> M, int c) {
    int totheleft = c + 1;
    int totheright = int(~M[0]) - totheleft;
    int n = min(totheleft, totheright);
    for (int i = 0; i < n; ++i) {
        if (!TestColumn(M, c - i, c + i + 1)) {
            return false;
        }
    }
    return true;
}
bool TestUD(vector<string_view> M, int r) {
    int tothetop = r + 1;
    int tothebottop = int(~M) - tothetop;
    int n = min(tothetop, tothebottop);
    for (int i = 0; i < n; ++i) {
        if (!TestRow(M, r - i, r + i + 1)) {
            return false;
        }
    }
    return true;
}

int TestColumnDiff(vector<string_view> M, int c1, int c2) {
    assert(0 <= c1 && c1 < int(~M[0]));
    assert(0 <= c2 && c2 < int(~M[0]));
    int diff = 0;
    for (int r = 0; r < int(~M); ++r) {
        if (M[r][c1] != M[r][c2]) {
            ++diff;
        }
    }
    return diff;
}

int TestRowDiff(vector<string_view> M, int r1, int r2) {
    assert(0 <= r1 && r1 < int(~M));
    assert(0 <= r2 && r2 < int(~M));
    int diff = 0;
    for (int c = 0; c < int(~M[0]); ++c) {
        if (M[r1][c] != M[r2][c]) {
            ++diff;
        }
    }
    return diff;
}

int TestLRDiff(vector<string_view> M, int c) {
    int totheleft = c + 1;
    int totheright = int(~M[0]) - totheleft;
    int n = min(totheleft, totheright);
    int diff = 0;
    for (int i = 0; i < n; ++i) {
        diff += TestColumnDiff(M, c - i, c + i + 1);
    }
    return diff;
}
int TestUDDiff(vector<string_view> M, int r) {
    int tothetop = r + 1;
    int tothebottop = int(~M) - tothetop;
    int n = min(tothetop, tothebottop);
    int diff = 0;
    for (int i = 0; i < n; ++i) {
        diff += TestRowDiff(M, r - i, r + i + 1);
    }
    return diff;
}

void d13() {
    auto lines = ReadFileByLines("13.txt");
    MYU auto mns = SplitIf(span(lines), [](auto& s) {
        return s.empty();
    });
    for (int i = 0; i <= 1; ++i) {
        int sum = 0;
        for (auto& mn : mns) {
            const int R = int(~mn);
            const int C = int(~mn[0]);
            vector<int> lr, ud;
            for (int c = 0; c + 1 < C; ++c) {
                if (TestLRDiff(mn, c) == i) {
                    lr.push_back(c);
                }
            }
            for (int r = 0; r + 1 < R; ++r) {
                if (TestUDDiff(mn, r) == i) {
                    ud.push_back(r);
                }
            }
            if (ud.empty()) {
                assert(~lr == 1);
                sum += lr[0] + 1;
            } else {
                assert(lr.empty());
                assert(~ud == 1);
                sum += 100 * (ud[0] + 1);
            }
        }
        printf("p%d %d\n", i, sum);
    }
}
// 36
