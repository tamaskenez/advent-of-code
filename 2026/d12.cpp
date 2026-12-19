#include "../common/util.h"

using Row = string;
using Grid = vector<Row>;
struct Room
{
    Grid gr, gm;
};
using VS = vector<string>;
using VI = vector<int64_t>;
using i64 = int64_t;

constexpr auto k_no_way = INT64_MAX;

struct RC
{
    i64 r, c;
    auto operator<=>(const RC& rhs) const = default;
};

enum class Side
{
    left,
    right,
    top,
    bottom
};
struct Door
{
    Side side;
    i64 d;
    auto operator<=>(const Door& rhs) const = default;
};

string to_string(Side d)
{
    switch (d) {
        case Side::left:
            return "left";
        case Side::right:
            return "right";
        case Side::top:
            return "top";
        case Side::bottom:
            return "bottom";
    }
}

string to_string(Door d)
{
    return format("{}/{}", to_string(d.side), d.d);
}

struct Route
{
    Door from, to;
    i64 steps;
    auto operator<=>(const Route& rhs) const = default;
};
struct Block
{
    Block() = default;
    explicit Block(i64 b) : size(b) {}
    i64 size = INT64_MAX;
    map<Side, set<i64>> doors_on_side;
    vector<Route> routes;
    void add(Door d1, Door d2, i64 steps)
    {
        if (d2 < d1) {
            swap(d1, d2);
        }
        if (steps == k_no_way) {
            return;
        }
        routes.emplace_back(d1, d2, steps);
        doors_on_side[d1.side].insert(d1.d);
        doors_on_side[d2.side].insert(d2.d);
    }
    struct RouteTo
    {
        Door to;
        i64 steps;
    };
    vector<RouteTo> get_routes_from(Door from) const
    {
        vector<RouteTo> result;
        for (auto& r : routes) {
            if (r.from == from) {
                result.emplace_back(r.to, r.steps);
            } else if (r.to == from) {
                result.emplace_back(r.from, r.steps);
            }
        }
        return result;
    }
};

vector<VI> flood_from(const VS& gm, i64 r0, i64 c0, size_t N)
{
    vector<VI> result(N, VI(N, k_no_way));
    vector<RC> front = {RC{r0, c0}};
    result[r0][c0] = 0;
    int step = 0;
    while (!front.empty()) {
        ++step;
        vector<RC> next_front;
        for (auto& f : front) {
            const auto add = [&](RC x, int dr, int dc) {
                const auto r1 = x.r + dr;
                const auto c1 = x.c + dc;
                if (0 <= r1 && cmp_less(r1, N) && 0 <= c1 && cmp_less(c1, N) && gm[r1][c1] == '.' &&
                    result[r1][c1] == k_no_way) {
                    result[r1][c1] = step;
                    next_front.push_back(RC{r1, c1});
                }
            };
            add(f, +1, 0);
            add(f, -1, 0);
            add(f, 0, 1);
            add(f, 0, -1);
        }
        front = MOVE(next_front);
    }
    return result;
}

Block do_room_0(const Room& room, size_t N)
{
    const auto& gm = room.gm;
    auto H = (N - 1) / 2;
    assert(gm[H][0] == '.');
    assert(gm[0][H] == '.');
    assert(gm[H][N - 1] == '.');
    assert(gm[N - 1][H] == '.');
    size_t up, right, down, ud, tr, br;
    {
        auto f = flood_from(gm, 0, H, N);
        up = f[H][0];
        ud = f[N - 1][H];
        tr = f[H][N - 1];
        auto g = flood_from(gm, H, 0, N);
        right = g[H][N - 1];
        down = g[N - 1][H];
        auto h = flood_from(gm, H, N - 1, N);
        br = h[N - 1][H];
    }
    Block b(N);
    i64 h = i64(H);
    b.add(Door{Side::left, h}, Door{Side::top, h}, up);
    b.add(Door{Side::left, h}, Door{Side::right, h}, right);
    b.add(Door{Side::left, h}, Door{Side::bottom, h}, down);
    b.add(Door{Side::top, h}, Door{Side::bottom, h}, ud);
    b.add(Door{Side::top, h}, Door{Side::right, h}, tr);
    b.add(Door{Side::bottom, h}, Door{Side::right, h}, br);
    return b;
}

// 19 x 19
// 19^2 x 19^2 map, 19 exits
// 19^3 x 19^3 map, 19^2 exits on each side
// 19^4 x 19^4 map, 19^3 exits on each side

// 19^9 x 19^9 map, 19^8 exits on each side

