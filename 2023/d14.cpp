#include "util.h"

int NorthSum(const vector<string>& lines) {
    const auto R = int(~lines);
    const auto C = int(~lines[0]);
    int sum = 0;
    for (int c = 0; c < C; ++c) {
        for (int r = 0; r < R; ++r) {
            if (lines[r][c] == 'O') {
                sum += R - r;
            }
        }
    }
    return sum;
}

vector<string> ToNorth(vector<string> lines) {
    const auto R = int(~lines);
    const auto C = int(~lines[0]);
    for (int c = 0; c < C; ++c) {
        int lastRock = -1;
        for (int r = 0; r < R; ++r) {
            switch (lines[r][c]) {
                case '.':
                    break;
                case '#':
                    lastRock = r;
                    break;
                case 'O': {
                    int nextORow = lastRock + 1;
                    swap(lines[nextORow++][c], lines[r][c]);
                    optional<int> continueAt;
                    for (int t = r + 1; t < R; ++t) {
                        switch (lines[t][c]) {
                            case '.':
                                break;
                            case '#':
                                continueAt = t;
                                break;
                            case 'O':
                                swap(lines[nextORow++][c], lines[t][c]);
                                break;
                            default:
                                assert(false);
                        }
                        if (continueAt) {
                            break;
                        }
                    }
                    r = continueAt.value_or(R) - 1;
                } break;
                default:
                    assert(false);
            }
        }
    }
    return lines;
}

vector<string> ToEast(vector<string> lines) {
    const auto R = int(~lines);
    const auto C = int(~lines[0]);
    for (int r = 0; r < R; ++r) {
        int lastRock = -1;
        for (int c = 0; c < C; ++c) {
            switch (lines[r][c]) {
                case '.':
                    break;
                case '#':
                    lastRock = c;
                    break;
                case 'O': {
                    int nextOColumn = lastRock + 1;
                    swap(lines[r][nextOColumn++], lines[r][c]);
                    optional<int> continueAt;
                    for (int t = c + 1; t < C; ++t) {
                        switch (lines[r][t]) {
                            case '.':
                                break;
                            case '#':
                                continueAt = t;
                                break;
                            case 'O':
                                swap(lines[r][nextOColumn++], lines[r][t]);
                                break;
                            default:
                                assert(false);
                        }
                        if (continueAt) {
                            break;
                        }
                    }
                    c = continueAt.value_or(C) - 1;
                } break;
                default:
                    assert(false);
            }
        }
    }
    return lines;
}

vector<string> ToWest(vector<string> lines) {
    const auto R = int(~lines);
    const auto C = int(~lines[0]);
    for (int r = 0; r < R; ++r) {
        int lastRock = C;
        for (int c = C - 1; c >= 0; --c) {
            switch (lines[r][c]) {
                case '.':
                    break;
                case '#':
                    lastRock = c;
                    break;
                case 'O': {
                    int nextOColumn = lastRock - 1;
                    swap(lines[r][nextOColumn--], lines[r][c]);
                    optional<int> continueAt;
                    for (int t = c - 1; t >= 0; --t) {
                        switch (lines[r][t]) {
                            case '.':
                                break;
                            case '#':
                                continueAt = t;
                                break;
                            case 'O':
                                swap(lines[r][nextOColumn--], lines[r][t]);
                                break;
                            default:
                                assert(false);
                        }
                        if (continueAt) {
                            break;
                        }
                    }
                    c = continueAt.value_or(-1) + 1;
                } break;
                default:
                    assert(false);
            }
        }
    }
    return lines;
}

vector<string> ToSouth(vector<string> lines) {
    const auto R = int(~lines);
    const auto C = int(~lines[0]);
    for (int c = 0; c < C; ++c) {
        int lastRock = R;
        for (int r = R - 1; r >= 0; --r) {
            switch (lines[r][c]) {
                case '.':
                    break;
                case '#':
                    lastRock = r;
                    break;
                case 'O': {
                    int nextORow = lastRock - 1;
                    swap(lines[nextORow--][c], lines[r][c]);
                    optional<int> continueAt;
                    for (int t = r - 1; t >= 0; --t) {
                        switch (lines[t][c]) {
                            case '.':
                                break;
                            case '#':
                                continueAt = t;
                                break;
                            case 'O':
                                swap(lines[nextORow--][c], lines[t][c]);
                                break;
                            default:
                                assert(false);
                        }
                        if (continueAt) {
                            break;
                        }
                    }
                    r = continueAt.value_or(-1) + 1;
                } break;
                default:
                    assert(false);
            }
        }
    }
    return lines;
}

vector<string> Cycle(vector<string> lines) {
    lines = ToNorth(lines);
    lines = ToEast(lines);
    lines = ToSouth(lines);
    lines = ToWest(lines);
    return lines;
}

void d14() {
    string_view filename = "14.txt";
    auto lines = ReadFileByLines(filename);
    lines = ToNorth(lines);
    int sum = NorthSum(lines);
    printf("p1 %d\n", sum);

    lines = ReadFileByLines(filename);
    const int N = 1000000000;
    using VS = vector<string>;
    map<VS, int> m;
    optional<int> sum2;
    for (int i = 0; i < N; ++i) {
        if (i % 100000 == 0) {
            printf("%d %f%%\n", i, double(i) / N * 100);
        }
        lines = Cycle(lines);
        printf("%d: %d\n", i, NorthSum(lines));
        auto it = m.find(lines);
        if (it == m.end()) {
            m[lines] = i;
        } else {
            // it->second
            // ..
            // ..
            // it->second + period
            // ..
            // ..
            // it->second + k * period + D = N
            // it->second + D
            // k * period + D = N - it->second

            printf("After %d it's the same as after %d\n", i, it->second);
            int period = i - it->second;
            int D = ((N - 1) - it->second) % period;
            for (auto& [k, v] : m) {
                if (v == it->second + D) {
                    sum2 = NorthSum(k);
                    break;
                }
            }
        }
        if (sum2) {
            break;
        }
        // printf("------\n");
        // for (auto& l : lines) {
        //     printf("%s\n", l.c_str());
        // }
    }
    printf("p2 %d\n", *sum2);
}
// 15
// 60
