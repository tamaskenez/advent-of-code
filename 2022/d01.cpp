#include "util.h"

void d1() {
    auto lines = ReadFileByLines("1.txt");
    int maxelfsum = 0;
    int elfsum = 0;
    lines.push_back("");
    vector<int> cs;
    for (auto& l : lines) {
        if (Trim(l).empty()) {
            maxelfsum = max(elfsum, maxelfsum);
            cs.push_back(elfsum);
            elfsum = 0;
            continue;
        }
        elfsum += must_from_chars<int>(l);
    }
    ranges::sort(cs, std::greater<int>());
    cs.resize(3);
    auto p2 = sum(cs);
    printf("part1: %d\n", maxelfsum);
    printf("part2: %d\n", p2);
}

// 5
// 8
