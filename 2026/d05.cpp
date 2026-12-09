#include "../common/util.h"

struct Display
{
    string cs = "0";
};

string apply_button(string display, string_view button)
{
    assert(!display.empty());
    auto n = FindReadInt64(display);
    if (button == "oct") {
        string r;
        do {
            const auto digit = n % 8;
            r += to_string(digit);
            n /= 8;
        } while (n != 0);
        reverse(r.begin(), r.end());
        return r;
    }
    if (button.size() == 1 && isdigit(button[0])) {
        if (n == 0) {
            return string(button);
        } else {
            return display + string(button);
        }
    }
    if (button.size() == 4 && button[1] == '-' && button[2] == '>') {
        for (auto& c : display) {
            if (c == button[0]) {
                c = button[3];
            }
        }
        return display;
    }
    if (button[0] == '*') {
        return to_string(n * FindReadInt64(button.substr(1)));
    }
    if (button[0] == '/') {
        return to_string(n / FindReadInt64(button.substr(1)));
    }
    if (button == "bksp") {
        display.pop_back();
        if (display.empty()) {
            display = "0";
        }
        return display;
    }
    assert(false);
    return "";
}

void p1()
{
    const auto input = ReadFileByLines(INPUT_DIR "/05.txt");
    const auto input0 = input[0];
    // const auto input0 = "[9] [*9] [/2] [1->9] [oct] [bksp]";
    //  Split at chars from `chars`, no empty results
    auto buttons = Split(input0, " []");

    std::set<int64_t> nums;
    const string display0 = "0";
    nums.insert(FindReadInt64(display0));
    for (auto b1 : buttons) {
        const auto display1 = apply_button(display0, b1);
        nums.insert(FindReadInt64(display1));
        for (auto b2 : buttons) {
            const auto display2 = apply_button(display1, b2);
            nums.insert(FindReadInt64(display2));
            for (auto b3 : buttons) {
                const auto display3 = apply_button(display2, b3);
                nums.insert(FindReadInt64(display3));
            }
        }
    }
    int64_t sum = 0;
    for (auto k : nums) {
        sum += k;
    }
    println("{}", sum);
}

void try_one_more(const vector<string_view>& buttons,
                  std::unordered_set<int64_t>& nums,
                  const string& display)
{
    for (auto button : buttons) {
        const auto new_display = apply_button(display, button);
        if (new_display.size() <= 4) {
            auto itb = nums.insert(FindReadInt64(new_display));
            if (itb.second) {
                try_one_more(buttons, nums, new_display);
            }
        }
    }
}

void p2()
{
    const auto input = ReadFileByLines(INPUT_DIR "/05.txt");
    const auto input0 = input[0];
    // const auto input0 = "[9] [*9] [/2] [1->9] [oct] [bksp]";
    //  Split at chars from `chars`, no empty results
    auto buttons = Split(input0, " []");

    std::unordered_set<int64_t> nums;
    const string display0 = "0";
    nums.insert(FindReadInt64(display0));
    try_one_more(buttons, nums, display0);
    int64_t sum = 0;
    for (auto k : nums) {
        sum += k;
    }
    println("{}", sum);
}

int main()
{
    p1();
    p2();
}
