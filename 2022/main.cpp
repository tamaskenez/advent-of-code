#include <cstdio>
#include <cstdlib>

using namespace std;

#define DAY(X)                 \
    void d##X##_1();           \
    void d##X##_2();           \
    void d##X(int part) {      \
        switch (part) {        \
            case 1:            \
                d##X##_1();    \
                break;         \
            case 2:            \
                d##X##_2();    \
                break;         \
            default:           \
                assert(false); \
        }                      \
    }
DAY(1)
DAY(2)
DAY(3)
DAY(4)
#undef DAY

int main(int argc, const char* argv[]) {
    assert(argc == 3);
    int part = stoi(argv[2]);
    switch (stoi(argv[1])) {
#define DAY(X)      \
    case X:         \
        d##X(part); \
        break;
        DAY(1)
        DAY(2)
        DAY(3)
        DAY(4)
#undef DAY
        default:
            assert(false);
    }
    return EXIT_SUCCESS;
}