Door parent_door(RC blockrc, Door door, i64 N, i64 block_size)
{
    i64 d;
    switch (door.side) {
        case Side::left:
            assert(blockrc.c == 0);
            d = blockrc.r * block_size + door.d;
            break;
        case Side::right:
            assert(blockrc.c == N - 1);
            d = blockrc.r * block_size + door.d;
            break;
        case Side::top:
            assert(blockrc.r == 0);
            d = blockrc.c * block_size + door.d;
            break;
        case Side::bottom:
            assert(blockrc.r == N - 1);
            d = blockrc.c * block_size + door.d;
            break;
    }
    return Door{door.side, d};
}
void flood_from(const vector<vector<Block>>& blocks,
                RC blockrc,
                Door door,
                i64 N,
                Block& parent_block)
{
    const auto BS = blocks[0][0].size;
    assert(parent_block.size == BS * N);
    struct Point
    {
        RC blockrc;
        Door door;
        auto operator<=>(const Point&) const = default;
    };
    map<i64, set<Point>> steps_to_tentative;
    map<Point, i64> tentative_to_steps;
    steps_to_tentative[0].emplace(blockrc, door);
    tentative_to_steps[Point{blockrc, door}] = 0;
    set<Point> visited;
    while (!steps_to_tentative.empty()) {
        auto it = steps_to_tentative.begin();
        if (it->second.empty()) {
            steps_to_tentative.erase(it);
            continue;
        }
        assert(!tentative_to_steps.empty());
        const auto front_steps = it->first;
        auto jt = it->second.begin();
        auto point = *jt;
        it->second.erase(jt);
        auto kt = tentative_to_steps.find(point);
        assert(kt != tentative_to_steps.end());
        assert(kt->second == front_steps);
        tentative_to_steps.erase(kt);

        // point is finalized
        visited.emplace(point);
        if ((point.blockrc.c == 0 && point.door.side == Side::left) ||
            (point.blockrc.c == N - 1 && point.door.side == Side::right) ||
            (point.blockrc.r == 0 && point.door.side == Side::top) ||
            (point.blockrc.r == N - 1 && point.door.side == Side::bottom)) {
            const bool zero_distance = front_steps == 0;
            const bool same_place = blockrc == point.blockrc && door == point.door;
            assert(zero_distance == same_place);
            if (!same_place) {
                assert(blockrc != point.blockrc || door != point.door);
                const auto d1 = parent_door(blockrc, door, N, BS);
                const auto d2 = parent_door(point.blockrc, point.door, N, BS);
                parent_block.add(d1, d2, front_steps);
            }
        }
        // Update neighbors.
        auto neighbors_in_block =
            blocks[point.blockrc.r][point.blockrc.c].get_routes_from(point.door);
        const auto add_or_update = [&](Point nbpoint, i64 nib_steps) {
            const auto total_nib_steps = front_steps + nib_steps;
            auto itb = tentative_to_steps.try_emplace(nbpoint, total_nib_steps);
            if (itb.second) {
                // Inserted now.
                auto itb2 = steps_to_tentative[total_nib_steps].insert(nbpoint);
                assert(itb2.second);
            } else {
                // Already there.
                if (total_nib_steps < itb.first->second) {
                    // Need to update.
                    auto old_steps = itb.first->second;
                    itb.first->second = total_nib_steps;
                    auto erase_count = steps_to_tentative[old_steps].erase(nbpoint);
                    assert(erase_count == 1);
                    auto ctb = steps_to_tentative[total_nib_steps].insert(nbpoint);
                    assert(ctb.second);
                }
            }
        };
        for (auto& nib : neighbors_in_block) {
            auto nbpoint = Point{point.blockrc, nib.to};
            if (visited.contains(nbpoint)) {
                continue;
            }
            add_or_update(nbpoint, nib.steps);
        }
        // Also `point` can have a neighbor in another block
        RC nbrc = point.blockrc;
        Door nbdoor = point.door;
        switch (point.door.side) {
            case Side::left:
                --nbrc.c;
                nbdoor.side = Side::right;
                break;
            case Side::right:
                ++nbrc.c;
                nbdoor.side = Side::left;
                break;
            case Side::top:
                --nbrc.r;
                nbdoor.side = Side::bottom;
                break;
            case Side::bottom:
                ++nbrc.r;
                nbdoor.side = Side::top;
                break;
        }
        if (0 <= nbrc.r && nbrc.r < N && 0 <= nbrc.c && nbrc.c < N) {
            auto& nbblock = blocks[nbrc.r][nbrc.c];
            auto nit = nbblock.doors_on_side.find(nbdoor.side);
            if (nit != nbblock.doors_on_side.end() && nit->second.contains(nbdoor.d)) {
                const auto nbpoint = Point{nbrc, nbdoor};
                if (visited.contains(nbpoint)) {
                    continue;
                }
                add_or_update(nbpoint, 1);
            }
        }
    }
    assert(tentative_to_steps.empty());
}

struct BlockKey
{
    char letter;
    int expansions;
    auto operator<=>(const BlockKey&) const = default;
};

map<BlockKey, Block> block_cache;

