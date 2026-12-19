#include "../common/util.h"

struct RC
{
    int r, c;
    bool operator==(const RC& r) const = default;
    bool operator<(const RC& y) const noexcept
    {
        if (r < y.r) {
            return true;
        }
        if (r > y.r) {
            return false;
        }
        return c < y.c;
    }
};

using VS = vector<string>;

char at(const VS& M, int r, int c)
{
    const int N = M.size();
    if (r < 0 || c < 0 || N <= r || N <= c) {
        return '#';
    }
    return M[r][c];
}

bool can_go_down(char c)
{
    return string_view(".|7F").find(c) != string_view::npos;
}

bool can_go_up(char c)
{
    return string_view(".|JL").find(c) != string_view::npos;
}

bool can_go_left(char c)
{
    return string_view(".-J7").find(c) != string_view::npos;
}

bool can_go_right(char c)
{
    return string_view(".-FL").find(c) != string_view::npos;
}

bool goes_down(char c)
{
    return string_view("|7F").find(c) != string_view::npos;
}

bool goes_up(char c)
{
    return string_view("|JL").find(c) != string_view::npos;
}

bool goes_left(char c)
{
    return string_view("-J7").find(c) != string_view::npos;
}

bool goes_right(char c)
{
    return string_view("-FL").find(c) != string_view::npos;
}

string possibilities(const VS& M, int r, int c)
{
    auto top = at(M, r - 1, c);
    auto right = at(M, r, c + 1);
    auto bottom = at(M, r + 1, c);
    auto left = at(M, r, c - 1);
    string s;
    // |
    if (can_go_down(top) && !goes_left(right) && can_go_up(bottom) && !goes_right(left)) {
        s += '|';
    }
    // -
    if (can_go_left(right) && can_go_right(left) && !goes_down(top) && !goes_up(bottom)) {
        s += '-';
    }
    // L
    if (can_go_down(top) && can_go_left(right) && !goes_right(left) && !goes_up(bottom)) {
        s += 'L';
    }
    // F
    if (can_go_up(bottom) && can_go_left(right) && !goes_right(left) && !goes_down(top)) {
        s += 'F';
    }
    // J
    if (can_go_down(top) && can_go_right(left) && !goes_left(right) && !goes_up(bottom)) {
        s += 'J';
    }
    // 7
    if (can_go_right(left) && can_go_up(bottom) && !goes_left(right) && !goes_down(top)) {
        s += '7';
    }
    return s;
}

optional<char> try_update(const VS& M, int r, int c)
{
    const auto s = possibilities(M, r, c);
    if (s.size() == 1) {
        return s.front();
    }
    return nullopt;
}

size_t get_cost(const VS& M)
{
    const auto N = M.size();
    size_t cost = 0;
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            size_t t = 0;
            switch (M[r][c]) {
                case '|':
                    t = 2;
                    break;
                case '-':
                    t = 3;
                    break;
                case 'F':
                    t = 5;
                    break;
                case '7':
                    t = 7;
                    break;
                case 'L':
                    t = 11;
                    break;
                case 'J':
                    t = 13;
                    break;
                default:
                    break;
            }
            const auto pf = 1 + size_t(r) + size_t(c) * 1000;
            cost += t * pf;
        }
    }
    return cost;
}

void p1()
{
    auto M = ReadFileByLines(INPUT_DIR "/09.txt");
    const auto N = M.size();
    for (auto& r : M) {
        assert(r.size() == N);
    }
    bool changed = false;
    for (;;) {
        changed = false;
        for (int r = 0; r < N; ++r) {
            for (int c = 0; c < N; ++c) {
                auto& s = M[r][c];
                if (s == '.') {
                    if (auto s2 = try_update(M, r, c)) {
                        s = *s2;
                        changed = true;
                    }
                }
            }
        }
        if (!changed) {
            break;
        }
    }

    println("cost: {}", get_cost(M));
}

vector<RC> get_leads_to(const VS& M, int r, int c)
{
    vector<RC> rcs;
    switch (M[r][c]) {
        case '|':
            return {RC{r - 1, c}, RC{r + 1, c}};
        case '-':
            return {RC{r, c - 1}, RC{r, c + 1}};
        case 'F':
            return {RC{r + 1, c}, RC{r, c + 1}};
        case '7':
            return {RC{r + 1, c}, RC{r, c - 1}};
        case 'L':
            return {RC{r - 1, c}, RC{r, c + 1}};
        case 'J':
            return {RC{r - 1, c}, RC{r, c - 1}};
        default:
            assert(false);
            return {};
    }
}

