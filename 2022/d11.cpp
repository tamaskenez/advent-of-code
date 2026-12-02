#include "util.h"

struct Monkey {
    int id;
    vector<int64_t> items;
    optional<int64_t> oprhsnum;
    bool oprhsisold;
    char op;
    int64_t testrhs;
    int monkeyiftrue, monkeyiffalse;
    int64_t inspectionCount = 0;
};

void d11_2();

void DoOneRound(vector<Monkey>& monkeys) {
    for (auto& m : monkeys) {
        vector<int64_t> items = std::move(m.items);
        m.items.clear();
        for (auto& wl : items) {
            m.inspectionCount++;
            int64_t rhs;
            if (m.oprhsnum) {
                rhs = *m.oprhsnum;
                assert(!m.oprhsisold);
            } else {
                assert(m.oprhsisold);
                rhs = wl;
            }
            switch (m.op) {
                case '+':
                    wl = wl + rhs;
                    break;
                case '*':
                    wl = wl * rhs;
                    break;
                default:
                    assert(false);
            }
            wl = wl / 3;
            if (wl % m.testrhs == 0) {
                monkeys[m.monkeyiftrue].items.push_back(wl);
            } else {
                monkeys[m.monkeyiffalse].items.push_back(wl);
            }
        }
    }
}

void DoOneRound2(vector<Monkey>& monkeys, int64_t M) {
    for (auto& m : monkeys) {
        vector<int64_t> items = std::move(m.items);
        m.items.clear();
        for (auto& wl : items) {
            m.inspectionCount++;
            int64_t rhs;
            if (m.oprhsnum) {
                rhs = *m.oprhsnum;
                assert(!m.oprhsisold);
            } else {
                assert(m.oprhsisold);
                rhs = wl;
            }
            switch (m.op) {
                case '+':
                    wl = wl + rhs;
                    break;
                case '*':
                    wl = wl * rhs;
                    break;
                default:
                    assert(false);
            }
            wl = wl % M;
            // wl = wl / 3;
            if (wl % m.testrhs == 0) {
                monkeys[m.monkeyiftrue].items.push_back(wl);
            } else {
                monkeys[m.monkeyiffalse].items.push_back(wl);
            }
        }
    }
}

static const std::string filename = "11.txt";

void d11() {
    auto lines = ReadFileByLines(filename);
    auto mls = SplitIf(span(lines), [](auto& l) {
        return l.empty();
    });
    vector<Monkey> monkeys;
    int id = 0;
    for (auto& ml : mls) {
        auto startingItems = StringToInt64s(ml[1]);
        auto opparts = Split(ml[2], " ");
        optional<int64_t> oprhsnum;
        bool oprhsisold = false;
        if (isdigit(opparts.back()[0])) {
            oprhsnum = must_from_chars<int64_t>(opparts.back());
        } else if (opparts.back() == "old") {
            oprhsisold = true;
        } else {
            assert(false);
        }
        MYU auto op = opparts[opparts.size() - 2];
        assert(~op == 1);
        auto testrhs = FindReadInt64(ml[3]);
        auto monkeyiftrue = FindReadInt(ml[4]);
        auto monkeyiffalse = FindReadInt(ml[5]);
        monkeys.push_back(Monkey{.id = id++,
                                 .items = startingItems,
                                 .oprhsnum = oprhsnum,
                                 .oprhsisold = oprhsisold,
                                 .op = op[0],
                                 .testrhs = testrhs,
                                 .monkeyiftrue = monkeyiftrue,
                                 .monkeyiffalse = monkeyiffalse});
        printf("");
    }
    for (int i = 0; i < 20; ++i) {
        DoOneRound(monkeys);
    }
    vector<int64_t> icount;
    for (auto& m : monkeys) {
        icount.push_back(m.inspectionCount);
    }
    sort(BE(icount));
    reverse(BE(icount));
    printf("p1 %lld\n", icount[0] * icount[1]);
    d11_2();
}

void d11_2() {
    auto lines = ReadFileByLines(filename);
    auto mls = SplitIf(span(lines), [](auto& l) {
        return l.empty();
    });
    vector<Monkey> monkeys;
    int id = 0;
    for (auto& ml : mls) {
        auto startingItems = StringToInt64s(ml[1]);
        auto opparts = Split(ml[2], " ");
        optional<int64_t> oprhsnum;
        bool oprhsisold = false;
        if (isdigit(opparts.back()[0])) {
            oprhsnum = must_from_chars<int64_t>(opparts.back());
        } else if (opparts.back() == "old") {
            oprhsisold = true;
        } else {
            assert(false);
        }
        MYU auto op = opparts[opparts.size() - 2];
        assert(~op == 1);
        auto testrhs = FindReadInt64(ml[3]);
        auto monkeyiftrue = FindReadInt(ml[4]);
        auto monkeyiffalse = FindReadInt(ml[5]);
        monkeys.push_back(Monkey{.id = id++,
                                 .items = startingItems,
                                 .oprhsnum = oprhsnum,
                                 .oprhsisold = oprhsisold,
                                 .op = op[0],
                                 .testrhs = testrhs,
                                 .monkeyiftrue = monkeyiftrue,
                                 .monkeyiffalse = monkeyiffalse});
    }
    int64_t M = monkeys[0].testrhs;
    for (size_t i = 1; i < ~monkeys; ++i) {
        M = lcm(M, monkeys[i].testrhs);
    }
    for (int i = 0; i < 10000; ++i) {
        DoOneRound2(monkeys, M);
    }
    vector<int64_t> icount;
    for (auto& m : monkeys) {
        icount.push_back(m.inspectionCount);
    }
    sort(BE(icount));
    reverse(BE(icount));
    printf("p2 %lld\n", icount[0] * icount[1]);
}

// 32

// 218950768 low
