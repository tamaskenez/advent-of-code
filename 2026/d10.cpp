#include "../common/util.h"

struct RC
{
    int r, c;
    auto operator<=>(const RC& x) const = default;
};

RC operator-(const RC& x, const RC& y)
{
    return RC{x.r - y.r, x.c - y.c};
}

RC abs(const RC& x)
{
    return RC{abs(x.r), abs(x.c)};
}

int sumrc(const RC& x)
{
    return x.r + x.c;
}

namespace std {
template <>
struct hash<RC>
{
    std::size_t operator()(RC const& s) const noexcept
    {
        auto h = ::hash_value(s.r);
        ::hash_combine(h, s.c);
        return h;
    }
};
template <>
struct hash<vector<RC>>
{
    std::size_t operator()(vector<RC> const& s) const noexcept
    {
        return hash_range(s.begin(), s.end());
    }
};
}  // namespace std

using VS = vector<string>;

size_t p1_region_robot(const VS& M, RC rob)
{
    assert(M[rob.r][rob.c] == '@');
    unordered_set<RC> done;
    vector<RC> front = {rob};
    done.insert(rob);
    bool shelter_reached = false;
    size_t steps = 0;
    for (;;) {
        ++steps;
        vector<RC> next_front;
        const auto add = [&](int r, int c) {
            if ((M[r][c] != '.' && M[r][c] != 'S') || done.contains(RC{r, c})) {
                return;
            }
            done.insert(RC{r, c});
            next_front.push_back(RC{r, c});
            if (M[r][c] == 'S') {
                shelter_reached = true;
            }
        };
        assert(!front.empty());
        for (auto f : front) {
            add(f.r + 1, f.c);
            add(f.r - 1, f.c);
            add(f.r, f.c + 1);
            add(f.r, f.c - 1);
        }
        if (shelter_reached) {
            return steps;
        }
        front = MOVE(next_front);
    }
    assert(false);
    return SIZE_MAX;
}

using RC2Steps = unordered_map<RC, int>;

RC2Steps p2_region_robot(const VS& M, const RC shelter)
{
    RC2Steps rcs;
    assert(M[shelter.r][shelter.c] == 'S');
    vector<RC> front = {shelter};
    rcs[shelter] = 0;
    int steps = 0;
    while (!front.empty()) {
        ++steps;
        vector<RC> next_front;
        const auto add = [&](int r, int c) {
            if (M[r][c] != '#' && !rcs.contains(RC{r, c})) {
                rcs[RC{r, c}] = steps;
                next_front.push_back(RC{r, c});
            }
        };
        for (auto f : front) {
            add(f.r + 1, f.c);
            add(f.r - 1, f.c);
            add(f.r, f.c + 1);
            add(f.r, f.c - 1);
        }
        front = MOVE(next_front);
    }
    return rcs;
}

int steps_to_go_at_least_ms_unsorted(const vector<RC>& robots, const vector<RC2Steps>& MS)
{
    assert(robots.size() == MS.size());
    const auto R = robots.size();
    int maxdist = 0;
    for (size_t j = 0; j < R; ++j) {
        auto& msj = MS[j];
        auto it = msj.find(robots[j]);
        assert(it != msj.end());
        maxdist = std::max(maxdist, it->second);
    }
    return maxdist;
}

int steps_to_go_at_least_ms(const vector<RC>& robots, const vector<RC2Steps>& MS)
{
    assert(robots.size() == MS.size());
    const auto R = robots.size();
    vector<vector<int>> Crs(R);
    vector<vector<int>> Csr(R);
    struct Dist
    {
        int steps;
        int i, j;
    };
    vector<Dist> dists;
    dists.reserve(R * R);
    for (size_t i = 0; i < R; ++i) {
        Csr[i].reserve(R);
        Crs[i].reserve(R);
    }
    for (size_t i = 0; i < R; ++i) {
        for (size_t j = 0; j < R; ++j) {
            auto& msj = MS[j];
            auto it = msj.find(robots[i]);
            if (it == msj.end()) {
                continue;
            }
            dists.emplace_back(it->second, i, j);
            Crs[i].emplace_back(j);
            Csr[j].emplace_back(i);
        }
    }
    ra::sort(dists, [](const Dist& a, const Dist& b) { return a.steps > b.steps; });
    optional<int> maxdist;
    for (auto& d : dists) {
        auto& ci = Crs[d.i];
        auto& cj = Csr[d.j];
        if (ci.size() > 1 && cj.size() > 1) {
            auto it = find(BE(ci), d.j);
            auto jt = find(BE(cj), d.i);
            assert(it != ci.end() && jt != cj.end());
            ci.erase(it);
            cj.erase(jt);
        } else {
            maxdist = d.steps;
            break;
        }
    }
    assert(maxdist);

    return *maxdist;
}

