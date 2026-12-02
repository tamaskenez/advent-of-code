#include "util.h"

struct Card {
    int wns = 0;
    int instance = 0;
};

void d4() {
    auto lines = ReadFileByLines("4.txt");
    int sum = 0;
    map<int, Card> cards;
    int64_t total_cards = 0;
    for (auto& l : lines) {
        auto sp = Split(l, ":|");
        assert(~sp == 3);
        auto id = FindReadInt(sp[0]);
        (void)id;
        auto winningNumbers = StringsToInts(GetDigitGroups(sp[1]));
        auto numbers = StringsToInts(GetDigitGroups(sp[2]));
        unordered_set<int> wn(winningNumbers.begin(), winningNumbers.end());
        int count = 0;
        for (auto n : numbers) {
            if (wn.contains(n)) {
                ++count;
            }
        }
        int points = count == 0 ? 0 : 1 << (count - 1);
        sum += points;
        cards[id].wns = count;
        auto thisInstance = ++cards[id].instance;
        for (int i = id + 1; i <= id + count; ++i) {
            cards[i].instance += thisInstance;
        }
        total_cards += cards[id].instance;
    }
    printf("part1: %d\n", sum);
    printf("part2: %lld\n", total_cards);
}

// 11
// 23:41
