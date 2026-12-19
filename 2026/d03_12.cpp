#include "../common/util.h"

int main()
{
    const auto map = ReadFileByLines(INPUT_DIR "/03.txt");
    const auto H = map.size();
    const auto W = map[0].size();
    for (auto& r : map) {
        assert(r.size() == W);
    }
    assert(W == H);
    size_t count = 0;
    for (size_t r = 0; r + 1 < H; ++r) {
        for (size_t c = 0; c + 1 < W; ++c) {
            if (map[r][c] != '#') {
                continue;
            }
            for (size_t d = 1; r + d < H && c + d < W; ++d) {
                if (map[r][c + d] == '#' && map[r + d][c] == '#' && map[r + d][c + d] == '#') {
                    ++count;
                }
            }
        }
    }
    println("{}", count);
    count = 0;
    for (size_t r = 0; r + 1 < H; ++r) {
        for (size_t c = 0; c + 1 < W; ++c) {
            if (map[r][c] != '#') {
                continue;
            }
            for (size_t c0 = 0; c0 <= c; ++c0) {
                for (size_t c1 = c + 1; c1 < W; ++c1) {
                    const auto d = c1 - c0;
                    const auto rot = c - c0;
                    if (r + d >= H) {
                        continue;
                    }
                    if (map[r + rot][c1] == '#' && map[r + d - rot][c0] == '#' &&
                        map[r + d][c1 - rot] == '#') {
                        ++count;
                    }
                }
            }
        }
    }
    println("{}", count);
}
