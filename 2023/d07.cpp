#include "util.h"

enum class Type {
    // strong -> weak
    _5ok,
    _4ok,
    fh,
    _3ok,
    _2p,
    _1p,
    hc
};
struct Hand {
    string h;
    Type type;
    int bid;
};

Type GetType(string_view h) {
    unordered_map<char, int> s;
    for (auto c : h) {
        s[c]++;
    }
    vector<int> cs;
    for (auto [k, v] : s) {
        cs.push_back(v);
    }
    std::sort(cs.rbegin(), cs.rend());
    if (~cs == 1) {
        return Type::_5ok;
    }
    if (cs == vector<int>({4, 1})) {
        return Type::_4ok;
    }
    if (cs == vector<int>({3, 2})) {
        return Type::fh;
    }
    if (cs == vector<int>({3, 1, 1})) {
        return Type::_3ok;
    }
    if (cs == vector<int>({2, 2, 1})) {
        return Type::_2p;
    }
    if (cs == vector<int>({2, 1, 1, 1})) {
        return Type::_1p;
    }
    return Type::hc;
}

Type GetType2(string_view h) {
    int jc = int(count(BE(h), 'J'));
    switch (jc) {
        case 0:
        case 5:
            return GetType(h);
            break;
        case 1:
            switch (GetType(h)) {
                case Type::_4ok:
                    return Type::_5ok;
                case Type::_3ok:
                    return Type::_4ok;
                case Type::_2p:
                    return Type::fh;
                case Type::_1p:
                    return Type::_3ok;
                case Type::hc:
                    return Type::_1p;
                case Type::_5ok:
                case Type::fh:
                    assert(false);
            }
            break;
        case 2:
            switch (GetType(h)) {
                case Type::fh:
                    return Type::_5ok;
                case Type::_2p:
                    return Type::_4ok;
                case Type::_1p:
                    return Type::_3ok;
                case Type::_5ok:
                case Type::_4ok:
                case Type::_3ok:
                case Type::hc:
                    assert(false);
            }
            break;
        case 3: {
            switch (GetType(h)) {
                case Type::_3ok:
                    return Type::_4ok;
                case Type::fh:
                    return Type::_5ok;
                case Type::_5ok:
                case Type::_4ok:
                case Type::_2p:
                case Type::_1p:
                case Type::hc:
                    assert(false);
            }
        }

        break;
        case 4:
            return Type::_5ok;
            break;
        default:
            assert(false);
    }
    return Type::hc;
}

int cardstrength(char c) {
    constexpr string_view cards = "AKQJT98765432";
    auto i = cards.find(c);
    assert(i != string_view::npos);
    return int(~cards - i);
}
int cardstrength2(char c) {
    constexpr string_view cards2 = "AKQT98765432J";
    auto i = cards2.find(c);
    assert(i != string_view::npos);
    return int(~cards2 - i);
}
void d7() {
    auto lines = ReadFileByLines("07.txt");
    vector<Hand> hands;
    for (auto& l : lines) {
        auto ll = Split(l, " ");
        auto h = ll[0];
        assert(~h == 5);
        MYU auto bid = must_from_chars<int>(ll[1]);
        hands.push_back(Hand{.h = string(h), .type = GetType(h), .bid = bid});
    }
    sort(BE(hands), [](auto& x, auto& y) {
        if (x.type != y.type) {
            return x.type > y.type;
        }
        return lexicographical_compare(BE(x.h), BE(y.h), [](auto a, auto b) {
            return cardstrength(a) < cardstrength(b);
        });
    });
    int sum = 0;
    for (int i = 0; i < int(~hands); ++i) {
        int rank = i + 1;
        sum += rank * hands[i].bid;
    }
    printf("p1 %d\n", sum);

    hands.clear();
    for (auto& l : lines) {
        auto ll = Split(l, " ");
        auto h = ll[0];
        assert(~h == 5);
        auto bid = must_from_chars<int>(ll[1]);
        hands.push_back(Hand{.h = string(h), .type = GetType2(h), .bid = bid});
    }
    sort(BE(hands), [](auto& x, auto& y) {
        if (x.type != y.type) {
            return x.type > y.type;
        }
        return lexicographical_compare(BE(x.h), BE(y.h), [](auto a, auto b) {
            return cardstrength2(a) < cardstrength2(b);
        });
    });
    sum = 0;
    for (int i = 0; i < int(~hands); ++i) {
        int rank = i + 1;
        sum += rank * hands[i].bid;
    }
    printf("p2 %d\n", sum);
}
// 22
// 47
