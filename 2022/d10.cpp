#include "util.h"

static vector<int> ts = {20, 60, 100, 140, 180, 220};

struct Cpu {
    int64_t x = 1;
    int t = 0;
    void noop() {
        ++t;
    }
    void addx(int64_t a) {
        x += a;
        t += 2;
    }
};
constexpr int W = 40, H = 6;
struct CRT {
    array<string, H> mx;
    CRT() {
        mx.fill(string(W, '.'));
    }
    void plot(int ii) {
        auto i = ii - 1;
        mx[i / W][i % W] = '#';
    }
    void print() {
        for (int r = 0; r < H; ++r) {
            printf("%s\n", mx[r].c_str());
        }
    }
};

void d10() {
    auto lines = ReadFileByLines("10.txt");
    Cpu cpu;
    auto it = ts.begin();
    int64_t sum = 0;
    CRT crt;
    for (auto& l : lines) {
        auto x_before = cpu.x;
        // we starting cycle cpu.t + 1
        auto started_cycle = cpu.t + 1;
        if (l.starts_with("noop")) {
            cpu.noop();
        } else if (l.starts_with("addx")) {
            auto ss = Split(l, " ");
            assert(~ss == 2);
            auto n = must_from_chars<int64_t>(ss[1]);
            cpu.addx(n);
        } else {
            assert(false);
        }
        // we finished cycle cpu.t
        [[maybe_unused]] auto finished_cycle = cpu.t;
        // printf("%d..%d: %lld -> %lld\n", started_cycle, finished_cycle, x_before, cpu.x);
        if (it != ts.end()) {
            // We're interested what was during cycle *it
            if (started_cycle <= *it && *it <= finished_cycle) {
                auto strength = *it * x_before;
                printf("%d %lld, strength %lld\n", *it, x_before, strength);
                sum += strength;
                ++it;
            }
        }
        for (int i = started_cycle; i <= finished_cycle; ++i) {
            if (x_before - 1 <= ((i - 1) % W) && ((i - 1) % W) <= x_before + 1) {
                crt.plot(i);
            }
        }
    }
    printf("p1 %lld\n", sum);
    crt.print();
}

// 22
// 42
