#include "util.h"

void d2_2() {
    auto lines = ReadFileByLines("2.txt");
    int sum = 0;
    for (auto& l : lines) {
        assert(~l == 3);
        int they = l[0] - 'A';
        int us = 0;
        switch (l[2]) {
            case 'X':
                us = (they - 1 + 3) % 3;
                break;
            case 'Y':
                us = they;
                break;
            case 'Z':
                us = (they + 1) % 3;
                break;
            default:
                assert(false);
        }
        bool we_win = ((us - 1 + 3) % 3) == they;
        bool draw = us == they;
        int points = us + 1;
        if (draw) {
            points += 3;
        }
        if (we_win) {
            points += 6;
        }
        sum += points;
    }
    printf("p2: %d\n", sum);
}

void d2() {
    auto lines = ReadFileByLines("2.txt");
    int sum = 0;
    for (auto& l : lines) {
        assert(~l == 3);
        [[maybe_unused]] int they = l[0] - 'A';
        [[maybe_unused]] int us = l[2] - 'X';
        bool we_win = ((us - 1 + 3) % 3) == they;
        bool draw = us == they;
        int points = us + 1;
        if (draw) {
            points += 3;
        }
        if (we_win) {
            points += 6;
        }
        sum += points;
    }
    printf("%d\n", sum);
    d2_2();
}

// 6
// 9
