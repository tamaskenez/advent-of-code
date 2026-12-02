#include "util.h"

void d8() {
    auto lines = ReadFileByLines("08.txt");
    auto path = lines[0];
    map<string, pair<string, string>> M;
    vector<string> starts;
    for (int i = 2; i < int(~lines); ++i) {
        auto& l = lines[i];
        replace_if(
            BE(l),
            [](char c) {
                return !isalpha(c);
            },
            ' ');
        auto q = Split(l, " ");
        assert(~q == 3);
        M[string(q[0])] = pair<string, string>(q[1], q[2]);
        assert(~q[0] == 3);
        if (q[0].back() == 'A') {
            starts.push_back(string(q[0]));
        }
    }
    string current = "AAA";
    int count = 0;
    for (;;) {
        for (auto c : path) {
            ++count;
            switch (c) {
                case 'L':
                    current = M.at(current).first;
                    break;
                case 'R':
                    current = M.at(current).second;
                    break;
                default:
                    assert(false);
            }
            if (current == "ZZZ") {
                break;
            }
        }
        if (current == "ZZZ") {
            break;
        }
    }
    printf("p1 %d\n", count);

    auto currents = starts;
    vector<int64_t> cycles(size(currents));
    for (int k = 0; k < int(~currents); ++k) {
        current = currents[k];
        count = 0;
        for (;;) {
            for (auto c : path) {
                ++count;
                switch (c) {
                    case 'L':
                        current = M.at(current).first;
                        break;
                    case 'R':
                        current = M.at(current).second;
                        break;
                    default:
                        assert(false);
                }
                if (current.back() == 'Z') {
                    break;
                }
            }
            if (current.back() == 'Z') {
                break;
            }
        }
        cycles[k] = count;
    }
    int64_t p2 = cycles[0];
    for (int k = 1; k < int(~cycles); ++k) {
        p2 = lcm(p2, cycles[k]);
    }
    printf("p2 %lld\n", p2);
}

// 11
// 23
