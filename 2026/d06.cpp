#include "../common/util.h"

void p1()
{
    const auto input = ReadFileByLines(INPUT_DIR "/06.txt");
    map<int, vector<int>> M;
    for (auto l : input) {
        const auto ws = Split(l, "-,");
        vector<int> nls;
        const auto n0 = FindReadInt(ws[0]);
        for (size_t i = 1; i < ws.size(); ++i) {
            const auto ni = FindReadInt(ws[i]);
            M[n0].push_back(ni);
            M[ni].push_back(n0);
        }
    }
    vector<int> corners, edges, inners;
    for (auto& [k, v] : M) {
        switch (v.size()) {
            case 2:
                corners.push_back(k);
                break;
            case 3:
                edges.push_back(k);
                break;
            case 4:
                inners.push_back(k);
                break;
            default:
                assert(false);
        }
    }
    assert(corners.size() == 4);
    assert(edges.size() % 4 == 0);
    const auto N = edges.size() / 4 + 2;
    assert(inners.size() == N * N - 4 * (N - 1));
    vector<vector<int>> G = vector(N, vector(N, -1));
    G[0][0] = corners[0];
    G[0][1] = M[corners[0]][0];
    for (size_t i = 2; i < N; ++i) {
        auto prev = G[0][i - 1];
        auto& v = M[prev];
        assert(v.size() == 3);
        // We need its non-inner neighbor that is not G[0][i-2]
        optional<int> next;
        for (auto vi : v) {
            if (vi != G[0][i - 2] && M[vi].size() < 4) {
                next = vi;
                break;
            }
        }
        assert(next);
        G[0][i] = *next;
    }
    const auto neighbor_of_but_not = [&](int a, std::initializer_list<int> bs) -> int {
        auto& v = M[a];
        assert(v.size() == bs.size() + 1);
        for (auto c : v) {
            auto it = std::find(bs.begin(), bs.end(), c);
            if (it == bs.end()) {
                return c;
            }
        }
        assert(false);
    };
    for (size_t r = 1; r < N; ++r) {
        int n0;
        if (r == 1) {
            G[r][0] = neighbor_of_but_not(G[0][0], {G[0][1]});
            for (size_t c = 1; c + 1 < N; ++c) {
                G[r][c] = neighbor_of_but_not(G[r - 1][c], {G[r - 1][c - 1], G[r - 1][c + 1]});
            }
            G[r][N - 1] = neighbor_of_but_not(G[r - 1][N - 1], {G[r - 1][N - 2]});
        } else {
            G[r][0] = neighbor_of_but_not(G[r - 1][0], {G[r - 2][0], G[r - 1][1]});
            for (size_t c = 1; c + 1 < N; ++c) {
                G[r][c] = neighbor_of_but_not(G[r - 1][c],
                                              {G[r - 1][c - 1], G[r - 1][c + 1], G[r - 2][c]});
            }
            G[r][N - 1] = neighbor_of_but_not(G[r - 1][N - 1], {G[r - 1][N - 2], G[r - 2][N - 1]});
        }
    }
    println("{}", G[N / 2][N / 2]);

    const auto id1_r = 47;
    const auto id1_c = 30;
    using AZ2 = std::array<size_t, 2>;
    std::map<int, AZ2> rcs;
    for (size_t r = 0; r < N; ++r) {
        for (size_t c = 0; c < N; ++c) {
            auto id = G[r][c];
            if (id == 1 || id == 2 || id == 3 || id == 2026) {
                rcs[id] = AZ2{r, c};
            }
        }
    }
    auto [r1, c1] = rcs[1];
    for (auto [k, v] : rcs) {
        const auto a = v[0] - r1;
        const auto b = v[1] - c1;
        println("{}: {} {}", k, b + id1_r, -a + id1_c);
    }
}

int main()
{
    p1();
    return 0;
}
