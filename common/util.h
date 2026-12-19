#pragma once

#include "pch.h"

#define BE(X)  begin(X), end(X)
#define MYU    [[maybe_unused]]
#define UNUSED [[maybe_unused]]
inline void __inline_void_function_with_empty_body__() {}
#define NOP  __inline_void_function_with_empty_body__()
#define MOVE std::move
using namespace std;
namespace ra = std::ranges;

using AI2 = array<int, 2>;
using AS2 = array<string, 2>;
using AI3 = array<int, 3>;
using AB3 = array<bool, 3>;
using AJ2 = array<int64_t, 2>;

vector<string> ReadFileByLines(string_view fn);
vector<string> ReadFileByLinesNoTrim(string_view fn);

template<class T>
size_t operator~(const T& x) {
    return x.size();
}

// Split at chars from `chars`, no empty results
vector<string_view> Split(string_view x, string_view chars);

// Look at only the digits in x, find an integer number.
int FindReadInt(string_view x);
int64_t FindReadInt64(string_view x);

template<class Predicate>
vector<string_view> SplitIf(string_view x, Predicate IsSeparatorFunc) {
    vector<string_view> r;
    optional<string_view::const_iterator> lastBegin;
    for (auto it = x.begin(); it != x.end(); ++it) {
        if (IsSeparatorFunc(*it)) {
            if (lastBegin) {
                r.push_back(string_view(*lastBegin, it));
                lastBegin.reset();
            }
        } else {
            if (!lastBegin) {
                lastBegin = it;
            }
        }
    }
    if (lastBegin) {
        r.push_back(string_view(*lastBegin, x.end()));
        lastBegin.reset();
    }
    return r;
}

template<class Integer>
requires std::integral<Integer>
bool IsEven(Integer i) {
    return !(i & 1);
}

string_view Trim(string_view x);

template<class R, class T>
R must_int_cast(T t) {
    assert(std::in_range<R>(t));
    return R(t);
}

template<class R, class X>
size_t must_find_idx(R&& r, const X& x) {
    auto it = ranges::find(r, x);
    assert(it != ranges::end(r));
    return must_int_cast<size_t>(it - ranges::begin(r));
}

template<class X, class Y, size_t N>
array<bool, N> operator<(const array<X, N>& x, const array<Y, N>& y) {
    array<bool, N> r;
    for (size_t i = 0; i < N; ++i) {
        r[i] = x[i] < y[i];
    }
    return r;
}

bool any_of(span<const bool> xs);

template<class T>
void as_span();

template<class T, size_t N>
span<const T, N> as_span(const array<T, N>& x) {
    return span<const T, N>(x);
}

template<class T, size_t N>
span<T, N> as_span(const span<T, N> x) {
    return x;
}

template<class X, class Y, size_t N, class Op>
requires(N != dynamic_extent)
auto elementwise_span(span<X, N> x, span<Y, N> y, Op op) -> array<invoke_result_t<Op, X, Y>, N> {
    array<invoke_result_t<Op, X, Y>, N> r;
    for (size_t i = 0; i < N; ++i) {
        r[i] = op(x[i], y[i]);
    }
    return r;
}

template<class X, class Y, class Op>
auto elementwise(X&& x, Y&& y, Op&& op) {
    return elementwise_span(as_span(x), as_span(y), std::forward<Op>(op));
}

#define AS_BINARY_LAMBDA(F) \
    [](auto x, auto y) {    \
        return F(x, y);     \
    }

#define ELEMENTWISE(X, Y, OP)                                                      \
    elementwise((X),                                                               \
                (Y),                                                               \
                [](const ranges::range_value_t<decltype(X)>& _ELEMENTWISE_ARG_X,   \
                   const ranges::range_value_t<decltype(Y)>& _ELEMENTWISE_ARG_Y) { \
                    return _ELEMENTWISE_ARG_X OP _ELEMENTWISE_ARG_Y;               \
                })

template<class T, size_t N>
array<T, N> operator+(const array<T, N>& x, const array<T, N>& y) {
    return elementwise(x, y, std::plus<T>());
}

template<class T, size_t N>
array<T, N> operator/(const array<T, N>& x, T y) {
    array<T, N> z;
    for (size_t i = 0; i < N; ++i) {
        z[i] = x[i] / y;
    }
    return z;
}

template<class T, size_t N>
array<T, N> operator*(T x, const array<T, N>& y) {
    array<T, N> z;
    for (size_t i = 0; i < N; ++i) {
        z[i] = x * y[i];
    }
    return z;
}

template<class T, size_t N>
array<T, N> operator*(const array<T, N>& x, T y) {
    array<T, N> r;
    for (size_t i = 0; i < N; ++i) {
        r[i] = x[i] * y;
    }
    return r;
}

template<class T, size_t N>
array<T, N> operator-(const array<T, N>& x, const array<T, N>& y) {
    return elementwise(x, y, std::minus<T>());
}

template<class T, size_t N>
void operator+=(array<T, N>& x, const array<T, N>& y) {
    for (size_t i = 0; i < N; ++i) {
        x[i] += y[i];
    }
}

