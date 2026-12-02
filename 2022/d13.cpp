#include "util.h"

struct List {
    List()
        : list(vector<List*>()) {}
    explicit List(int i)
        : list(i) {}
    variant<vector<List*>, int> list;
};

pair<int, string_view> ParseInt(string_view sv) {
    assert(!sv.empty());
    int i = -1;
    while (i + 1 < int(~sv) && isdigit(sv[i + 1])) {
        ++i;
    }
    assert(i >= 0);
    auto r = must_from_chars<int>(sv.substr(0, i + 1));
    sv.remove_prefix(i + 1);
    return {r, sv};
}
pair<List*, string_view> ParseList(string_view sv) {
    assert(!sv.empty());
    assert(sv.front() == '[');
    sv.remove_prefix(1);
    auto* v = new List();
    for (;;) {
        assert(!sv.empty());
        if (sv[0] == ']') {
            sv.remove_prefix(1);
            return {v, sv};
        }
        if (sv[0] == '[') {
            List* vitem;
            tie(vitem, sv) = ParseList(sv);
            get<0>(v->list).push_back(vitem);
        } else {
            assert(isdigit(sv[0]));
            int iitem;
            tie(iitem, sv) = ParseInt(sv);
            get<0>(v->list).push_back(new List(iitem));
        }
        assert(!sv.empty());
        if (sv[0] == ',') {
            sv.remove_prefix(1);
        }
    }
}

bool ListLess(List* x, List* y) {
    if (x->list.index() == 0) {
        auto xl = get<0>(x->list);
        if (y->list.index() == 0) {
            auto yl = get<0>(y->list);
            for (size_t i = 0; i < min(~xl, ~yl); ++i) {
                if (ListLess(xl[i], yl[i])) {
                    return true;
                } else {
                    if (ListLess(yl[i], xl[i])) {
                        return false;
                    }
                }
            }
            return ~xl < ~yl;
        } else {
            auto* yl = new List;
            get<0>(yl->list).push_back(y);
            return ListLess(x, yl);
        }
    } else {
        if (y->list.index() == 0) {
            auto* xl = new List;
            get<0>(xl->list).push_back(x);
            return ListLess(xl, y);
        } else {
            return get<1>(x->list) < get<1>(y->list);
        }
    }
}

void d13() {
    auto lines = ReadFileByLines("13.txt");
    auto mns = SplitIf(span(lines), [](const string& s) {
        return s.empty();
    });
    int sum = 0;
    int pairidx = 1;
    vector<List*> allLists;
    for (auto& mn : mns) {
        assert(~mn == 2);
        auto l1 = ParseList(mn[0]);
        assert(l1.second.empty());
        allLists.push_back(l1.first);
        auto l2 = ParseList(mn[1]);
        assert(l2.second.empty());
        allLists.push_back(l2.first);
        if (ListLess(l1.first, l2.first)) {
            sum += pairidx;
        }
        ++pairidx;
    }
    auto d2 = new List();
    get<0>(d2->list).push_back(new List(2));
    auto d6 = new List();
    get<0>(d6->list).push_back(new List(6));
    allLists.push_back(d2);
    allLists.push_back(d6);
    printf("p1 %d\n", sum);
    sort(BE(allLists), ListLess);
    size_t prod = 1;
    for (size_t i = 0; i < ~allLists; ++i) {
        if (allLists[i] == d2 || allLists[i] == d6) {
            prod *= (i + 1);
        }
    }
    printf("p2 %zu\n", prod);
}

// low 19200
