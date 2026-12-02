#include "util.h"

int Priority(char c) {
    if ('a' <= c && c <= 'z') {
        return int(c - 'a') + 1;
    } else if ('A' <= c && c <= 'Z') {
        return int(c - 'A') + 27;
    }
    assert(false);
    return 0;
}

void d3() {
    auto lines = ReadFileByLines("3.txt");
    int sumprio = 0;
    int sumbadgeprio = 0;
    vector<string> grouplines;
    for (auto& l : lines) {
        assert(IsEven(~l));
        int N = int(~l);
        set<int> s(l.begin(), l.begin() + N / 2);
        optional<char> c;
        for (auto it = l.begin() + N / 2; it != l.end(); ++it) {
            if (s.contains(*it)) {
                c = *it;
                break;
            }
        }
        assert(c);
        int prio = Priority(*c);
        sumprio += prio;

        grouplines.push_back(l);
        if (~grouplines == 3) {
            set s1(BE(grouplines[0]));
            set<char> s2;
            for (auto d : grouplines[1]) {
                if (s1.contains(d)) {
                    s2.insert(d);
                }
            }
            set<char> s3;
            for (auto d : grouplines[2]) {
                if (s2.contains(d)) {
                    s3.insert(d);
                }
            }
            assert(~s3 == 1);
            sumbadgeprio += Priority(*s3.begin());
            grouplines.clear();
        }
    }
    printf("p1 %d\n", sumprio);
    printf("p2 %d\n", sumbadgeprio);
}

// 8
// 14
