#include "util.h"

namespace {
string_view filename = "15.txt";

int hashalg(string_view w) {
    int cw = 0;
    for (auto c : w) {
        cw += c;
        cw *= 17;
        cw = cw & 255;
    }
    return cw;
}

struct Lens {
    string_view label;
    int fl;
};

struct Box {
    vector<Lens> lenses;
};
}  // namespace
void d15() {
    auto lines = ReadFileByLines(filename);
    auto ws = Split(lines[0], ",");
    int sum = 0;
    for (auto& w : ws) {
        sum += hashalg(w);
    }
    printf("p1 %d\n", sum);

    array<Box, 256> boxes;
    for (auto& w : ws) {
        assert(!w.empty());
        string_view label;
        optional<int> fl;
        if (w.back() == '-') {
            label = w.substr(0, ~w - 1);
        } else {
            auto ab = Split(w, "=-");
            assert(~ab == 2);
            label = ab[0];
            fl = must_from_chars<int>(ab[1]);
        }
        int boxidx = hashalg(label);
        assert(is_between_co(boxidx, 0, int(~boxes)));
        auto& b = boxes[boxidx];
        auto it = find_if(BE(b.lenses), [&label](const Lens& l) {
            return l.label == label;
        });

        if (!fl) {
            if (it != b.lenses.end()) {
                b.lenses.erase(it);
            }
        } else {
            assert(w.find('=') != string_view::npos);
            auto lens = Lens{.label = label, .fl = *fl};
            if (it == b.lenses.end()) {
                b.lenses.push_back(lens);
            } else {
                *it = lens;
            }
        }
    }
    int64_t summ = 0;
    for (int i = 0; i < int(~boxes); ++i) {
        auto& b = boxes[i];
        for (int j = 0; j < int(~b.lenses); ++j) {
            summ += (i + 1) * (j + 1) * b.lenses[j].fl;
        }
    }
    printf("p2 %lld\n", summ);
}

// 7
// 30
