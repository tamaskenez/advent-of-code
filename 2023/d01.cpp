#include "util.h"

vector<string> numbers = {"one", "two", "three", "four", "five", "six", "seven", "eight", "nine"};

void d1_1() {
    string line;
    ifstream file("1.txt");
    assert(file.good());
    int sum = 0;
    if (file.is_open()) {
        while (getline(file, line)) {
            char firstDigit = 0;
            char lastDigit = 0;
            for (size_t i = 0; i < ~line; ++i) {
                char c = line[i];
                if (isdigit(c)) {
                    if (firstDigit == 0) {
                        firstDigit = c;
                    }
                    lastDigit = c;
                }
            }
            auto together = string(1, firstDigit) + string(1, lastDigit);
            sum = sum + stoi(together);
        }
        file.close();
        cout << "sum: " << sum << "\n";
    }
}

void d1_2() {
    string line;
    ifstream file("input/1.txt");
    int sum = 0;
    if (file.is_open()) {
        while (getline(file, line)) {
            char firstDigit = 0;
            char lastDigit = 0;
            for (size_t i = 0; i < ~line; ++i) {
                char c = line[i];
                if (isdigit(c)) {
                    if (firstDigit == 0) {
                        firstDigit = c;
                    }
                    lastDigit = c;
                }
                for (size_t j = 0; j < ~numbers; ++j) {
                    auto& number = numbers[j];
                    if (line.substr(i).starts_with(number)) {
                        auto digit = char('0' + j + 1);
                        if (firstDigit == 0) {
                            firstDigit = digit;
                        }
                        lastDigit = digit;
                    }
                }
            }
            auto together = string(1, firstDigit) + string(1, lastDigit);
            sum = sum + stoi(together);
        }
        file.close();
        cout << "sum: " << sum << "\n";
    }
}

void d1() {
    d1_1();
    d1_2();
}
