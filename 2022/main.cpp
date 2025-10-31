#include <cstdio>
#include <cstdlib>

using namespace std;
namespace fs = std::filesystem;

void d1();
void d2();
void d3();
void d4();
void d5();
void d6();
void d7();
void d8();
void d9();
void d10();
void d11();
void d12();
void d13();
void d14();
void d15();
void d16();

int main([[maybe_unused]] int argc, const char* argv[]) {
    assert(argc == 2);
    fs::current_path(INPUT_DIR);
    switch (stoi(argv[1])) {
#define DAY(X)  \
    case X:     \
        d##X(); \
        break;
        DAY(1)
        DAY(2)
        DAY(3)
        DAY(4)
        DAY(5)
        DAY(6)
        DAY(7)
        DAY(8)
        DAY(9)
        DAY(10)
        DAY(11)
        DAY(12)
        DAY(13)
        DAY(14)
        DAY(15)
        DAY(16)
#undef DAY
        default:
            assert(false);
    }
    return EXIT_SUCCESS;
}
