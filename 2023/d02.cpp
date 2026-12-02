#include "util.h"

struct Game {
    int id;
    vector<AI3> v;
};

void d2() {
    array<string_view, 3> redgreenblue = {"red", "green", "blue"};
    auto lines = ReadFileByLines("2.txt");
    vector<Game> games;
    for (auto& l : lines) {
        auto befAftColon = Split(l, ":");
        assert(~befAftColon == 2);
        auto id = FindReadInt(befAftColon[0]);
        vector<AI3> v;
        for (auto sc : Split(befAftColon[1], ";")) {
            // sc is [x red][y green][z blue]
            auto parts = Split(sc, ", ");
            assert(IsEven(~parts));
            AI3 rgb = {0, 0, 0};
            for (size_t i = 0; i < ~parts; i += 2) {
                auto q = FindReadInt(parts[i]);
                auto w = Trim(parts[i + 1]);
                auto idx = must_find_idx(redgreenblue, w);
                rgb[idx] = q;
            }
            v.push_back(rgb);
        }
        games.push_back(Game{.id = id, .v = v});
    }

    // only 12 red cubes, 13 green cubes, and 14 blue cubes
    AI3 actualBag = {12, 13, 14};
    int sum = 0;
    int power_sum = 0;
    for (auto& g : games) {
        bool impossible = false;
        AI3 fewest = {0, 0, 0};
        for (auto& x : g.v) {
            if (any_of(ELEMENTWISE(actualBag, x, <))) {
                impossible = true;
            }

            fewest = elementwise(x, fewest, AS_BINARY_LAMBDA(max));
        }
        if (!impossible) {
            sum += g.id;
        }
        [[maybe_unused]] auto a = prod(fewest);
        power_sum += prod(fewest);
    }
    printf("part1: %d\n", sum);
    printf("part2: %d\n", power_sum);
}
