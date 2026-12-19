#include "../common/util.h"

int main()
{
    auto vs = ReadFileByLines(INPUT_DIR "/01.txt");
    map<int, int> occurrences;
    for (auto& v : vs) {
        occurrences[stoi(v)]++;
    }
    vector<pair<int, int>> ws;
    for (auto [k, v] : occurrences) {
        ws.emplace_back(-v, k);
    }
    ra::sort(ws);
    println("{}", ws[0].second * ws[1].second * ws[2].second);
    const auto s = ws.size();
    println("{}", ws[s - 1].second * ws[s - 2].second * ws[s - 3].second);
    NOP;
}