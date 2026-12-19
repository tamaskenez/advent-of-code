#include "../common/util.h"

using Coord = double;
using Loc = array<Coord, 2>;

Loc ToLoc(string_view sv)
{
    auto ws = Split(sv, ",");
    assert(ws.size() == 2);
    int v1, v2;
    if (ws[0][0] == '+') {
        ws[0].remove_prefix(1);
    }
    if (ws[1][0] == '+') {
        ws[1].remove_prefix(1);
    }
    auto r = std::from_chars(ws[0].begin(), ws[0].end(), v1);
    assert(r.ec == std::errc());
    r = std::from_chars(ws[1].begin(), ws[1].end(), v2);
    assert(r.ec == std::errc());
    return Loc{Coord(v1), Coord(v2)};
}

struct Group
{
    map<string, Loc> vars;
};

constexpr int abs_group_ix = 0;
struct Wsp
{
    Wsp() : next_group_ix(abs_group_ix + 1), absg(groups[abs_group_ix]) {}

    int next_group_ix;
    map<int, Group> groups;
    Group& absg;
    map<string, int> v2g;
    Loc val(const string& a) const { return groups.at(v2g.at(a)).vars.at(a); }
    void add_at(string var, Loc loc)
    {
        auto it = v2g.find(var);
        if (it == v2g.end()) {
            groups[abs_group_ix].vars.emplace(var, loc);
            assert(!v2g.contains(var));
            v2g[var] = abs_group_ix;
        } else {
            auto gix = it->second;
            // var_loc_in_group + d = loc
            auto d = loc - groups.at(gix).vars.at(var);
            add_group_plus_offset_to_group(gix, d, abs_group_ix);
        }
    }
    int get_or_create_var_gix(string a)
    {
        auto agit = v2g.find(a);
        if (agit == v2g.end()) {
            auto agix = next_group_ix++;
            assert(!groups.contains(agix));
            auto& g = groups[agix];
            g.vars.emplace(a, Loc{0, 0});
            auto itb = v2g.emplace(a, agix);
            assert(itb.second);
            return agix;
        } else {
            assert(v2g.at(a) == agit->second);
            return agit->second;
        }
    }
    void add_from(string a, Loc d, string b)
    {
        int agix = get_or_create_var_gix(a);
        int bgix = get_or_create_var_gix(b);
        if (agix == abs_group_ix && bgix == abs_group_ix) {
            // Verify.
            auto aloc = absg.vars.at(a);
            auto bloc = absg.vars.at(b);
            assert(aloc == d + bloc);
            return;
        }
        if (bgix == abs_group_ix) {
            swap(a, b);
            swap(agix, bgix);
            d = Loc{0, 0} - d;
        }
        assert(bgix != abs_group_ix);
        // Merge group b into a.
        // a = d + b_new_loc
        // b_new_loc = a - d
        // b_new_loc = b + b_offset
        // a - d = b + b_offset
        // b_offset = a - d - b
        auto& ag = groups.at(agix);
        auto& bg = groups.at(bgix);
        auto b_offset = ag.vars.at(a) - d - bg.vars.at(b);
        add_group_plus_offset_to_group(bgix, b_offset, agix);
    }
    void add_group_plus_offset_to_group(int bgix, Loc b_offset, int agix)
    {
        assert(agix != bgix);
        if (bgix == abs_group_ix) {
            swap(agix, bgix);
            b_offset = Loc{0.0, 0.0} - b_offset;
        }
        auto& ag = groups.at(agix);
        auto& bg = groups.at(bgix);
        for (auto& [var, loc] : bg.vars) {
            auto itb = ag.vars.emplace(var, loc + b_offset);
            assert(itb.second);
            assert(v2g.at(var) == bgix);
            v2g[var] = agix;
        }
        groups.erase(bgix);
    }
    bool apply_between_rule(string m, string a, string b)
    {
        auto mgix = get_or_create_var_gix(m);
        auto agix = get_or_create_var_gix(a);
        auto bgix = get_or_create_var_gix(b);
        if (mgix != agix && mgix != bgix && agix != bgix) {
            // All in different groups.
            return false;
        }
        if (mgix == agix && mgix == bgix) {
            // All in same group, verify.
            auto mv = groups.at(mgix).vars.at(m);
            auto av = groups.at(agix).vars.at(a);
            auto bv = groups.at(bgix).vars.at(b);
            assert(mv == (av + bv) / 2.0);
            return true;
        }
        // 112, AA1, 11A
        // 121, A1A, 1A1
        // 122, A11, 1AA
        if (mgix == bgix) {
            assert(mgix != agix);
            swap(agix, bgix);
            swap(a, b);
        }
        if (mgix == agix) {
            // 112, AA1, 11A
            assert(agix != bgix);
            auto& mag = groups.at(mgix);
            auto& bg = groups.at(bgix);
            if (bgix != abs_group_ix) {
                // Add group b to m,a
                // (a + b_new_loc) / 2 = m
                // b_new_loc = b + b_offset
                // b_new_loc = 2 * m - a
                // b_offset = 2 * m - a - b
                auto b_offset = 2.0 * mag.vars.at(m) - mag.vars.at(a) - bg.vars.at(b);
                add_group_plus_offset_to_group(bgix, b_offset, mgix);
            } else {
                assert(mgix != abs_group_ix);
                // Add group m, a to b
                // m + ma_offset = (a + ma_offset + b) / 2
                // ma_offset = a + b - 2 * m
                auto ma_offset = mag.vars.at(a) + bg.vars.at(b) - 2.0 * mag.vars.at(m);
                add_group_plus_offset_to_group(mgix, ma_offset, bgix);
            }
            return true;
        }
        // 122, A11, 1AA
        assert(mgix != agix && agix == bgix);
        auto& mg = groups.at(mgix);
        auto& abg = groups.at(agix);
        if (agix != abs_group_ix) {
            // Merge group a, b into m
            // m = (a + ab_offset + b + ab_offset) / 2
            // ab_offset = m - (a + b) / 2
            auto ab_offset = mg.vars.at(m) - (abg.vars.at(a) + abg.vars.at(b)) / 2.0;
            add_group_plus_offset_to_group(agix, ab_offset, mgix);
        } else {
            assert(agix == abs_group_ix);
            // Merge group m into a, b
            // m + m_offset = (a + b) / 2
            // m_offset = (a + b) / 2 - m
            auto m_offset = (abg.vars.at(a) + abg.vars.at(b)) / 2.0 - mg.vars.at(m);
            add_group_plus_offset_to_group(mgix, m_offset, agix);
        }
        return true;
    }
    void apply_overlapping_rules(string m1, string a1, string b1, string m2, string a2, string b2)
    {
        auto m1gix = v2g.at(m1);
        auto a1gix = v2g.at(a1);
        auto b1gix = v2g.at(b1);
        auto m2gix = v2g.at(m2);
        auto a2gix = v2g.at(a2);
        auto b2gix = v2g.at(b2);
        if (a1gix == b2gix || b1gix == a2gix) {
            swap(a2, b2);
            swap(a2gix, b2gix);
        }
        if (b1gix != b2gix) {
            swap(a1, b1);
            swap(a1gix, b1gix);
            swap(a2, b2);
            swap(a2gix, b2gix);
        }
        if (m1gix != m2gix && a1gix == a2gix && b1gix == b2gix) {
            // m1             = (a1 + a_offset + b1 + b_offset) / 2
            // m2 + m2_offset = (a2 + a_offset + b2 + b_offset) / 2
            // m2_offset = (a2 + b2 - a1 - b1) / 2 + m1 - m2
            auto m2_offset = (val(a2) + val(b2) - val(a1) - val(b1)) / 2.0 + val(m1) - val(m2);
            add_group_plus_offset_to_group(m2gix, m2_offset, m1gix);
            return;
        }
        if (m1gix == m2gix && a1gix != a2gix && b1gix == b2gix) {
            // m1 + m_offset = (a1             + b1 + b_offset) / 2
            // m2 + m_offset = (a2 + a2_offset + b2 + b_offset) / 2
            // a2_offset = 2 * (m2 - m1) - a2 + a1 - b2 + b1
            auto a2_offset = 2.0 * (val(m2) - val(m1)) - val(a2) + val(a1) - val(b2) + val(b1);
            add_group_plus_offset_to_group(a2gix, a2_offset, a1gix);
            return;
        }
        assert(false);
        NOP;
    }
};

