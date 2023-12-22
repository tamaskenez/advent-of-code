#include "util.h"

namespace {
const string_view filename = "20e.txt";
}  // namespace

void d20() {
    auto lines = ReadFileByLines(filename);
}
