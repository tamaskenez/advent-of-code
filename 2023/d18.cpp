#include "util.h"

namespace {
const string_view filename = "18.txt";
enum class VertDir { up, down };
VertDir getVertDir(const vector<AJ2>& points, int64_t idx) {
    int64_t i = (idx + int64_t(~points) - 1) % int64_t(~points);
    int64_t j = idx;
    int64_t k = (idx + 1) % int64_t(~points);
    optional<VertDir> ij, jk;
    if (points[i][0] < points[j][0]) {
        ij = VertDir::down;
    }
    if (points[i][0] > points[j][0]) {
        ij = VertDir::up;
    }
    if (points[j][0] < points[k][0]) {
        jk = VertDir::down;
    }
    if (points[j][0] > points[k][0]) {
        jk = VertDir::up;
    }
    if (ij) {
        if (jk) {
            assert(*ij == *jk);
        }
        return *ij;
    } else {
        if (jk) {
            return *jk;
        } else {
            assert(false);
            throw std::runtime_error("");
        }
    }
}
}  // namespace

void d18(int q) {
    auto lines = ReadFileByLines(filename);
    AJ2 p{0, 0};
    map<int64_t, vector<pair<int64_t, int64_t>>> M;  //[row] = vector<{col, index}>
    vector<AJ2> points;                              //[index] = {r, c}
    vector<int64_t> rs;
    int64_t area = 0;
    for (int pass = 1; pass <= 2; ++pass) {
        if (pass == 2) {
            sort(BE(rs));
            rs.erase(unique(BE(rs)), rs.end());
        }
        for (auto& l : lines) {
            auto abc = Split(l, " ");
            assert(~abc == 3);
            assert(~abc[0] == 1);
            AJ2 d;
            int64_t n = 0;
            if (q == 1) {
                auto dircode = abc[0][0];
                n = must_from_chars<int>(abc[1]);
                switch (dircode) {
                    case 'U':
                        d = AJ2{-1, 0};
                        break;
                    case 'D':
                        d = AJ2{1, 0};
                        break;
                    case 'R':
                        d = AJ2{0, 1};
                        break;
                    case 'L':
                        d = AJ2{0, -1};
                        break;
                    default:
                        assert(false);
                }
            } else {
                assert(~abc[2] == 9);
                auto h = abc[2].substr(2, 5);
                MYU auto ec = from_chars(BE(h), n, 16).ec;
                assert(ec == errc());
                switch (abc[2][7]) {
                    case '3':
                        d = AJ2{-1, 0};
                        break;
                    case '1':
                        d = AJ2{1, 0};
                        break;
                    case '0':
                        d = AJ2{0, 1};
                        break;
                    case '2':
                        d = AJ2{0, -1};
                        break;
                    default:
                        assert(false);
                        throw std::runtime_error("");
                }
            }
            if (pass == 1) {
                rs.push_back(p[0]);
                p = p + d * n;
                area += n;
            } else {
                if (d[0] == 0) {
                    M[p[0]].push_back(make_pair(p[1], int64_t(~points)));
                    points.push_back(p);
                } else {
                    auto pa = p[0];
                    auto pb = p[0] + d[0] * n;
                    auto ita = lower_bound(BE(rs), pa);
                    auto itb = lower_bound(BE(rs), pb);
                    assert(d[1] == 0);
                    // [pa .. pb)
                    if (pa < pb) {
                        for (auto it = ita; it != itb; ++it) {
                            M[*it].push_back(make_pair(p[1], int64_t(~points)));
                            points.push_back(AJ2{*it, p[1]});
                        }
                    } else {
                        for (auto it = ita; it != itb; --it) {
                            M[*it].push_back(make_pair(p[1], int64_t(~points)));
                            points.push_back(AJ2{*it, p[1]});
                        }
                    }
                }
                p = p + d * n;
            }
        }
    }
    for (auto& [r, rr] : M) {
        sort(BE(rr));
        auto firstDir = getVertDir(points, rr[0].second);
        for (int64_t i = 1; i < int64_t(~rr); ++i) {
            auto idxdist = rr[i].second - rr[i - 1].second;
            if (abs(idxdist) == 1) {
                continue;
            }
            MYU auto dist = rr[i].first - rr[i - 1].first;
            assert(dist > 1);
            auto thisDir = getVertDir(points, rr[i - 1].second);
            if (thisDir == firstDir) {
                area += rr[i].first - rr[i - 1].first - 1;
            }
        }
    }
    for (auto it = M.begin();; ++it) {
        auto jt = next(it);
        if (jt == M.end()) {
            break;
        }
        auto& rra = it->second;
        auto& rrb = jt->second;
        auto height = jt->first - it->first - 1;
        if (height == 0) {
            continue;
        }
        assert(height > 0);
        set<int64_t> icommon, jcommon;
        for (auto& r : rra) {
            auto pa = points[(r.second + int64_t(~points) - 1) % int64_t(~points)];
            auto pb = points[r.second];
            auto pc = points[(r.second + 1) % int64_t(~points)];
            if (pa[0] > pb[0] || pc[0] > pb[0]) {
                icommon.insert(pb[1]);
            }
        }
        for (auto& r : rrb) {
            auto pa = points[(r.second + int64_t(~points) - 1) % int64_t(~points)];
            auto pb = points[r.second];
            auto pc = points[(r.second + 1) % int64_t(~points)];
            if (pa[0] < pb[0] || pc[0] < pb[0]) {
                jcommon.insert(pb[1]);
            }
        }
        assert(icommon == jcommon);
        assert(~icommon >= 2);
        assert(IsEven(~icommon));
        for (auto itc = icommon.begin(); itc != icommon.end(); advance(itc, 2)) {
            auto itd = next(itc);
            assert(itd != icommon.end());
            auto w = *itd - *itc - 1;
            assert(w >= 0);
            area += w * height;
        }
    }
    printf("p%d %lld\n", q, area);
}

void d18() {
    // d18(1);
    d18(2);
}