template<class R>
auto prod(R&& r) {
    using T = ranges::range_value_t<R>;
    return accumulate(ranges::begin(r), ranges::end(r), T(1), std::multiplies<T>());
}

template<class R>
auto sum(R&& r) {
    using T = ranges::range_value_t<R>;
    return accumulate(ranges::begin(r), ranges::end(r), T(0), std::plus<T>());
}

template<class R>
R must_from_chars(string_view x) {
    R result;
    MYU auto e = from_chars(x.begin(), x.end(), result);
    assert(e.ec == errc());
    return result;
}

template<class T, size_t N>
bool IsWithinCC(const array<T, N>& x, const array<T, N>& lo, const array<T, N>& hi) {
    for (size_t i = 0; i < N; ++i) {
        assert(lo[i] <= hi[i]);
        if (x[i] < lo[i] || hi[i] < x[i]) {
            return false;
        }
    }
    return true;
}

template<class T, size_t N>
bool IsWithinCO(const array<T, N>& x, const array<T, N>& lo, const array<T, N>& hi) {
    for (size_t i = 0; i < N; ++i) {
        assert(lo[i] <= hi[i]);
        if (x[i] < lo[i] || hi[i] <= x[i]) {
            return false;
        }
    }
    return true;
}

constexpr array<AI2, 9> k_ai2_8_neighbors = {AI2{-1, -1},
                                             AI2{-1, 0},
                                             AI2{-1, 1},
                                             AI2{0, -1},
                                             AI2{0, 0},
                                             AI2{0, 1},
                                             AI2{1, -1},
                                             AI2{1, 0},
                                             AI2{1, 1}};

// Special Split, with chars = all but digits
vector<string_view> GetDigitGroups(string_view x);

vector<int> StringsToInts(const vector<string_view>& dg);
vector<int64_t> StringsToInt64s(const vector<string_view>& dg);

inline vector<int> StringToInts(string_view dg) {
    return StringsToInts(GetDigitGroups(dg));
}
inline vector<int64_t> StringToInt64s(string_view dg) {
    return StringsToInt64s(GetDigitGroups(dg));
}

template<class T, class R>
void append_range(std::vector<T>& v, R&& rg) {
    v.insert(v.end(),
             std::make_move_iterator(std::move(rg).begin()),
             std::make_move_iterator(std::move(rg).end()));
}

template<class S, class Pred>
requires(std::is_same_v<remove_const_t<S>, string> || is_same_v<remove_const<S>, string_view>)
vector<vector<string_view>> SplitIf(span<S> vs, Pred predOnLine) {
    optional<vector<string_view>> current;
    vector<vector<string_view>> result;
    for (auto& s : vs) {
        if (predOnLine(s)) {
            if (current) {
                result.push_back(std::move(*current));
                current.reset();
            }
            continue;
        }
        if (!current) {
            current.emplace();
        }
        current->push_back(s);
    }
    if (current) {
        result.push_back(std::move(*current));
    }
    return result;
}

string Join(span<string_view> svs, string_view x = {});
string Join(span<string> svs, string_view x = {});

template<class T, size_t N>
T manhattan(const array<T, N>& x, const array<T, N>& y) {
    T sum = 0;
    for (size_t i = 0; i < N; ++i) {
        sum += abs(x[i] - y[i]);
    }
    return sum;
}

template<class T>
bool is_between_cc(const T& v, const T& lo, const T& hi) {
    return lo <= v && v <= hi;
}

template<class T>
bool is_between_co(const T& v, const T& lo, const T& hi) {
    return lo <= v && v < hi;
}

template<class T, size_t N>
bool is_between_cc(const array<T, N>& v, const array<T, N>& lo, const array<T, N>& hi) {
    for (size_t i = 0; i < N; ++i) {
        if (!is_between_cc(v[i], lo[i], hi[i])) {
            return false;
        }
    }
    return true;
}

template<class T, size_t N>
bool is_between_co(const array<T, N>& v, const array<T, N>& lo, const array<T, N>& hi) {
    for (size_t i = 0; i < N; ++i) {
        if (!is_between_co(v[i], lo[i], hi[i])) {
            return false;
        }
    }
    return true;
}

// Imagine characters in an SxS grid square, indexed either as a matrix (r->down,c->right) or
// normal 2D math orientation (x->right, y->up) with integer coordinates [0..S-1]
AI2 RotateCCWAroundCenter(AI2 p, int S);
AI2 RotateCWAroundCenter(AI2 p, int S);

vector<string> RotateCCWAroundCenter(vector<string> m);
vector<string> RotateCWAroundCenter(vector<string> m);

inline void CHECK(bool b) {
    if (!b) {
        std::terminate();
    }
}

template<class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};
template<class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

template<class T>
std::size_t hash_value(const T& v) {
    return std::hash<std::decay_t<T>>{}(v);
}

template<class T>
void hash_combine(std::size_t& seed, const T& v) {
    seed ^= hash_value(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
}

template<class It>
std::size_t hash_range(It first, It last) {
    std::size_t seed = 0;
    for (; first != last; ++first) {
        hash_combine(seed, *first);
    }
    return seed;
}

template<class It>
void hash_range(std::size_t& seed, It first, It last) {
    for (; first != last; ++first) {
        hash_combine(seed, *first);
    }
}