int steps_to_go_at_least_manhattan(const vector<RC>& robots, const vector<RC>& shelters)
{
    assert(robots.size() == shelters.size());
    const auto R = robots.size();
    vector<vector<int>> Crs(R);
    vector<vector<int>> Csr(R);
    struct Dist
    {
        int steps;
        int i, j;
    };
    vector<Dist> dists;
    dists.reserve(R * R);
    for (size_t i = 0; i < R; ++i) {
        Csr[i].reserve(R);
        Crs[i].reserve(R);
    }
    for (size_t i = 0; i < R; ++i) {
        for (size_t j = 0; j < R; ++j) {
            const auto d = sumrc(abs(robots[i] - shelters[j]));
            dists.emplace_back(d, i, j);
            Crs[i].emplace_back(j);
            Csr[j].emplace_back(i);
        }
    }
    ra::sort(dists, [](const Dist& a, const Dist& b) { return a.steps > b.steps; });
    optional<int> maxdist;
    for (auto& d : dists) {
        auto& ci = Crs[d.i];
        auto& cj = Csr[d.j];
        if (ci.size() > 1 && cj.size() > 1) {
            auto it = find(BE(ci), d.j);
            auto jt = find(BE(cj), d.i);
            assert(it != ci.end() && jt != cj.end());
            ci.erase(it);
            cj.erase(jt);
        } else {
            maxdist = d.steps;
            break;
        }
    }
    assert(maxdist);

    return *maxdist;
}

size_t p2_region(const VS& M)
{
    vector<RC> robots, shelters;
    const auto H = M.size();
    for (size_t r = 0; r < H; ++r) {
        auto& row = M[r];
        for (size_t c = 0; c < row.size(); ++c) {
            auto t = row[c];
            if (t == '@') {
                robots.emplace_back(r, c);
            } else if (t == 'S') {
                shelters.emplace_back(r, c);
            }
        }
    }
    ra::sort(robots);
    ra::sort(shelters);
    println("{} robots, {} shelters", robots.size(), shelters.size());
    assert(robots.size() == shelters.size());
    // Flood from shelters.
    const auto R = robots.size();
    vector<RC2Steps> MS;
    for (size_t r = 0; r < R; ++r) {
        MS.emplace_back(p2_region_robot(M, shelters[r]));
    }
    // rcs[rc] contains the steps the robot can reach its shelter from there.
    struct State
    {
        vector<RC> robots;
        int steps_so_far;
    };
    std::multimap<int, State> state_by_min_steps_total;
    std::unordered_set<vector<RC>> done = {robots};
    const auto min_steps0 = steps_to_go_at_least_ms(robots, MS);
    const auto steps_so_far0 = 0;
    state_by_min_steps_total.emplace(min_steps0 + steps_so_far0, State{robots, steps_so_far0});
    struct Solution
    {
        int solution_key;
        int steps;
    };
    optional<Solution> solution;
    for (;;) {
        if (state_by_min_steps_total.empty()) {
            assert(solution);
            return solution->steps;
        }
        assert(!state_by_min_steps_total.empty());
        auto bit = state_by_min_steps_total.begin();
        const auto solution_key = bit->first;
        const auto state = MOVE(*bit);
        state_by_min_steps_total.erase(bit);
        // Create all possible next steps.
        if (solution && solution->solution_key < solution_key) {
            return solution->steps;
        }
        const auto add_next_step = [&](vector<RC> robots, int dr, int dc) {
            assert(dr == 0 || dc == 0);
            const auto R = robots.size();
            using RX = pair<RC, int>;
            vector<RX> robsix;
            robsix.reserve(R);
            for (size_t i = 0; i < R; ++i) {
                robsix.emplace_back(robots[i], i);
            }
            // sort such that the ones in the moving direction come first.
            std::sort(robsix.begin(), robsix.end(), [=](const RX& a, const RX& b) {
                const int aa = a.first.r * dr + a.first.c * dc;
                const int bb = b.first.r * dr + b.first.c * dc;
                return bb < aa;
            });
            bool one_moved = false;
            for (size_t i = 0; i < robsix.size(); ++i) {
                auto [pos, ix] = robsix[i];
                auto new_pos = optional<RC>(std::in_place, pos.r + dr, pos.c + dc);
                if (M[new_pos->r][new_pos->c] == '#') {
                    new_pos.reset();
                } else {
#if 0
                    // Then it's @ or S or '.', all OK.
                    // Check if a robot before us is stuck here.
                    for (size_t j = 0; j < i; ++j) {
                        if (new_pos == robsix[j].first) {
                            new_pos.reset();
                            break;
                        }
                    }
#endif
                }
                if (new_pos) {
                    robots[ix] = *new_pos;
                    one_moved = true;
                } else {
                    robots[ix] = pos;
                }
            }
            ra::sort(robots);
            if (one_moved && !done.contains(robots)) {
                done.emplace(robots);
                const auto steps_so_far = state.second.steps_so_far + 1;
                const auto at_least = steps_to_go_at_least_ms(robots, MS);
                state_by_min_steps_total.emplace(at_least + steps_so_far,
                                                 State{MOVE(robots), steps_so_far});
                if (at_least == 0) {
                    println("Steps: {}", steps_so_far);
                    if (!solution || steps_so_far < solution->steps) {
                        solution = Solution{solution_key, steps_so_far};
                    }
                }
            }
            return nullopt;
        };
        add_next_step(state.second.robots, 1, 0);
        add_next_step(state.second.robots, -1, 0);
        add_next_step(state.second.robots, 0, 1);
        add_next_step(state.second.robots, 0, -1);
    }
    return 0;
}

