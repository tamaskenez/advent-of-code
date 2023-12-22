#include "util.h"

namespace {
string_view filename = "16e.txt";
}  // namespace

void d16() {
    auto lines = ReadFileByLines(filename);
    // for (auto& l : lines) {}
}
