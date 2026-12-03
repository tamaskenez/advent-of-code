#include "../common/util.h"

int main()
{
    const string_view repeating_pattern = "roygbv";
    const auto M = repeating_pattern.size();
    const auto program = ReadFileByLines(INPUT_DIR "/02.txt")[0];
    // const string program = "obbvb";
    size_t pos = 0;
    for (auto c : program) {
        const auto pos_M = pos % M;
        const auto f = repeating_pattern.find(c);
        assert(f != string_view::npos);
        if (f <= pos_M) {
            pos += f + M - pos_M;
        } else {
            pos += f - pos_M;
        }
    }
    println("{}", pos);

    std::unordered_map<char, int> rp;
    for (auto c : program) {
        rp[c]++;
    }
    pos = 0;
    while (!rp.empty()) {
        struct Best
        {
            char c;
            size_t new_pos;
        };
        optional<Best> best;
        const auto pos_M = pos % M;
        for (auto [c, count] : rp) {
            assert(count != 0);
            const auto f = repeating_pattern.find(c);
            assert(f != string_view::npos);
            size_t new_pos = pos;
            if (f <= pos_M) {
                new_pos += f + M - pos_M;
            } else {
                new_pos += f - pos_M;
            }
            if (!best || new_pos > best->new_pos) {
                best = Best{c, new_pos};
            }
        }
        assert(best);
        pos = best->new_pos;
        if (--rp[best->c] == 0) {
            rp.erase(best->c);
        }
    }
    println("{}", pos);
}
