#include "util.h"

#include <fstream>
#include <string_view>

vector<string> ReadFileByLines(string_view fn) {
    ifstream file((string(fn)));
    assert(file.good());
    vector<string> vs;
    string line;
    while (getline(file, line)) {
        vs.push_back(std::string(Trim(line)));
    }
    while (!vs.empty() && vs.back().empty()) {
        vs.pop_back();
    }
    return vs;
}

vector<string> ReadFileByLinesNoTrim(string_view fn) {
    ifstream file((string(fn)));
    assert(file.good());
    vector<string> vs;
    string line;
    while (getline(file, line)) {
        vs.push_back(std::string(line));
    }
    while (!vs.empty() && vs.back().empty()) {
        vs.pop_back();
    }
    return vs;
}

vector<string_view> Split(string_view x, string_view chars) {
    return SplitIf(x, [chars](char c) -> bool {
        return chars.find(c) != string_view::npos;
    });
}

// Special Split, with chars = all but digits
vector<string_view> GetDigitGroups(string_view x) {
    return SplitIf(x, [](char c) -> bool {
        return !isdigit(c);
    });
}

int FindReadInt(string_view x) {
    auto dg = GetDigitGroups(x);
    assert(~dg == 1);
    int64_t i64;
    MYU auto fcr = from_chars(dg[0].begin(), dg[0].end(), i64);
    assert(fcr.ec == errc());
    return must_int_cast<int>(i64);
}

int64_t FindReadInt64(string_view x) {
    auto dg = GetDigitGroups(x);
    assert(~dg == 1);
    return must_from_chars<int64_t>(dg[0]);
}

string_view Trim(string_view x) {
    while (!x.empty() && isspace(x.back())) {
        x.remove_suffix(1);
    }
    while (!x.empty() && isspace(x.front())) {
        x.remove_prefix(1);
    }
    return x;
}

bool any_of(span<const bool> xs) {
    return ranges::any_of(xs, [](bool b) {
        return b;
    });
}

vector<int> StringsToInts(const vector<string_view>& dg) {
    vector<int> v;
    for (auto x : dg) {
        v.push_back(must_from_chars<int>(x));
    }
    return v;
}

vector<int64_t> StringsToInt64s(const vector<string_view>& dg) {
    vector<int64_t> v;
    for (auto x : dg) {
        v.push_back(must_from_chars<int64_t>(x));
    }
    return v;
}

string Join(span<string_view> svs, string_view x) {
    string r;
    bool first = true;
    for (auto sv : svs) {
        if (!first) {
            r += x;
        } else {
            first = false;
        }
        r += sv;
    }
    return r;
}

string Join(span<string> svs, string_view x) {
    string r;
    bool first = true;
    for (auto sv : svs) {
        if (!first) {
            r += x;
        } else {
            first = false;
        }
        r += sv;
    }
    return r;
}

AI2 RotateCCWAroundCenter(AI2 p, int S) {
    return AI2{S - 1 - p[1], p[0]};
}

AI2 RotateCWAroundCenter(AI2 p, int S) {
    return AI2{p[1], S - 1 - p[0]};
}

vector<string> RotateCCWAroundCenter(vector<string> m) {
    const auto R = ~m;
    MYU const auto C = ~m;
    assert(R == C);
    vector<string> n(R, string(R, ' '));
    for (int r = 0; r < int(R); ++r) {
        for (int c = 0; c < int(R); ++c) {
            auto u = RotateCCWAroundCenter(AI2{r, c}, int(R));
            n[u[0]][u[1]] = m[r][c];
        }
    }
    return m;
}

vector<string> RotateCWAroundCenter(vector<string> m) {
    const auto R = ~m;
    MYU const auto C = ~m;
    assert(R == C);
    vector<string> n(R, string(R, ' '));
    for (int r = 0; r < int(R); ++r) {
        for (int c = 0; c < int(R); ++c) {
            auto u = RotateCWAroundCenter(AI2{r, c}, int(R));
            n[u[0]][u[1]] = m[r][c];
        }
    }
    return m;
}