enum class Loop
{
    full,
    small,
    no
};
Loop test_loop_at(const VS& M, int r, int c, size_t full_loop_count)
{
    auto t = M[r][c];
    assert(t != '.' && t != '#');

    const int r0 = r;
    const int c0 = c;
    optional<RC> prc;
    size_t count = 0;
    for (;;) {
        auto t = M[r][c];
        if (t == '.' || t == '#') {
            return Loop::no;
        }
        ++count;
        int nr = r, nc = c;
        if ((!prc || prc->c != c - 1) && goes_left(t)) {
            --nc;
        } else if ((!prc || prc->c != c + 1) && goes_right(t)) {
            ++nc;
        } else if ((!prc || prc->r != r + 1) && goes_down(t)) {
            ++nr;
        } else if ((!prc || prc->r != r - 1) && goes_up(t)) {
            --nr;
        } else {
            assert(false);
        }
        if (nr == r0 && nc == c0) {
            return count == full_loop_count ? Loop::full : Loop::small;
        }
        prc = RC{r, c};

        r = nr;
        c = nc;
    }
}

bool is_single_loop(VS M, int r0, int c0)
{
    int r = r0;
    int c = c0;
    optional<RC> prc;
    for (;;) {
        auto rcs = get_leads_to(M, r, c);
        assert(rcs.size() == 2);
        if (!prc || *prc != rcs[0]) {
            prc = RC{r, c};
            r = rcs[0].r;
            c = rcs[0].c;
        } else {
            assert(*prc != rcs[1]);
            prc = RC{r, c};
            r = rcs[1].r;
            c = rcs[1].c;
        }
        M[prc->r][prc->c] = '#';
        if (r == r0 && c == c0) {
            break;
        }
    }
    for (auto& row : M) {
        for (auto c : row) {
            assert(c != '.');
            if (c != '#') {
                return false;
            }
        }
    }
    return true;
}

bool is_single_loop(const VS& M)
{
    const auto N = M.size();
    // Find a non-#
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            auto t = M[r][c];
            assert(t != '.');
            if (M[r][c] != '#') {
                return is_single_loop(M, r, c);
            }
        }
    }
    assert(false);
    return false;
}

optional<size_t> solve(VS& M)
{
    const auto N = M.size();

    vector<RC> single_fixes;
    // Fix unambiguous
    bool changed = false;
    bool exit = false;
    for (;;) {
        changed = false;
        for (int r = 0; r < N && !exit; ++r) {
            for (int c = 0; c < N; ++c) {
                auto& s = M[r][c];
                if (s == '.') {
                    auto s2s = possibilities(M, r, c);
                    if (s2s.empty()) {
                        exit = true;
                        break;
                    }
                    if (s2s.size() == 1) {
                        single_fixes.emplace_back(r, c);
                        s = s2s[0];
                        changed = true;
                    }
                }
            }
        }
        if (!changed || exit) {
            break;
        }
    }
    auto restore = [&] {
        for (auto& rc : single_fixes) {
            M[rc.r][rc.c] = '.';
        }
    };
    if (exit) {
        restore();
        return nullopt;
    }

    // Find first ambiguous
    struct Best
    {
        string options;
        RC rc;
    };
    optional<Best> best;

    for (int r = 0; r < N && !best || best->options.size() > 2; ++r) {
        for (int c = 0; c < N; ++c) {
            char s = M[r][c];
            if (s == '.') {
                auto s2 = possibilities(M, r, c);
                assert(s2.size() > 1);
                if (!best || s2.size() < best->options.size()) {
                    best = Best{s2, RC{r, c}};
                    if (best->options.size() == 2) {
                        break;
                    }
                }
            }
        }
    }
    if (!best) {
        if (is_single_loop(M)) {
            return get_cost(M);
        }
        restore();
        return nullopt;
    }
    assert(best);
    auto& best_tile_ref = M[best->rc.r][best->rc.c];
    const auto best_tile_orig = best_tile_ref;
    for (auto c : best->options) {
        best_tile_ref = c;
        auto cost = solve(M);
        if (cost) {
            return cost;
        }
    }
    best_tile_ref = best_tile_orig;
    restore();
    return nullopt;
}

