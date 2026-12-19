#include "../common/util.h"

size_t solve(const string& barcode)
{
    for (size_t l = 1; l <= barcode.size(); ++l) {
        string is(l, '?');
        size_t isix = 0;
        bool good = true;
        for (size_t i = 0; i < barcode.size(); ++i, isix = (isix + 1) % l) {
            if (is[isix] == barcode[i] || barcode[i] == '?') {
                continue;
            }
            if (is[isix] == '?') {
                is[isix] = barcode[i];
                continue;
            }
            good = false;
            break;
        }
        if (good) {
            return l;
        }
    }
    assert(false);
    return SIZE_MAX;
}

void p1()
{
    const auto ws = ReadFileByLines(INPUT_DIR "/04.txt");
    size_t count = 0;
    for (auto w : ws) {
        count += solve(w);
    }
    println("{}", count);
}

void p2()
{
    const auto ws = ReadFileByLines(INPUT_DIR "/04.txt");
    size_t count = 0;
    string barcode;
    for (auto w : ws) {
        barcode += w;
    }
    println("{}", solve(barcode));
}

int main()
{
    p1();
    p2();
}