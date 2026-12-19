#include <numbers>

#include "../common/util.h"

void p1()
{
    const auto input = ReadFileByLines(INPUT_DIR "/11.txt");
    int64_t acc = 2026;
    for (auto l : input) {
        auto ws = Split(l, " ");
        bool minus;
        if (ws[3] == "+") {
            minus = false;
        } else {
            assert(ws[3] == "-");
            minus = true;
        }
        int64_t arg1, arg2;
        if (ws[2] == "acc") {
            arg1 = acc;
            arg2 = stoll(string(ws[4]));
        } else {
            assert(ws[4] == "acc");
            arg1 = stoll(string(ws[2]));
            arg2 = acc;
        }
        bool cond = true;
        if (ws.size() >= 6) {
            assert(ws[5] == "if");
            assert(ws[6] == "acc");
            auto cx = stoll(string(ws[8]));
            if (ws[7] == "<") {
                cond = acc < cx;
            } else {
                assert(ws[7] == ">");
                cond = acc > cx;
            }
        }
        if (cond) {
            acc = minus ? arg1 - arg2 : arg1 + arg2;
        }
    }
    println("acc = {}", acc);
}

struct IV
{
    int64_t b = 0, e = 0;

    IV() = default;
    explicit IV(int64_t a) : b(a), e(a + 1) {}
    IV(int64_t a0, int64_t a1) : b(a0), e(a1) { assert(b < e); }

    auto operator<=>(const IV& rhs) const = default;

    bool empty() const
    {
        assert(b <= e);
        return b == e;
    }
    bool full() const { return b == INT64_MIN && e == INT64_MAX; }
    bool contains(int64_t x) const { return b <= x && x < e; }
    bool contains(IV x) const
    {
        if (empty()) {
            return false;
        }
        if (x.empty()) {
            return true;
        }
        if (e <= x.b || x.e <= b) {
            return false;
        }
        return true;
    }
    uint64_t cardinality() const
    {
        assert(INT64_MIN < b);
        assert(e < INT64_MAX);
        return e - b;
    }
};

IV operator+(const IV& x, int64_t y)
{
    assert(y != INT64_MIN && y != INT64_MAX);
    if (x.empty()) {
        return {};
    }
    assert(x.b < INT64_MAX);
    assert(INT64_MIN < x.e);
    return IV{x.b == INT64_MIN ? x.b : x.b + y, x.e == INT64_MAX ? x.e : x.e + y};
}

IV operator-(const IV& x, int64_t y)
{
    assert(y != INT64_MIN && y != INT64_MAX);
    if (x.empty()) {
        return {};
    }
    assert(x.b < INT64_MAX);
    assert(INT64_MIN < x.e);
    return IV{x.b == INT64_MIN ? x.b : x.b - y, x.e == INT64_MAX ? x.e : x.e - y};
}

//  [b e) =  [3 6) = 3, 4, 5
// -[b e) = -[3 6) = -3, -4, -5 = [-e+1, -b+1) = [-5 -2)

IV operator-(int64_t x, const IV& y)
{
    assert(x != INT64_MIN && x != INT64_MAX);
    if (y.empty()) {
        return {};
    }
    assert(y.b < INT64_MAX);
    assert(INT64_MIN < y.e);
    return IV{y.e == INT64_MAX ? INT64_MIN : x - y.e + 1,
              y.b == INT64_MIN ? INT64_MAX : x - y.b + 1};
}

IV operator+(int64_t x, const IV& y)
{
    assert(x != INT64_MIN && x != INT64_MAX);
    if (y.empty()) {
        return {};
    }
    assert(y.b < INT64_MAX);
    assert(INT64_MIN < y.e);
    return IV{y.b == INT64_MIN ? INT64_MIN : x + y.b, y.e == INT64_MAX ? INT64_MAX : x + y.e};
}

vector<IV> compact(vector<IV> ivs)
{
    ra::sort(ivs);
    vector<IV> result;
    result.reserve(ivs.size());
    for (auto& pa : ivs) {
        if (result.empty()) {
            result.push_back(pa);
        } else {
            if (result.back().e < pa.b) {
                result.push_back(pa);
            } else {
                result.back().e = std::max(result.back().e, pa.e);
            }
        }
    }
    return result;
}

IV intersection(IV x, IV y)
{
    if (x.empty() || y.empty()) {
        return {};
    }
    if (x.full()) {
        return y;
    }
    if (y.full()) {
        return x;
    }
    if (y.b < x.b) {
        swap(x, y);
    }
    if (x.e <= y.b) {
        return {};
    }
    return IV{y.b, std::min(x.e, y.e)};
}

bool contains(const vector<IV>& is, int64_t x)
{
    for (auto& i : is) {
        if (i.contains(x)) {
            return true;
        }
    }
    return false;
}