const Block& get_block(char letter, int expansions, const map<char, Room>& rooms, i64 N)
{
    println("get_block(letter: {}, expansions: {}, N = {})", letter, expansions, N);

    auto block_key = BlockKey{letter, expansions};
    auto it = block_cache.find(block_key);
    if (it != block_cache.end()) {
        return it->second;
    }

    if (expansions == 0) {
        println("make_block(letter: {}, expansions: {}, N = {})", letter, expansions, N);

        auto block = do_room_0(rooms.at(letter), N);
        auto itb = block_cache.emplace(BlockKey{letter, expansions}, MOVE(block));
        return itb.first->second;
    }

    println("make_block(letter: {}, expansions: {}, N = {})", letter, expansions, N);

    vector<vector<Block>> blocks;
    blocks.reserve(N);
    optional<i64> BS;
    const auto& gr = rooms.at(letter).gr;
    for (i64 r = 0; r < N; ++r) {
        auto& row = blocks.emplace_back();
        row.reserve(N);
        for (i64 c = 0; c < N; ++c) {
            const auto this_letter = gr[r][c];
            row.emplace_back(get_block(this_letter, expansions - 1, rooms, N));
            if (BS) {
                assert(row.back().size == *BS);
            } else {
                BS = row.back().size;
            }
        }
    }
    struct BlockDoor
    {
        RC blockrc;
        Door door;
    };
    map<Side, vector<BlockDoor>> doors_on_side;
    for (i64 i = 0; i < N; ++i) {
        Side side = Side::top;
        for (auto& d : blocks[0][i].doors_on_side[side]) {
            doors_on_side[side].emplace_back(RC{0, i}, Door{side, d});
        }
        side = Side::bottom;
        for (auto& d : blocks[N - 1][i].doors_on_side[side]) {
            doors_on_side[side].emplace_back(RC{N - 1, i}, Door{side, d});
        }
        side = Side::left;
        for (auto& d : blocks[i][0].doors_on_side[side]) {
            doors_on_side[side].emplace_back(RC{i, 0}, Door{side, d});
        }
        side = Side::right;
        for (auto& d : blocks[i][N - 1].doors_on_side[side]) {
            doors_on_side[side].emplace_back(RC{i, N - 1}, Door{side, d});
        }
    }
    Block parent_block(N * *BS);

    for (auto& [k, v] : doors_on_side) {
        for (auto& b : v) {
            flood_from(blocks, b.blockrc, b.door, N, parent_block);
        }
    }

    ra::sort(parent_block.routes);
    vector<Route> singled_routes;
    for (auto& r : parent_block.routes) {
        if (singled_routes.empty()) {
            singled_routes.emplace_back(r);
        } else {
            auto& sb = singled_routes.back();
            if (sb.from == r.from && sb.to == r.to) {
                assert(sb.steps == r.steps);
                continue;
            } else {
                singled_routes.emplace_back(r);
            }
        }
    }
    parent_block.routes = MOVE(singled_routes);

    auto itb = block_cache.emplace(block_key, MOVE(parent_block));
    assert(itb.second);
    return itb.first->second;
}

i64 get_shortest_from_left_to_right(char letter,
                                    int expansions,
                                    const map<char, Room>& rooms,
                                    size_t N)
{
    Block b = get_block(letter, expansions, rooms, N);
    i64 best = INT64_MAX;
    for (auto& r : b.routes) {
        if (r.from.side == Side::left && r.to.side == Side::right) {
            best = std::min(best, r.steps);
        }
    }
    return best;
}

void p1()
{
    const auto input = ReadFileByLines(INPUT_DIR "/12.txt");
    map<char, Room> rooms;
    optional<size_t> N;
    for (size_t i = 0; i < input.size(); ++i) {
        auto l = input[i];
        l = string(Trim(l));
        if (l.empty()) {
            continue;
        }
        auto pq = l.find('"');
        assert(pq != string::npos);
        UNUSED char letter = l[pq + 1];

        l = string(Trim(input.at(++i)));
        assert(l.empty());

        ++i;

        Grid gr, gm;
        for (size_t j = 0; !N || j < *N; ++j) {
            l = string(Trim(input.at(i++)));
            if (N) {
                assert(l.size() == *N);
            } else {
                N = l.size();
            }
            gr.emplace_back(l);
        }

        l = string(Trim(input.at(i++)));
        assert(l.empty());

        for (size_t j = 0; j < *N; ++j) {
            l = string(Trim(input.at(i++)));
            assert(l.size() == *N);
            gm.emplace_back(l);
        }

        rooms[letter] = Room{gr, gm};
    }

    const int expansions = 9;
    const auto sh = get_shortest_from_left_to_right('T', expansions, rooms, i64(*N));
    const auto& B = get_block('T', expansions, rooms, i64(*N));
    println("Block size: {} = {}^{}", B.size, *N, log(B.size) / log(*N));
    println("p1: {}", sh);
    auto routes = B.routes;
    ra::sort(routes, [](const Route& a, const Route& b) { return a.steps < b.steps; });
    for (auto& r : routes) {
        println("- {}: {} -> {}", r.steps, to_string(r.from), to_string(r.to));
    }
    NOP;
}

int main()
{
    p1();
    return EXIT_SUCCESS;
}
