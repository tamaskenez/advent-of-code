#include <cstdio>
#include <cstdlib>

using namespace std;

#define DAY(X) void d##X();
DAY(1)
DAY(2)
DAY(3)
DAY(4)
#undef DAY

int main(int argc, const char* argv[]) {
    assert(argc == 2);
    switch (stoi(argv[1])) {
#define DAY(X)  \
    case X:     \
        d##X(); \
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
