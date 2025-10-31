#include "util.h"

namespace {
const string_view filename = "19.txt";
struct Cond {
    char rating, op;
    int num;
};
struct Rule {
    optional<Cond> cond;
    string target;
};

struct Iv {
    int b, e;
    int64_t length() const {
        assert(b <= e);
        return e - b;
    }
};
using Thing2 = array<Iv, 4>;

int64_t HowManyAccepted(const map<string, vector<Rule>>& workflows,
                        Thing2 t,
                        const string& nextwf,
                        int nextrule) {
    if (nextwf == "R") {
        return 0;
    }
    if (nextwf == "A") {
        return t[0].length() * t[1].length() * t[2].length() * t[3].length();
    }
    auto& wf = workflows.at(nextwf);
    auto& r = wf[nextrule];
    if (r.cond) {
        constexpr string_view xmas = "xmas";
        auto idx = xmas.find(r.cond->rating);
        assert(idx != string_view::npos);
        optional<Thing2> ttrue, tfalse;
        switch (r.cond->op) {
            case '<':
                if (t[idx].b < r.cond->num) {
                    ttrue = t;
                    auto iv = Iv{t[idx].b, min(t[idx].e, r.cond->num)};
                    assert(iv.length() > 0);
                    ttrue->at(idx) = iv;
                }
                if (r.cond->num <= t[idx].e - 1) {
                    tfalse = t;
                    auto iv = Iv{max(t[idx].b, r.cond->num), t[idx].e};
                    assert(iv.length() > 0);
                    tfalse->at(idx) = iv;
                }
                break;
            case '>':
                if (r.cond->num + 1 < t[idx].e) {
                    ttrue = t;
                    auto iv = Iv{max(t[idx].b, r.cond->num + 1), t[idx].e};
                    assert(iv.length() > 0);
                    ttrue->at(idx) = iv;
                }
                if (t[idx].b <= r.cond->num) {
                    tfalse = t;
                    auto iv = Iv{t[idx].b, min(t[idx].e, r.cond->num + 1)};
                    assert(iv.length() > 0);
                    tfalse->at(idx) = iv;
                }
                break;
            default:
                assert(false);
        }
        int64_t s = 0;
        if (tfalse) {
            s += HowManyAccepted(workflows, *tfalse, nextwf, nextrule + 1);
        }
        if (ttrue) {
            s += HowManyAccepted(workflows, *ttrue, r.target, 0);
        }
        return s;
    } else {
        return HowManyAccepted(workflows, t, r.target, 0);
    }
}

}  // namespace

void d19() {
    map<string, vector<Rule>> workflows;
    auto lines = ReadFileByLines(filename);
    auto fs = SplitIf(span(lines), [](auto& x) {
        return x.empty();
    });
    assert(~fs == 2);
    MYU auto& wfs = fs[0];
    for (auto wf : wfs) {
        auto b = wf.find('{');
        assert(!wf.empty());
        assert(b != string_view::npos);
        MYU auto name = wf.substr(0, b);
        assert(wf.back() == '}');
        MYU auto rules = wf.substr(b + 1, ~wf - b - 2);
        auto rs = Split(rules, ",");
        std::vector<Rule> vrs;
        for (auto r : rs) {
            auto bb = Split(r, ":");
            string_view target, cond;
            optional<Cond> maybeCond;
            if (~bb == 1) {
                target = bb[0];
            } else if (~bb == 2) {
                cond = bb[0];
                assert(~cond >= 3);
                char rating = cond[0];
                char op = cond[1];
                int num = must_from_chars<int>(cond.substr(2));
                maybeCond = Cond{rating, op, num};
                target = bb[1];
            } else {
                assert(false);
            }
            vrs.push_back(Rule{.cond = maybeCond, .target = string(target)});
        }
        workflows[string(name)] = vrs;
    }
    using Thing = array<int, 4>;
    vector<Thing> things;
    for (auto f : fs[1]) {
        assert(!f.empty() && f[0] == '{' && f.back() == '}');
        auto qs = Split(f.substr(1, ~f - 2), ",");
        assert(~qs == 4);
        array<int, 4> ratings;
        for (int i = 0; i < 4; ++i) {
            auto we = Split(qs[i], "=");
            assert(~we == 2);
            ratings[i] = must_from_chars<int>(we[1]);
        }
        things.push_back(ratings);
    }
    MYU auto& rs = fs[1];

    int64_t s = 0;
    for (auto& t : things) {
        string nextwf = "in";
        for (;;) {
            auto& wf = workflows.at(nextwf);
            string target;
            for (auto& r : wf) {
                if (r.cond) {
                    constexpr string_view xmas = "xmas";
                    auto idx = xmas.find(r.cond->rating);
                    assert(idx != string_view::npos);
                    bool b;
                    switch (r.cond->op) {
                        case '<':
                            b = t[idx] < r.cond->num;
                            break;
                        case '>':
                            b = t[idx] > r.cond->num;
                            break;
                        default:
                            b = false;
                            throw std::runtime_error("");
                            assert(false);
                    }
                    if (b) {
                        target = r.target;
                    }
                } else {
                    target = r.target;
                }
                if (!target.empty()) {
                    break;
                }
            }
            assert(!target.empty());
            if (target == "R") {
                printf("R\n");
                break;
            } else if (target == "A") {
                printf("A\n");
                s += sum(t);
                break;
            } else {
                nextwf = target;
            }
        }
    }
    printf("p1 %lld\n", s);

    Thing2 thing2;
    thing2.fill(Iv{1, 4001});
    printf("p2 %lld\n", HowManyAccepted(workflows, thing2, "in", 0));
}
// 38
// 1:19

// 488 too low