size_t p2_region2(const VS& M)
{
    // true-true: 499
    // false-true: 499
    // true-false: 501
    // false-false 501

    constexpr bool sortrc = false;
    constexpr bool manhattan = true;

    vector<RC> robots, shelters;
    const auto H = M.size();
    for (size_t r = 0; r < H; ++r) {
        auto& row = M[r];
        for (size_t c = 0; c < row.size(); ++c) {
            auto t = row[c];
            if (t == '@') {
                robots.emplace_back(r, c);
            } else if (t == 'S') {
                shelters.emplace_back(r, c);
            }
        }
    }
    if (sortrc) {
        ra::sort(robots);
        ra::sort(shelters);
    }
    const auto R = robots.size();

    if (R != 2) {
        return 0;
    }

    println("{} robots, {} shelters", robots.size(), shelters.size());
    assert(robots.size() == shelters.size());

    struct State
    {
        vector<RC> robots;
        string steps_so_far;
    };
    map<int, vector<State>> states_by_steps_total_at_least;

    vector<RC2Steps> MS;
    for (size_t r = 0; r < R; ++r) {
        MS.emplace_back(p2_region_robot(M, shelters[r]));
    }

    const auto get_steps_to_go_at_least = [&](const vector<RC>& rs) {
        if (manhattan) {
            if (sortrc) {
                return steps_to_go_at_least_manhattan(rs, shelters);
            } else {
                int maxd = 0;
                for (size_t i = 0; i < R; ++i) {
                    maxd = std::max(maxd, sumrc(abs(rs[i] - shelters[i])));
                }
                if ((false)) {
                    int maxd2 = steps_to_go_at_least_ms_unsorted(rs, MS);
                    assert(maxd <= maxd2);
                }
                return maxd;
            }
        } else {
            if (sortrc) {
                return steps_to_go_at_least_ms(rs, MS);
            } else {
                // return 0;
                return steps_to_go_at_least_ms_unsorted(rs, MS);
            }
        }
    };
    states_by_steps_total_at_least[get_steps_to_go_at_least(robots)].emplace_back(
        State{robots, ""});
    std::unordered_set<vector<RC>> done = {robots};

    if (sortrc) {
        assert(is_sorted(BE(shelters)));
    }

    const string best_path =
        "RRRRRRDDDDRRDDRRRRRRDDDDLLDDRRDDRRUUUUUUULLURRUURRUURRRRUURRDRRDDRRUURRDDRRDDRRUURRRRRRDDL"
        "LLLUULLLLDDRRDDLLDDRRDDDDDDRUURDRDLLDDRRDDDDLDDDDLLUULLLLDDLULURRUULLDDLLUUUULLUURRUULLLLD"
        "DDDLLDDRRRRDDLLDDLLUULLLLLLDDDDDDRRUURRDDRRDDLLDDDDLLDDLLLLDDRRDDDDLLDDRRRRDDLLLLDDRRUURRR"
        "RRRRRRRUUUURRDDRRUUUUUULLDDLLLLDDLLDDLLUUUURRUURRUULLUUUUUURRDDRRUUUURRUURRDDDDLLDDRRRRDDR"
        "RDDDDLLUULLUULDLDRRDDLLDDRRRRUURDDDDDDDDDDDRRRDLLLLDDDDLLDDRRRRUURRRRUULLLLUURRDDRRRRDDDDR"
        "RRRRRUURRDDRRUULLUULLLLUUUURRDDRRRRRRDDDDDDDD";

    optional<int> best_total_steps;
    for (;;) {
        assert(!states_by_steps_total_at_least.empty());
        auto it_begin = states_by_steps_total_at_least.begin();
        const auto steps_total_at_least = it_begin->first;
        const auto current_steps_total_at_least = MOVE(it_begin->second);
        states_by_steps_total_at_least.erase(it_begin);
        for (const State& state : current_steps_total_at_least) {
            assert(
                cmp_less_equal(steps_total_at_least,
                               state.steps_so_far.size() + get_steps_to_go_at_least(state.robots)));
            if (sortrc) {
                assert(is_sorted(BE(state.robots)));
            }
            if (state.robots == shelters &&
                (!best_total_steps || cmp_less(state.steps_so_far.size(), *best_total_steps))) {
                best_total_steps = state.steps_so_far.size();
                if (best_total_steps == 495) {
                    println("state.steps_so_far = {}", state.steps_so_far);
                    NOP;
                }
                continue;
            }
            bool best_next_char_added = false;
            const auto add = [&](const vector<RC>& robs, int dr, int dc,
                                 const string& steps_so_far) {
                assert(dr == 0 || dc == 0);
                auto new_robs = robs;
                for (size_t i = 0; i < R; ++i) {
                    auto& rob = new_robs[i];
                    const auto new_pos = RC{rob.r + dr, rob.c + dc};
                    if (M[new_pos.r][new_pos.c] != '#') {
                        rob = new_pos;
                    }
                }
                if (sortrc) {
                    ra::sort(new_robs);
                }
                new_robs.erase(unique(BE(new_robs)), new_robs.end());
                assert(new_robs.size() == R);
                const vector<RC> aaa = {RC{1, 27}, RC{2, 59}};
                if (new_robs == aaa) {
                    println("steps_so_far.size() {}", state.steps_so_far.size());
                    NOP;
                }
                if (!done.contains(new_robs)) {
                    done.emplace(new_robs);
                    const auto steps_to_go = get_steps_to_go_at_least(new_robs);
                    const auto new_steps_total_at_least = steps_to_go + steps_so_far.size() + 1;
                    char dir_char;
                    switch (dr) {
                        case -1:
                            dir_char = 'U';
                            break;
                        case 1:
                            dir_char = 'D';
                            break;
                        case 0:
                            switch (dc) {
                                case -1:
                                    dir_char = 'L';
                                    break;
                                case 1:
                                    dir_char = 'R';
                                    break;
                                default:
                                    assert(false);
                                    break;
                            }
                            break;
                        default:
                            assert(false);
                            break;
                    }
                    auto new_path = steps_so_far + dir_char;
                    if (best_path.starts_with(new_path)) {
                        best_next_char_added = true;
                        println("steps_to_at_least = {} for new state ({} + {})",
                                new_steps_total_at_least, steps_to_go, new_path.size());
                    }
                    states_by_steps_total_at_least[int(new_steps_total_at_least)].emplace_back(
                        State{MOVE(new_robs), MOVE(new_path)});
                }
            };
            UNUSED static int counter = 0;
            ++counter;
            if (counter == 22012) {
                println("steps_so_far.size() {}", state.steps_so_far.size());
                vector<RC> a = {RC{1, 27}, RC{2, 59}};
                assert(best_path.starts_with(state.steps_so_far));
                UNUSED auto next_char = best_path[state.steps_so_far.size()];
                NOP;
            }
            add(state.robots, 1, 0, state.steps_so_far);
            add(state.robots, -1, 0, state.steps_so_far);
            add(state.robots, 0, 1, state.steps_so_far);
            add(state.robots, 0, -1, state.steps_so_far);
            if (best_path.starts_with(state.steps_so_far) && !best_next_char_added) {
                NOP;
            }
        }
        if (best_total_steps &&
            (states_by_steps_total_at_least.empty() ||
             states_by_steps_total_at_least.begin()->first > *best_total_steps)) {
            println("Steps: {}", *best_total_steps);
            size_t max_found = 0;
            for (auto& [k, v] : states_by_steps_total_at_least) {
                for (auto& x : v) {
                    if (best_path.starts_with(x.steps_so_far)) {
                        if (x.steps_so_far.size() > max_found) {
                            max_found = x.steps_so_far.size();
                            println("found {}, {} + {} = {}", max_found, k - x.steps_so_far.size(),
                                    x.steps_so_far.size(), k);
                        }
                    }
                }
            }
            return *best_total_steps;
        }
    }
}

