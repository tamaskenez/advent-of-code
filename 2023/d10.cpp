#include "util.h"

enum class NESW { North, East, South, West };
using enum NESW;

const array<AI2, 4> ddirs = {AI2{-1, 0}, AI2{0, 1}, AI2{1, 0}, AI2{0, -1}};

bool DoesConnectTo(char c, NESW nesw) {
    switch (c) {
        case '|':
            return nesw == North || nesw == South;
        case '-':
            return nesw == East || nesw == West;
        case 'L':
            return nesw == North || nesw == East;
        case 'J':
            return nesw == North || nesw == West;
        case '7':
            return nesw == South || nesw == West;
        case 'F':
            return nesw == East || nesw == South;
        case '.':
            return false;
        default:
            assert(false);
            return false;
    }
}

vector<AI2> GetNeighbors(const vector<string>& lines, AI2 p) {
    const int R = int(~lines);
    const int C = int(~lines[0]);
    vector<AI2> result;
    auto pc = lines[p[0]][p[1]];
    for (int i = 0; i < 4; ++i) {
        auto dq = ddirs[i];
        auto q = p + dq;
        if (q[0] < 0 || R <= q[0] || q[1] < 0 || C <= q[1]) {
            continue;
        }
        auto qc = lines[q[0]][q[1]];
        if (DoesConnectTo(pc, NESW(i)) && DoesConnectTo(qc, NESW((i + 2) % 4))) {
            result.push_back(q);
        }
    }
    return result;
}

char GetChar(string_view sv) {
    assert(~sv == 4);
    if (sv == "1010") {
        return '|';
    } else if (sv == "0101") {
        return '-';
    } else if (sv == "1100") {
        return 'L';
    } else if (sv == "1001") {
        return 'J';
    } else if (sv == "0011") {
        return '7';
    } else if (sv == "0110") {
        return 'F';
    } else {
        assert(false);
        return 0;
    }
}

void d10() {
    auto lines = ReadFileByLines("10.txt");
    const int R = int(~lines);
    const int C = int(~lines[0]);
    AI2 startpos;
    for (auto r = 0; r < R; ++r) {
        auto c = lines[r].find('S');
        if (c != string::npos) {
            startpos = AI2{r, int(c)};
            break;
        }
    }
    {
        auto r = startpos[0];
        auto c = startpos[1];
        char N = r - 1 >= 0 ? (DoesConnectTo(lines[r - 1][c], South) ? '1' : '0') : '0';
        char E = c + 1 <= C ? (DoesConnectTo(lines[r][c + 1], West) ? '1' : '0') : '0';
        char S = r + 1 <= R ? (DoesConnectTo(lines[r + 1][c], North) ? '1' : '0') : '0';
        char W = c - 1 >= 0 ? (DoesConnectTo(lines[r][c - 1], East) ? '1' : '0') : '0';
        lines[r][c] = GetChar(string(1, N) + E + S + W);
    }
    int steps = 0;
    set<AI2> path;
    path.insert(startpos);
    AI2 pos = startpos;
    for (;; ++steps) {
        auto nbs = GetNeighbors(lines, pos);
        vector<AI2> goodnbs;
        for (auto nb : nbs) {
            if (path.contains(nb)) {
                continue;
            }
            goodnbs.push_back(nb);
        }
        assert(~goodnbs <= 2);
        if (goodnbs.empty()) {
            break;
        }
        pos = goodnbs[0];
        path.insert(pos);
    }
    printf("P1 %d\n", (steps + 1) / 2);
    auto tiles = lines;
    struct TB {
        bool topin = false;
        bool botin = false;
        void switchtop() {
            topin = !topin;
        }
        void switchbot() {
            botin = !botin;
        }
    };
    int in = 0;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (!path.contains(AI2{r, c})) {
                tiles[r][c] = '.';
            }
        }
        TB tb;
        for (int c = 0; c < C; ++c) {
            switch (tiles[r][c]) {
                case '|':
                    tb.switchtop();
                    tb.switchbot();
                    break;
                case '-':
                    break;
                case 'L':
                case 'J':
                    tb.switchtop();
                    break;
                case '7':
                case 'F':
                    tb.switchbot();
                    break;
                case '.':
                    assert(tb.topin == tb.botin);
                    if (tb.topin) {
                        in++;
                    }
                    break;
                default:
                    assert(false);
            }
        }
        //        printf("%s\n", tiles[r].c_str());
    }
    printf("p2 %d\n", in);
}
// 44
// 59