void p2()
{
    auto input = ReadFileByLines(INPUT_DIR "/11.txt");
    ra::reverse(input.begin(), input.end());
    vector<IV> accs = {IV{2026, 2027}};
    for (auto l : input) {
        auto ws = Split(l, " ");
        bool minus;
        if (ws[3] == "+") {
            minus = false;
        } else {
            assert(ws[3] == "-");
            minus = true;
        }
        function<IV(IV)> acc_to_prev_fn;
        function<IV(IV)> prev_to_acc_fn;
        if (ws[2] == "acc") {
            const auto arg2 = stoll(string(ws[4]));
            // acc = prev_acc +- arg
            // prev_acc = acc -+ arg
            acc_to_prev_fn = [minus, arg2](IV a) { return minus ? a + arg2 : a - arg2; };
            prev_to_acc_fn = [minus, arg2](IV p) { return minus ? p - arg2 : p + arg2; };
        } else {
            assert(ws[4] == "acc");
            const auto arg1 = stoll(string(ws[2]));
            // acc = arg ± prev_acc
            // ± prev_acc = acc - arg
            acc_to_prev_fn = [minus, arg1](IV a) { return minus ? arg1 - a : a - arg1; };
            prev_to_acc_fn = [minus, arg1](IV p) { return minus ? arg1 - p : arg1 + p; };
        }
        {
            for (auto& a : accs) {
                assert(!a.empty());
                assert(a == prev_to_acc_fn(acc_to_prev_fn(a)));
            }
        }
        struct CondResult
        {
            IV holds;
            IV doesnt_hold;
        };
        function<CondResult(IV)> cond_fn;
        IV iv_satisfying, iv_not_satisfying;
        if (ws.size() >= 6) {
            assert(ws[5] == "if");
            assert(ws[6] == "acc");
            auto cx = stoll(string(ws[8]));
            if (ws[7] == "<") {
                // cond = acc < cx;
                iv_satisfying = IV{INT64_MIN, cx};
                iv_not_satisfying = IV{cx, INT64_MAX};
                cond_fn = [cx](IV a) {
                    assert(a.b < a.e);
                    // Condition: a < cx
                    if (a.e <= cx) {
                        // Entire interval is less than cx.
                        return CondResult{a, {}};
                    } else if (cx <= a.b) {
                        // Entire interval is greater or equal to cx.
                        return CondResult{IV{}, a};
                    }
                    return CondResult{IV{a.b, cx}, IV{cx, a.e}};
                };
            } else {
                assert(ws[7] == ">");
                // cond = acc > cx;
                iv_satisfying = IV{cx + 1, INT64_MAX};
                iv_not_satisfying = IV{INT64_MIN, cx + 1};
                cond_fn = [cx](IV a) {
                    assert(a.b < a.e);
                    // Condition: cx < a
                    if (cx < a.b) {
                        // Entire interval is greater than cx
                        return CondResult{a, {}};
                    } else if (a.e - 1 <= cx) {
                        // Entire interval is less or equal to cx
                        return CondResult{IV{}, a};
                    }
                    return CondResult{IV{cx + 1, a.e}, IV{a.b, cx + 1}};
                };
            }
        }
        // acc = f(prev_acc) if cond(prev_acc, cx)
        // 1. Cond held
        //     prev_acc = f-1(acc)
        //     assert(cond)
        // 2. cond didn't hold
        //     prev_acc = acc;
        //     assert(!cond(acc, cx));
        if (cond_fn) {
            vector<IV> prev_accs;
            prev_accs.reserve(accs.size());
            for (auto& acc : accs) {
                vector<IV> prev_accs_obtained;
                // 1.
                {
                    const auto prev_acc = acc_to_prev_fn(acc);
                    auto cr = cond_fn(prev_acc);
                    if (!cr.holds.empty()) {
                        prev_accs.push_back(cr.holds);
                        prev_accs_obtained.push_back(cr.holds);
                    }
                }
                // 2.
                {
                    auto cr = cond_fn(acc);
                    if (!cr.doesnt_hold.empty()) {
                        prev_accs.push_back(cr.doesnt_hold);
                        prev_accs_obtained.push_back(cr.doesnt_hold);
                    }
                }
                prev_accs_obtained = compact(prev_accs_obtained);
                vector<int64_t> numbers;
                auto add_to_numbers = [&](const IV& iv) {
                    if (iv.b != INT64_MIN) {
                        numbers.push_back(iv.b - 1);
                        numbers.push_back(iv.b);
                    }
                    if (iv.e != INT64_MAX) {
                        numbers.push_back(iv.e - 1);
                        numbers.push_back(iv.e);
                    }
                };
                add_to_numbers(iv_satisfying);
                add_to_numbers(iv_not_satisfying);
                for (auto& a : prev_accs_obtained) {
                    add_to_numbers(a);
                }
                ra::sort(numbers);
                numbers.erase(unique(BE(numbers)), numbers.end());
                for (auto n : numbers) {
                    bool obtained = contains(prev_accs_obtained, n);
                    bool satisfying = iv_satisfying.contains(n);
                    bool not_satisfying = iv_not_satisfying.contains(n);
                    assert(satisfying != not_satisfying);
                    if (obtained) {
                        // acc must contain the result.
                        if (satisfying) {
                            const auto m = prev_to_acc_fn(IV(n));
                            assert(acc.contains(m));
                        } else {
                            const auto m = IV(n);
                            assert(acc.contains(m));
                        }
                    } else {
                        // acc must not contain the result.
                        if (satisfying) {
                            const auto m = prev_to_acc_fn(IV(n));
                            assert(!acc.contains(m));
                        } else {
                            const auto m = IV(n);
                            assert(!acc.contains(m));
                        }
                    }
                }
            }
            accs = compact(MOVE(prev_accs));
        } else {
            for (auto& acc : accs) {
                acc = acc_to_prev_fn(acc);
            }
        }
    }
    size_t cardinality = 0;
    for (auto& iv : accs) {
        cardinality += iv.cardinality();
    }
    println("{} = {:x}", cardinality, cardinality);
}

int main()
{
    p1();
    p2();
    return EXIT_SUCCESS;
}