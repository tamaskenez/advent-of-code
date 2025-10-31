#include "util.h"

namespace {
const string_view filename = "22e.txt";
}  // namespace

void d22() {
    auto lines = ReadFileByLines(filename);
}
