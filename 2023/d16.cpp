#include "util.h"

namespace {
string_view filename = "16.txt";

constexpr char UP = 1;
constexpr char RIGHT = 2;
constexpr char DOWN = 4;
constexpr char LEFT = 8;

struct Light {
    AI2 pos;
    char dir;
    strong_ordering operator<=>(const Light&) const = default;
};

using LM = set<Light>;

LM AdvanceLights(const vector<string>& lines, const LM& lm) {
    const auto R = int(~lines);
    const auto C = int(~lines[0]);
    LM newlights;
    for (auto l : lm) {
        switch (l.dir) {
            case UP:
                --l.pos[0];
                break;
            case RIGHT:
                ++l.pos[1];
                break;
            case DOWN:
                ++l.pos[0];
                break;
            case LEFT:
                --l.pos[1];
                break;
            default:
        }
        if (!is_between_co(l.pos, AI2{0, 0}, AI2{R, C})) {
            continue;
        }
        switch (lines[l.pos[0]][l.pos[1]]) {
            case '.':
                newlights.insert(l);
                break;
            case '|':
                if (l.dir == UP || l.dir == DOWN) {
                    newlights.insert(l);
                } else {
                    newlights.insert(Light{l.pos, UP});
                    newlights.insert(Light{l.pos, DOWN});
                }
                break;
            case '-':
                if (l.dir == LEFT || l.dir == RIGHT) {
                    newlights.insert(l);
                } else {
                    newlights.insert(Light{l.pos, LEFT});
                    newlights.insert(Light{l.pos, RIGHT});
                }
                break;
            case '/':
                switch (l.dir) {
                    case UP:
                        l.dir = RIGHT;
                        break;
                    case DOWN:
                        l.dir = LEFT;
                        break;
                    case LEFT:
                        l.dir = DOWN;
                        break;
                    case RIGHT:
                        l.dir = UP;
                        break;
                    default:
                        assert(false);
                }
                newlights.insert(l);
                break;
            case '\\':
                switch (l.dir) {
                    case UP:
                        l.dir = LEFT;
                        break;
                    case DOWN:
                        l.dir = RIGHT;
                        break;
                    case LEFT:
                        l.dir = UP;
                        break;
                    case RIGHT:
                        l.dir = DOWN;
                        break;
                    default:
                        assert(false);
                }
                newlights.insert(l);
                break;
            default:
                assert(false);
        }
    }
    return newlights;
}

int d16answer(const vector<string>& lines, AI2 startpos, char startdir) {
    LM lights = {Light{startpos, startdir}};
    LM alllights;
    for (;;) {
        auto newlights = AdvanceLights(lines, lights);
        if (newlights.empty()) {
            break;
        }
        lights.clear();
        for (auto& l : newlights) {
            auto itb = alllights.insert(l);
            if (itb.second) {
                lights.insert(l);
            }
        }
    }
    set<AI2> pos;
    for (auto& l : alllights) {
        pos.insert(l.pos);
    }
    return int(~pos);
}

}  // namespace

void d16() {
    auto lines = ReadFileByLines(filename);
    printf("p1 %d\n", d16answer(lines, AI2{0, -1}, RIGHT));

    const auto R = int(~lines);
    const auto C = int(~lines[0]);

    int p2 = 0;
    for (int r = 0; r < R; ++r) {
        p2 = max(p2, d16answer(lines, AI2{r, -1}, RIGHT));
        p2 = max(p2, d16answer(lines, AI2{r, R}, LEFT));
    }
    for (int c = 0; c < C; ++c) {
        p2 = max(p2, d16answer(lines, AI2{-1, c}, DOWN));
        p2 = max(p2, d16answer(lines, AI2{C, c}, UP));
    }
    printf("p2 %d\n", p2);
}
// 26
// 33
