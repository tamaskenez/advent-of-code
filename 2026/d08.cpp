#include "../common/util.h"

/*
 [0]
 [1]
 [2]
 [3]
 [4]
 [5]
 [6]
 [7]
 [8]
 [2]
 [1]
 w length: l, l + 1, l + 1 + 2, l + 1 + 2 + 3, l + 1 + 2 + 3 + 4
 w length after step S: l + (S + 1) * S / 2
 w length before step S: l + ((S - 1) * S) / 2
 new items in step S: l + ((S - 1) * S) / 2 + 1, ... l + ((S - 1) * S) / 2 + S =l + (S + 1) * S / 2

chars in step S are coming from S <= pos <= S + S - 1
S <= i - 1 - pos0 <= S + S - 1
i = 1 -> S + S - 1
i = 2 -> S + S - 2

i-th char in step S is coming from pos = S + S - i

pos of first char of step S is l + ((S - 1) * S) / 2 + 1
pos = p belongs the step S where S is the greatest integer where l + ((S - 1) * S) / 2 + 1 <= p

first-pos-of-step-S = p = l + ((S - 1) * S) / 2 + 1

S * S - S - 2 * p + 2 + 2 * seed_length = 0

a = 1
b = -1
c = - 2 * p + 2 + 2 * seed_length

1/2 ± sqrt(1 + (8 * p - 8 - 8 * seed_length)) / 2



 i-th char in step S is coming from pos S

 step from pos: l + ((S - 1) * S) / 2 + 1 <= pos <= l + (S + 1) * S / 2

 l + ((S - 1) * S) / 2 + 1 <= pos_first <= l + (S + 1) * S / 2
 l + ((S - 1) * S) / 2 + 1 <= pos <= l + (S + 1) * S / 2

*/
void p1()
{
#if 0
    const string_view seed = "abcde";
    constexpr size_t start = 60;
    constexpr size_t length = 8;
#else
    const string_view seed = "spwrnjck";
    constexpr size_t start = 1680;
    constexpr size_t length = 16;
#endif
    auto w = string(seed);
    for (size_t S = 1;; ++S) {
        assert(w.size() >= S - 1 + S);
        for (size_t j = 0; j < S; ++j) {
            w += w[S - 1 + S - 1 - j];
        }
        assert(w.size() == seed.size() + (S + 1) * S / 2);
        if (w.size() >= start - 1 + length) {
            println("{}", w.substr(start - 1, length));
            break;
        }
    }
}

size_t pos_of_first_char_of_step(size_t S, size_t seed_length)
{
    return seed_length + ((S - 1) * S) / 2 + 1;
}

pair<size_t, size_t> step_and_i_of_pos(size_t pos, size_t seed_length)
{
    const auto q = 1 + (8 * pos - 8 - 8 * seed_length);
    double step_upper_bound = 0.5 + sqrt(double(q)) / 2;
    const auto step = size_t(step_upper_bound);
    const auto pofc_this = pos_of_first_char_of_step(step, seed_length);
    const auto pofc_next = pos_of_first_char_of_step(step + 1, seed_length);
    assert(pofc_this <= pos && pos < pofc_next);
    return pair(step, pos + 1 - pofc_this);
}

void p2()
{
#if 0
    const string_view seed = "abcde";
    constexpr size_t start = 60 + 100000000000000;
    constexpr size_t length = 8;
#else
    const string_view seed = "spwrnjck";
    constexpr size_t start = 1680 + 100000000000000;
    constexpr size_t length = 16;
#endif

    const auto seed_length = seed.size();
    std::string result;
    for (auto pos = start; pos < start + length; ++pos) {
        auto p = pos;
        for (;;) {
            auto [step_of_p, ith_of_p] = step_and_i_of_pos(p, seed_length);
            auto source_pos = 2 * step_of_p - ith_of_p;
            println("pos {} is coming from step {}, {}th char, sourced from pos {}", p, step_of_p,
                    ith_of_p, source_pos);
            if (source_pos <= seed_length) {
                char c = seed[source_pos - 1];
                println("That's '{}'", c);
                result += c;
                break;
            }
            p = source_pos;
        }
    }
    println("{}", result);
}

int main()
{
    p1();
    p2();
    return EXIT_SUCCESS;
}
