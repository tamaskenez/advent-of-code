#include "util.h"

struct Rope;
AI2 fix_tail(const Rope& r);

struct Rope {
    AI2 h = AI2{0, 0};
    AI2 t = AI2{0, 0};
    void move_to(AI2 newh) {
        auto d = newh - h;
        assert(max(abs(d[0]), abs(d[1])) <= 1);
        h = newh;
        t = fix_tail(*this);
        d = h - t;
        assert(max(abs(d[0]), abs(d[1])) <= 1);
    }
};

AI2 fix_tail(const Rope& r) {
    auto d = r.h - r.t;
    auto q = max(abs(d[0]), abs(d[1]));
    if (q <= 1) {
        return r.t;
    }
    assert(q == 2);
    return r.t + AI2{clamp(d[0], -1, 1), clamp(d[1], -1, 1)};
}

static const string fn = "09.txt";

void d9_2() {
    auto lines = ReadFileByLinesNoTrim(fn);
    vector<Rope> ropes(9);
    set<AI2> tails;
    for (auto& a : lines) {
        auto vv = Split(a, " ");
        assert(~vv == 2);
        char letter = vv[0][0];
        auto num = FindReadInt(vv[1]);
        AI2 d;
        switch (letter) {
            case 'R':
                d = AI2{1, 0};
                break;
            case 'L':
                d = AI2{-1, 0};
                break;
            case 'U':
                d = AI2{0, 1};
                break;
            case 'D':
                d = AI2{0, -1};
                break;
                assert(false);
        }
        for (int i = 0; i < num; ++i) {
            ropes[0].move_to(ropes[0].h + d);
            for (size_t j = 1; j < ~ropes; ++j) {
                ropes[j].move_to(ropes[j - 1].t);
            }
            tails.insert(ropes.back().t);
        }
    }
    printf("p2 %zu\n", ~tails);
}

void d9() {
    auto lines = ReadFileByLinesNoTrim(fn);
    Rope rope{.h = AI2{0, 0}, .t = AI2{0, 0}};
    set<AI2> tails;
    for (auto& a : lines) {
        auto vv = Split(a, " ");
        assert(~vv == 2);
        char letter = vv[0][0];
        auto num = FindReadInt(vv[1]);
        AI2 d;
        switch (letter) {
            case 'R':
                d = AI2{1, 0};
                break;
            case 'L':
                d = AI2{-1, 0};
                break;
            case 'U':
                d = AI2{0, 1};
                break;
            case 'D':
                d = AI2{0, -1};
                break;
                assert(false);
        }
        for (int i = 0; i < num; ++i) {
            rope.h += d;
            rope.t = fix_tail(rope);
            tails.insert(rope.t);
        }
    }
    printf("p1 %zu\n", ~tails);
    d9_2();
}

// 17