optional<size_t> solve2(VS& M, vector<pair<RC, string>>& undecideds, size_t full_loop_count)
{
    using UD = pair<RC, string>;
    vector<UD> undecideds_restore;
    // pick first undecided that's still undecided
    optional<UD> ud;
    while (!undecideds.empty()) {
        auto x = undecideds.back();
        undecideds.pop_back();
        undecideds_restore.push_back(x);
        if (M[x.first.r][x.first.c] == '.') {
            ud = x;
            break;
        }
    }

    auto restore = [&] {
        while (!undecideds_restore.empty()) {
            undecideds.push_back(undecideds_restore.back());
            undecideds_restore.pop_back();
        }
    };

    static size_t least = SIZE_MAX;
    if (undecideds.size() < least) {
        least = undecideds.size();
        println("undecideds.size() = {}", least);
    }

    if (!ud) {
        if (undecideds.empty()) {
            if (is_single_loop(M)) {
                return get_cost(M);
            }
            static int counter = 0;
            println("Not single loop {}", ++counter);
            restore();
            return nullopt;
        }
    }

    // Process ud:
    const auto r = ud->first.r;
    const auto c = ud->first.c;
    auto& tile = M[r][c];
    auto udsecond = possibilities(M, r, c);
    assert(!udsecond.empty());
    assert(tile == '.');
    for (auto o : udsecond) {
        tile = o;

        switch (test_loop_at(M, r, c, full_loop_count)) {
            case Loop::full:
                return get_cost(M);
            case Loop::small:
                continue;
            case Loop::no:
                break;
        }

        const auto add_single_ps_neighbors = [&M](vector<RC>& todo_, int u, int v) {
            for (int d : {-1, 1}) {
                if (at(M, u + d, v) == '.' && possibilities(M, u + d, v).size() == 1) {
                    todo_.emplace_back(u + d, v);
                }
                if (at(M, u, v + d) == '.' && possibilities(M, u, v + d).size() == 1) {
                    todo_.emplace_back(u, v + d);
                }
            }
        };
        vector<RC> todo;
        add_single_ps_neighbors(todo, r, c);
        vector<RC> single_fixes;
        bool unsolvable = false;
        while (!todo.empty()) {
            vector<RC> new_todo;
            for (auto td : todo) {
                auto& tdc = M[td.r][td.c];
                if (tdc != '.') {
                    continue;
                }
                auto ps = possibilities(M, td.r, td.c);
                if (ps.empty()) {
                    unsolvable = true;
                    break;
                }
                if (ps.size() == 1) {
                    tdc = ps[0];
                    single_fixes.emplace_back(td.r, td.c);
                    switch (test_loop_at(M, td.r, td.c, full_loop_count)) {
                        case Loop::full:
                            return get_cost(M);
                        case Loop::small:
                            unsolvable = true;
                            break;
                        case Loop::no:
                            add_single_ps_neighbors(new_todo, td.r, td.c);
                            break;
                    }
                }
                if (unsolvable) {
                    break;
                }
            }
            if (unsolvable) {
                break;
            }
            todo = MOVE(new_todo);
            sort(BE(todo));
            todo.erase(unique(BE(todo)), todo.end());
        }
        if (!unsolvable) {
            auto cost = solve2(M, undecideds, full_loop_count);
            if (cost) {
                return cost;
            }
        }
        for (auto& sf : single_fixes) {
            M[sf.r][sf.c] = '.';
        }
    }
    tile = '.';
    restore();
    return nullopt;
}

optional<size_t> solve1(VS& M)
{
    const auto N = M.size();

    // Fix unambiguous
    bool changed = false;
    for (;;) {
        changed = false;
        for (int r = 0; r < N; ++r) {
            for (int c = 0; c < N; ++c) {
                auto& s = M[r][c];
                if (s == '.') {
                    auto s2s = possibilities(M, r, c);
                    assert(!s2s.empty());
                    if (s2s.size() == 1) {
                        s = s2s[0];
                        changed = true;
                    }
                }
            }
        }
        if (!changed) {
            break;
        }
    }

    vector<pair<RC, string>> undecideds;
    size_t full_loop_count = N * N;
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            auto& s = M[r][c];
            if (s == '#') {
                --full_loop_count;
            } else if (s == '.') {
                auto s2s = possibilities(M, r, c);
                assert(s2s.size() > 1);
                undecideds.emplace_back(RC{r, c}, s2s);
            }
        }
    }

    sort(BE(undecideds),
         [](const auto& a, const auto& b) { return a.second.size() > b.second.size(); });
    return solve2(M, undecideds, full_loop_count);
}

void p2()
{
    auto M = ReadFileByLines(INPUT_DIR "/09.txt");
    const auto N = M.size();
    for (auto& r : M) {
        assert(r.size() == N);
    }

    auto cost = solve1(M);

    if (cost) {
        println("cost: {}", *cost);
    } else {
        println("cost: nullopt");
    }
}

int main()
{
    p1();
    p2();
    return EXIT_SUCCESS;
}

// P1 6937295409 too low
// P2 7983854902