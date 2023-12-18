#include "util.h"

namespace {
const string_view filename = "17.txt";

enum class Dir { north, east, south, west };
struct PD {
    AI2 pos;
    Dir dir;  // in what dir it needs to continue
    strong_ordering operator<=>(const PD&) const = default;
};
AI2 dirvec(Dir d) {
    switch (d) {
        case Dir::north:
            return AI2{-1, 0};
        case Dir::east:
            return AI2{0, 1};
        case Dir::south:
            return AI2{1, 0};
        case Dir::west:
            return AI2{0, -1};
    }
}

}  // namespace

void d17(const char* title, int minsteps, int maxsteps) {
    auto lines = ReadFileByLines(filename);
    const int R = int(~lines);
    const int C = int(~lines[0]);
    printf("%d x %d\n", R, C);

    vector<PD> initial_pd({PD{AI2{0, 0}, Dir::east}, PD{AI2{0, 0}, Dir::south}});

    map<PD, int> settled;

    map<int, set<PD>> tentByDist;
    map<PD, int> tentByPd;
    for (auto& pd : initial_pd) {
        tentByDist[0].insert(pd);
        tentByPd[pd] = 0;
    }

    optional<int> minhls;
    auto target = AI2{R - 1, C - 1};
    while (!tentByDist.empty()) {
        auto firstIt = tentByDist.begin();
        if (firstIt->second.empty()) {
            continue;
        }
        int hl0 = firstIt->first;
        set<PD> tents = std::move(firstIt->second);
        tentByDist.erase(firstIt);
        for (auto& t : tents) {
            tentByPd.erase(t);
            auto itb = settled.insert(make_pair(t, hl0));
            if (!itb.second) {
                assert(itb.first->second <= hl0);
            }
            if (t.pos == target) {
                minhls = hl0;
                break;
            }
        }
        if (minhls) {
            break;
        }
        for (auto& t : tents) {
            for (int dir = 0; dir < 4; ++dir) {
                if (t.dir == Dir(dir) || t.dir == Dir((dir + 2) % 4)) {
                    continue;
                }
                int hl = hl0;
                for (int dist = 1; dist <= maxsteps; ++dist) {
                    auto nextpos = t.pos + dirvec(Dir(dir)) * dist;
                    if (!IsWithinCO(nextpos, AI2{0, 0}, AI2{R, C})) {
                        break;
                    }
                    hl += int(lines[nextpos[0]][nextpos[1]] - '0');
                    if (dist < minsteps) {
                        continue;
                    }
                    auto nextpd = PD{nextpos, Dir(dir)};
                    auto settledIt = settled.find(nextpd);
                    if (settledIt != settled.end()) {
                        assert(settledIt->second <= hl);
                        continue;
                    }
                    auto it = tentByPd.find(nextpd);
                    if (it == tentByPd.end() || hl < it->second) {
                        auto itb = tentByPd.insert(make_pair(nextpd, hl));
                        if (itb.second) {
                            tentByDist[hl].insert(nextpd);
                        } else {
                            tentByDist[itb.first->second].erase(nextpd);
                            itb.first->second = hl;
                            tentByDist[hl].insert(nextpd);
                        }
                    }
                }
            }
        }
    }

    if (!minhls) {
        printf("not found\n");
    } else {
        printf("%s %d\n", title, minhls.value());
    }
}

void d17() {
    d17("p1", 1, 3);
    d17("p2", 4, 10);
}
