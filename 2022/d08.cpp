#include "util.h"

int Visibility(const vector<string>& lines, int R, int C, AI2 p, AI2 dir) {
    int h = lines[p[0]][p[1]];
    int r = 0;
    for (p += dir; 0 <= p[0] && p[0] < R && 0 <= p[1] && p[1] < C; p += dir) {
        int g = lines[p[0]][p[1]];
        r++;
        if (h <= g) {
            break;
        }
    }
    return r;
}

void d8() {
    auto lines = ReadFileByLines("08.txt");
    auto R = int(~lines);
    auto C = int(~lines[0]);
    set<AI2> visible;
    for (int r = 1; r <= R - 2; ++r) {
        int highest = lines[r][0];
        for (int c = 1; c <= C - 2; ++c) {
            if (highest < lines[r][c]) {
                visible.insert(AI2{r, c});
                highest = lines[r][c];
            }
        }
        highest = lines[r][C - 1];
        for (int c = C - 2; c >= 1; --c) {
            if (lines[r][c] > highest) {
                visible.insert(AI2{r, c});
                highest = lines[r][c];
            }
        }
    }
    for (int c = 1; c <= C - 2; ++c) {
        int highest = lines[0][c];
        for (int r = 1; r <= R - 2; ++r) {
            if (highest < lines[r][c]) {
                visible.insert(AI2{r, c});
                highest = lines[r][c];
            }
        }
        highest = lines[R - 1][c];
        for (int r = R - 2; r >= 1; --r) {
            if (lines[r][c] > highest) {
                visible.insert(AI2{r, c});
                highest = lines[r][c];
            }
        }
    }
    printf("p1: %zu\n", ~visible + R + R + C + C - 4);
    int maxprod = 0;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            int prod = 1;
            for (auto dir : {AI2{-1, 0}, AI2{1, 0}, AI2{0, 1}, AI2{0, -1}}) {
                prod *= Visibility(lines, R, C, AI2{r, c}, dir);
            }
            maxprod = max(maxprod, prod);
        }
    }
    printf("p2: %d\n", maxprod);
}

// 27:42
// 60:00