size_t p1_region(const VS& M)
{
    vector<RC> robots, shelters;
    const auto H = M.size();
    for (size_t r = 0; r < H; ++r) {
        auto& row = M[r];
        for (size_t c = 0; c < row.size(); ++c) {
            auto t = row[c];
            if (t == '@') {
                robots.emplace_back(r, c);
            } else if (t == 'S') {
                shelters.emplace_back(r, c);
            }
        }
    }
    println("{} robots, {} shelters", robots.size(), shelters.size());
    assert(robots.size() == shelters.size());
    // Flood from robots.
    const auto R = robots.size();
    size_t sum = 0;
    for (size_t r = 0; r < R; ++r) {
        sum += p1_region_robot(M, robots[r]);
    }
    println("sum {}", sum);
    return sum;
}

size_t p1_region2(const VS& M)
{
    vector<RC> robots, shelters;
    const auto H = M.size();
    for (size_t r = 0; r < H; ++r) {
        auto& row = M[r];
        for (size_t c = 0; c < row.size(); ++c) {
            auto t = row[c];
            if (t == '@') {
                robots.emplace_back(r, c);
            } else if (t == 'S') {
                shelters.emplace_back(r, c);
            }
        }
    }
    println("{} robots, {} shelters", robots.size(), shelters.size());
    assert(robots.size() == shelters.size());
    // Flood from robots.
    const auto R = robots.size();
    size_t sum = 0;
    for (size_t r = 0; r < R; ++r) {
        auto rcs = p2_region_robot(M, shelters[r]);
        sum += rcs.at(robots[r]);
    }
    println("sum {}", sum);
    return sum;
}

void p1()
{
    auto M = ReadFileByLines(INPUT_DIR "/10.txt");
    M.emplace_back();
    const auto H = M.size();
    size_t previous_first_row = 0;
    size_t product = 1;
    for (size_t r = 0; r < H; ++r) {
        auto& row = M[r];
        row = string(Trim(row));
        if (row.empty()) {
            product *= p1_region2(VS(M.begin() + previous_first_row, M.begin() + r));
            previous_first_row = r + 1;
        }
    }
    println("product {}", product);
}

void p2()
{
    auto M = ReadFileByLines(INPUT_DIR "/10.txt");
    M.emplace_back();
    const auto H = M.size();
    size_t previous_first_row = 0;
    size_t product = 1;
    for (size_t r = 0; r < H; ++r) {
        auto& row = M[r];
        row = string(Trim(row));
        if (row.empty()) {
            product *= p2_region2(VS(M.begin() + previous_first_row, M.begin() + r));
            previous_first_row = r + 1;
        }
    }
    println("product {}", product);
}

int main()
{
    p1();
    p2();
    return EXIT_SUCCESS;
}

// 628454400 too high
// 625945600 too high