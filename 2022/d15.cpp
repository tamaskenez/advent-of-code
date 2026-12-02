#include "util.h"

namespace {
struct IV {
    int64_t beg, end;
    int64_t len() const {
        return end - beg;
    }
    strong_ordering operator<=>(const IV&) const = default;
};
#if 0
string_view filename = "15e.txt";
constexpr int64_t k_p1row = 10;
const auto xy_area = IV{0, 20 + 1};
#else
string_view filename = "15.txt";
constexpr int64_t k_p1row = 2000000;
const auto xy_area = IV{0, 4000000 + 1};
#endif
struct SB {
    AJ2 s, b;
};

IV GetSensorIv(int64_t y, const vector<SB>& sbs, int idx) {
    auto& sb = sbs[idx];
    auto lessoreqthanthis = manhattan(sb.s, sb.b) - abs(sb.s[1] - y);
    if (lessoreqthanthis < 0) {
        return IV{0, 0};
    }
    return IV{sb.s[0] - lessoreqthanthis, sb.s[0] + lessoreqthanthis + 1};
}

vector<IV> SolveRow(const int64_t y, const vector<SB>& sbs, bool add_sbs) {
    vector<IV> ivs;
    for (int i = 0; i < int(~sbs); ++i) {
        auto iv = GetSensorIv(y, sbs, i);
        if (iv.len() > 0) {
            ivs.push_back(iv);
        }
    }
    if (add_sbs) {
        for (auto& sb : sbs) {
            auto x = sb.b;
            if (x[1] == y) {
                ivs.push_back(IV{x[0], x[0] + 1});
            }
            x = sb.s;
            if (x[1] == y) {
                ivs.push_back(IV{x[0], x[0] + 1});
            }
        }
    }
    sort(BE(ivs));
    vector<IV> jvs;
    for (auto& iv : ivs) {
        if (jvs.empty() || jvs.back().end < iv.beg) {
            jvs.push_back(iv);
        } else {
            auto& jv = jvs.back();
            assert(jv.beg < jv.end);
            assert(jv.beg <= iv.beg);
            assert(iv.beg < iv.end);
            assert(iv.beg <= jv.end);
            jv.end = max(jv.end, iv.end);
        }
    }
    return jvs;
}
}  // namespace

void d15() {
    auto lines = ReadFileByLines(filename);
    vector<SB> sbs;
    for (auto& l : lines) {
        for (auto& c : l) {
            if (isdigit(c) || c == '-') {
                continue;
            }
            c = ' ';
        }
        auto ints = StringsToInt64s(Split(l, " "));
        assert(~ints == 4);
        auto s = AJ2{ints[0], ints[1]};
        auto b = AJ2{ints[2], ints[3]};
        sbs.push_back(SB{s, b});
    }
    auto jvs = SolveRow(k_p1row, sbs, false);
    int64_t sum = 0;
    set<AJ2> bs;
    for (auto& sb : sbs) {
        bs.insert(sb.b);
    }
    for (auto& jv : jvs) {
        for (auto& b : bs) {
            if (b[1] == k_p1row) {
                if (jv.beg <= b[0] && b[0] < jv.end) {
                    --sum;
                }
            }
        }
        sum += jv.len();
    }
    printf("p1 %lld\n", sum);

    for (int64_t y = xy_area.beg; y <= xy_area.end; ++y) {
        auto ivs = SolveRow(y, sbs, true);
        vector<IV> kvs;
        for (auto& iv : ivs) {
            if (iv.end <= xy_area.beg && xy_area.end <= iv.beg) {
                continue;
            }
            auto jv = IV{max(xy_area.beg, iv.beg), min(xy_area.end, iv.end)};
            assert(jv.len() > 0);
            kvs.push_back(jv);
        }
        if (kvs.empty()) {
            continue;
        }
        if (~kvs == 1) {
            assert(kvs[0].len() <= xy_area.len());
            if (kvs[0].len() < xy_area.len()) {
                printf("");
            }
        } else {
            assert(~kvs == 2);
            assert(kvs[0].beg == xy_area.beg);
            assert(kvs[1].end == xy_area.end);
            assert(kvs[0].end + 1 == kvs[1].beg);
            // printf("%lld %lld\n", kvs[0].end, y);
            printf("p2 %lld\n", kvs[0].end * 4000000 + y);
        }
    }
}

// 41
// 63
