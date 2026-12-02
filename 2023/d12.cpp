#include "util.h"

struct MapKey {
    string_view rec;
    span<const int> groups;
    std::strong_ordering operator<=>(const MapKey& y) const {
        auto r = rec <=> y.rec;
        if (r != strong_ordering::equal) {
            return r;
        }
        assert(rec == y.rec);
        if (equal(BE(groups), BE(y.groups))) {
            return strong_ordering::equal;
        }
        return lexicographical_compare(BE(groups), BE(y.groups)) ? strong_ordering::less
                                                                 : strong_ordering::greater;
    }
};

map<MapKey, int64_t> cache;

int64_t GetNumWaysCore(string_view rec, span<const int> groups);

int64_t GetNumWays(string_view rec, span<const int> groups) {
    auto key = MapKey{.rec = rec, .groups = groups};
    auto it = cache.find(key);
    if (it != cache.end()) {
        return it->second;
    }
    int64_t nw = GetNumWaysCore(rec, groups);
    cache[key] = nw;
    return nw;
}

int64_t GetNumWaysCore(string_view rec, span<const int> groups) {
    while (!rec.empty() && rec[0] == '.') {
        rec.remove_prefix(1);
    }
    if (rec.empty()) {
        return groups.empty() ? 1 : 0;
    }
    if (groups.empty()) {
        return rec.find('#') == string_view::npos ? 1 : 0;
    }

    auto g = groups[0];
    int minnumcharsforgroups = sum(groups) + int(~groups) - 1;

    int64_t ways = 0;
    while (minnumcharsforgroups <= int(~rec)) {
        // First g must be # or ?, then . or ?
        bool ok = true;
        for (int i = 0; i < g; ++i) {
            if (!(rec[i] == '#' || rec[i] == '?')) {
                ok = false;
                break;
            }
        }
        if (ok) {
            if (!(int(~rec) == g || rec[g] == '.' || rec[g] == '?')) {
                ok = false;
            }
        }
        if (ok) {
            ways +=
                GetNumWays(int(~rec) == g ? string_view() : rec.substr(g + 1), groups.subspan(1));
        }
        if (rec[0] == '#') {
            break;
        }
        rec.remove_prefix(1);
    }

    return ways;
}

void d12_2();
void d12() {
    auto lines = ReadFileByLines("12.txt");
    int64_t sum = 0;
    for (auto& l : lines) {
        auto ab = Split(l, " ");
        assert(~ab == 2);
        auto groups = StringToInts(ab[1]);
        auto rec = ab[0];
        auto nw = GetNumWays(rec, span(groups));
        cache.clear();
        // printf("- %d\n", nw);
        sum += nw;
    }
    printf("p1 %lld\n", sum);
    d12_2();
}

void d12_2() {
    auto lines = ReadFileByLines("12.txt");
    int64_t sum = 0;
    for (auto& l : lines) {
        auto ab = Split(l, " ");
        assert(~ab == 2);
        auto groups0 = StringToInts(ab[1]);
        vector<int> groups;
        for (int i = 0; i < 5; ++i) {
            groups.insert(groups.end(), BE(groups0));
        }
        auto rec = string(ab[0]) + "?" + string(ab[0]) + "?" + string(ab[0]) + "?" + string(ab[0])
                 + "?" + string(ab[0]);
        auto nw = GetNumWays(rec, span(groups));
        cache.clear();
        // printf("- %d\n", nw);
        sum += nw;
    }
    printf("p2 %lld\n", sum);
}

// 37
// 1099293122 low
// 620176575774938 low
// 1:07
