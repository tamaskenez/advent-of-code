#include "util.h"

namespace {
const string_view filename = "21e.txt";
}  // namespace

void d21() {
    auto lines = ReadFileByLines(filename);
}
