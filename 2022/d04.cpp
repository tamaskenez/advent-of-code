#include "util.h"

void d4() {
    auto lines = ReadFileByLines("4.txt");
    int count = 0;
    int overlapcount = 0;
    for (auto& l : lines) {
        auto nn = StringsToInts(GetDigitGroups(l));
        assert(~nn == 4);
        int a = nn[0];
        int b = nn[1];
        int c = nn[2];
        int d = nn[3];
        if ((a <= c && d <= b) || (c <= a && b <= d)) {
            ++count;
        }
        bool notoverlap = b < c || d < a;
        if (!notoverlap) {
            ++overlapcount;
        }
    }
    printf("p1 %d\n", count);
    printf("p2 %d\n", overlapcount);
}

// 5
// 7
