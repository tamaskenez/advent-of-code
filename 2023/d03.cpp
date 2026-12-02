#include "util.h"

bool IsSymbol(char c) {
    return !isdigit(c) && c != '.' && !isspace(c);
}

int GetNumber(string& linesr, int c, int C) {
    auto c0 = c;
    auto c1 = c;
    while (c0 > 0 && isdigit(linesr[c0 - 1])) {
        --c0;
    }
    while (c1 + 1 < C && isdigit(linesr[c1 + 1])) {
        ++c1;
    }
    ++c1;
    auto result = must_from_chars<int>(string_view(linesr).substr(c0, c1 - c0));
    fill(linesr.begin() + c0, linesr.begin() + c1, '.');
    return result;
}

void d3() {
    auto lines = ReadFileByLines("3.txt");
    const auto R = int(~lines);
    const auto C = int(~lines[0]);
    const auto RC = AI2{R, C};
    int sum = 0;
    map<AI2, vector<int>> symbols;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            auto rc = AI2{r, c};
            if (!IsSymbol(lines[r][c])) {
                continue;
            }
            for (auto d : k_ai2_8_neighbors) {
                auto uv = rc + d;
                if (!IsWithinCO(uv, AI2{0, 0}, RC)) {
                    continue;
                }
                if (!isdigit(lines[uv[0]][uv[1]])) {
                    continue;
                }
                auto n = GetNumber(lines[uv[0]], uv[1], C);
                sum += n;
                symbols[rc].push_back(n);
            }
        }
    }
    printf("part1: %d\n", sum);
    int64_t gearsum = 0;
    for (auto& [_, v] : symbols) {
        assert(~v <= 2);
        if (~v == 2) {
            gearsum += prod(v);
        }
    }
    printf("part2: %lld\n", gearsum);
}