struct BetweenRule
{
    string m, a, b;
};

void p1()
{
    vector<BetweenRule> between_rules;
    const auto input = ReadFileByLines(INPUT_DIR "/07.txt");
    Wsp wsp;
    for (const auto& line : input) {
        const auto ws = Split(line, " ");
        assert(ws[1] == "is");
        const auto what = string(ws[0]);
        if (ws[2] == "at") {
            const auto ii = ToLoc(ws[3]);
            wsp.add_at(what, ii);
        } else if (ws[2] == "between") {
            assert(ws[4] == "and");
            const auto a = string(ws[3]);
            const auto b = string(ws[5]);
            between_rules.emplace_back(BetweenRule{what, a, b});
        } else {
            assert(ws[3] == "from");
            const auto ii = ToLoc(ws[2]);
            const auto a = string(ws[4]);
            wsp.add_from(what, ii, a);
        }
    }
    auto use_between_rules_until_changing = [&]() {
        for (;;) {
            vector<BetweenRule> unused_between_rules;
            for (auto& br : between_rules) {
                if (!wsp.apply_between_rule(br.m, br.a, br.b)) {
                    unused_between_rules.emplace_back(br);
                }
            }
            if (unused_between_rules.size() == between_rules.size()) {
                break;
            }
            between_rules = unused_between_rules;
        }
    };
    use_between_rules_until_changing();
    auto shovel_loc = wsp.absg.vars.at("SHOVEL");
    println("SHOVEL: {},{}", shovel_loc[0], shovel_loc[1]);

    auto find_overlapping_between_rule = [&]() -> optional<pair<int, int>> {
        struct Best
        {
            ptrdiff_t n;
            size_t i, j;
        };
        optional<Best> best;
        for (size_t i = 0; i + 1 < between_rules.size(); ++i) {
            auto& ri = between_rules.at(i);
            auto mgix = wsp.v2g.at(ri.m);
            auto agix = wsp.v2g.at(ri.a);
            auto bgix = wsp.v2g.at(ri.b);
            assert(mgix != agix && mgix != bgix && agix != bgix);
            for (size_t j = i + 1; j < between_rules.size(); ++j) {
                auto& rj = between_rules.at(j);
                auto mgjx = wsp.v2g.at(rj.m);
                auto agjx = wsp.v2g.at(rj.a);
                auto bgjx = wsp.v2g.at(rj.b);
                assert(mgjx != agjx && mgjx != bgjx && agjx != bgjx);
                if (agix == bgjx || bgix == agjx) {
                    swap(agjx, bgjx);
                }
                bool meq = mgix == mgjx;
                bool aeq = agix == agjx;
                bool beq = bgix == bgjx;
                int neq = int(meq) + int(aeq) + int(beq);
                if (neq != 2) {
                    continue;
                }
                array<int, 6> vs = {mgix, agix, bgix, mgjx, agjx, bgjx};
                sort(BE(vs));
                auto n = unique(BE(vs)) - vs.begin();
                assert(3 <= n && n <= 6);
                if (n < 6) {
                    if (!best || n < best->n) {
                        best = Best{n, i, j};
                        if (n == 3) {
                            return pair(best->i, best->j);
                        }
                    }
                }
            }
        }
        if (best) {
            return pair(best->i, best->j);
        }
        return nullopt;
    };

    for (;;) {
        println("Between rules: {}, groups: {}", between_rules.size(), wsp.groups.size());
        auto ij = find_overlapping_between_rule();
        if (!ij) {
            break;
        }
        auto [i, j] = *ij;
        assert(i < j);
        auto& ri = between_rules.at(i);
        auto& rj = between_rules.at(j);
        wsp.apply_overlapping_rules(ri.m, ri.a, ri.b, rj.m, rj.a, rj.b);
        use_between_rules_until_changing();
    }
    println("Between rules: {}, groups: {}", between_rules.size(), wsp.groups.size());

#if 1
    for (auto& br : between_rules) {
        auto mgix = wsp.v2g.at(br.m);
        auto agix = wsp.v2g.at(br.a);
        auto bgix = wsp.v2g.at(br.b);
        auto mgs = wsp.groups.at(mgix).vars.size();
        auto ags = wsp.groups.at(agix).vars.size();
        auto bgs = wsp.groups.at(bgix).vars.size();
        println("magix: {} {} {} size: {} {} {}", mgix, agix, bgix, mgs, ags, bgs);
    }
#endif

    auto xgix = wsp.v2g.at("X");
    auto& xg = wsp.groups.at(xgix);
    auto xv = wsp.val("X");
    println("X group {}, size {}, val {},{}", xgix, xg.vars.size(), xv[0], xv[1]);
    NOP;
}

int main()
{
    p1();
    return 0;
}
