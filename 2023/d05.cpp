#include "util.h"

struct Iv {
    int64_t beg, end;
};

bool CompareIvBeg(const Iv& x, const Iv& y) {
    return x.beg < y.beg;
}

using Ivs = vector<Iv>;

struct Range {
    Iv from, to;
    optional<int64_t> transform(int64_t x) const {
        if (from.beg <= x && x < from.end) {
            return x - from.beg + to.beg;
        }
        return nullopt;
    }
    // Return transformed ivs and nontransformed, remainder of ivs
    pair<optional<Iv>, Ivs> transform_iv(Iv iv) const {
        if (iv.end <= from.beg || from.end <= iv.beg) {
            return {nullopt, Ivs({iv})};
        }
        auto beg = max(iv.beg, from.beg);
        auto end = min(iv.end, from.end);
        auto transformed = Iv{beg - from.beg + to.beg, end - from.beg + to.beg};
        Ivs rest;
        if (iv.beg < from.beg) {
            rest.push_back(Iv{iv.beg, from.beg});
        }
        if (from.end < iv.end) {
            rest.push_back(Iv{from.end, iv.end});
        }
        return {transformed, std::move(rest)};
    }

    // Return transformed ivs and nontransformed, remainder of ivs
    pair<Ivs, Ivs> transform_ivs(vector<Iv> ivs) const {
        Ivs transformed_result;
        Ivs rest_result;

        for (auto iv : ivs) {
            optional<Iv> transformed;
            Ivs rest;
            tie(transformed, rest) = transform_iv(iv);
            if (transformed) {
                transformed_result.push_back(*transformed);
            }
            append_range(rest_result, rest);
        }
        return {std::move(transformed_result), std::move(rest_result)};
    }
};

Ivs normalize_ivs(Ivs ivs) {
    ranges::sort(ivs, &CompareIvBeg);
    Ivs result;
    result.reserve(~ivs);
    for (auto& iv : ivs) {
        if (iv.beg == iv.end) {
            continue;
        }
        if (result.empty() || result.back().end < iv.beg) {
            result.push_back(iv);
            continue;
        }
        assert(result.back().beg <= iv.beg && iv.beg <= result.back().end);
        result.back().end = max(result.back().end, iv.end);
    }
    return result;
}

struct Map {
    vector<Range> ranges;
    void clear() {
        ranges.clear();
    }
    int64_t transform(int64_t x) const {
        for (auto& r : ranges) {
            if (auto y = r.transform(x)) {
                return *y;
            }
        }
        return x;
    }
    Ivs transform_ivs(Ivs ivs) const {
        Ivs transformeds_result;
        for (auto& r : ranges) {
            Ivs transformeds;
            tie(transformeds, ivs) = r.transform_ivs(ivs);
            append_range(transformeds_result, transformeds);
        }
        append_range(transformeds_result, ivs);
        return normalize_ivs(std::move(transformeds_result));
    }
};

void d5() {
    auto lines = ReadFileByLines("05.txt");
    auto l_seeds = lines[0];
    auto seeds = StringsToInt64s(GetDigitGroups(l_seeds));
    vector<Map> maps;
    optional<Map> cmap;
    for (size_t i = 1; i < ~lines; ++i) {
        auto& line = lines[i];
        if (line.empty()) {
            continue;
        }
        if (line.find(':') != string_view::npos) {
            if (cmap) {
                maps.push_back(*cmap);
                cmap.reset();
            }
        } else {
            if (!cmap) {
                cmap.emplace();
            }
            auto is = StringsToInt64s(GetDigitGroups(line));
            assert(~is == 3);
            auto r = Range{.from = Iv{is[1], is[1] + is[2]}, .to = Iv{is[0], is[0] + is[2]}};
            cmap->ranges.push_back(r);
        }
    }
    if (cmap) {
        maps.push_back(*cmap);
        cmap.reset();
    }

    int64_t minloc = INT64_MAX;
    for (auto s : seeds) {
        for (auto& m : maps) {
            s = m.transform(s);
        }
        minloc = min(minloc, s);
    }
    printf("p1 %lld\n", minloc);

    assert(IsEven(~seeds));
    minloc = INT64_MAX;
    for (size_t i = 0; i < ~seeds; i += 2) {
        auto iv = Iv{seeds[i], seeds[i] + seeds[i + 1]};
        vector<Iv> ivs({iv});
        for (auto& m : maps) {
            ivs = m.transform_ivs(ivs);
        }
        assert(!ivs.empty());
        minloc = min(ivs[0].beg, minloc);
    }
    printf("p2 %lld\n", minloc);
}

// too low 353502513

// 23, 31
// 1:28
