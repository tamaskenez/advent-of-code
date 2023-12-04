#include <cstdio>
#include <cstdlib>

using namespace std;
namespace fs = std::filesystem;

void d1();
void d2();
void d3();
void d4();

int main(int argc, const char* argv[]) {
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
#undef DAY
        default:
            assert(false);
    }
    return EXIT_SUCCESS;
}
