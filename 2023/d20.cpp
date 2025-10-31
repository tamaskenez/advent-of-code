#include "util.h"

namespace {
const string_view filename = "20.txt";

struct Sending {
    string source;
    char signal;
    string target;
};

char invert(char c) {
    switch (c) {
        case '0':
            return '1';
        case '1':
            return '0';
        default:
            assert(false);
            throw std::runtime_error("");
            return ' ';
    }
}

struct BitAndCount {
    char b;
    size_t c;
};

using BitSequence = vector<BitAndCount>;

struct BitHistory {
    struct Period {
        BitSequence seq;
        int count = 0;
        int64_t length = 0;
        void updateLength() {
            length = 0;
            for (auto& s : seq) {
                length += s.c;
            }
        }
        char nextBitToMatch() {
            assert(nextSeqIdxToMatch < ~seq);
            auto& s = seq[nextSeqIdxToMatch];
            assert(nextBitIdxToMatch < s.c);
            if (++nextBitIdxToMatch == s.c) {
                nextBitIdxToMatch = 0;
                ++nextSeqIdxToMatch;
            }
            return s.b;
        }
        size_t nextSeqIdxToMatch = 0;
        size_t nextBitIdxToMatch = 0;
    } period;
    BitSequence historySinceLastPeriod;
    void update(char c) {
        if (historySinceLastPeriod.empty() || historySinceLastPeriod.back().b != c) {
            historySinceLastPeriod.push_back(BitAndCount{c, 1});
        } else {
            ++historySinceLastPeriod.back().c;
        }
        if (period.count == 0) {
            period.seq = std::move(historySinceLastPeriod);
            historySinceLastPeriod.clear();
            period.count = 1;
            period.updateLength();
            period.nextBitIdxToMatch = 0;
            period.nextSeqIdxToMatch = 0;
            return;
        }
        if (period.nextBitToMatch() == c) {
            if (period.nextSeqIdxToMatch == ~period.seq) {
                period.nextBitIdxToMatch = 0;
                period.nextSeqIdxToMatch = 0;
                period.count++;
                historySinceLastPeriod.clear();
            }
        } else {
            BitSequence bs;
            for (int i = 0; i < period.count; ++i) {
                bs.insert(bs.end(), BE(period.seq));
            }
            bs.insert(bs.end(), BE(historySinceLastPeriod));
            historySinceLastPeriod.clear();
            period.seq = std::move(bs);
            period.count = 1;
            period.updateLength();
            period.nextBitIdxToMatch = 0;
            period.nextSeqIdxToMatch = 0;
        }
    }
};

struct Module {
    string name;
    char type;
    vector<string> targets;
    size_t stateIdx = SIZE_T_MAX;
    map<string, size_t> inputs;
    Module(string_view designator, const vector<string_view>& targetsArg) {
        assert(~designator >= 2);
        type = designator[0];
        name = string(designator.substr(1));
        for (auto t : targetsArg) {
            targets.push_back(string(t));
        }
    }
    void addInput(string_view input) {
        inputs.insert(make_pair(string(input), ~inputs));
    }
    void establishState(string& state, map<string, size_t>& outputStateIdx) {
        switch (type) {
            case '%':
                stateIdx = ~state;
                state += '0';
                break;
            case '&':
                for (auto& [k, v] : inputs) {
                    auto itb = outputStateIdx.insert(make_pair(k, ~state));
                    if (itb.second) {
                        state += '0';
                    }
                    v = itb.first->second;
                }
                break;
            default:
                assert(false);
        }
    }
    void receive(string_view source, char signal, string& state, vector<Sending>& newSendings) {
        switch (type) {
            case '%':
                switch (signal) {
                    case '0':
                        state[stateIdx] = invert(state[stateIdx]);
                        for (auto& t : targets) {
                            newSendings.push_back(Sending{name, state[stateIdx], t});
                        }
                        break;
                    case '1':
                        break;
                    default:
                        assert(false);
                }
                break;
            case '&': {
                auto inputIdx = inputs.at(string(source));
                state[inputIdx] = signal;
                char sendSignal = '1';
                if (signal == '1') {
                    bool allHigh = true;
                    for (auto& [k, v] : inputs) {
                        if (state[v] == '0') {
                            allHigh = false;
                            break;
                        }
                    }
                    if (allHigh) {
                        sendSignal = '0';
                    }
                }
                for (auto& t : targets) {
                    newSendings.push_back(Sending{name, sendSignal, t});
                }
            } break;
            default:
                assert(false);
        }
    }
};

}  // namespace

void d20() {
    printf("p2:%lld\n", 3761LL * 3889LL * 3943LL * 3821LL);
    auto lines = ReadFileByLines(filename);
    vector<string> inputs;
    string state;
    map<string, Module> modules;
    map<string, size_t> outputStateIdx;
    for (auto& l : lines) {
        auto lr = Split(l, "->");
        assert(~lr == 2);
        auto lhs = Trim(lr[0]);
        auto rhs = Trim(lr[1]);
        auto targets = Split(rhs, ", ");
        if (lhs == "broadcaster") {
            assert(inputs.empty());
            for (auto t : targets) {
                inputs.push_back(string(t));
            }
        } else {
            auto m = Module(lhs, targets);
            modules.emplace(m.name, m);
        }
    }
    for (auto& i : inputs) {
        modules.at(i).addInput("broadcaster");
    }
    for (auto& [k, v] : modules) {
        for (auto& t : v.targets) {
            if (modules.contains(t)) {
                modules.at(t).addInput(k);
            }
        }
    }
    for (auto& [k, v] : modules) {
        v.establishState(state, outputStateIdx);
    }

    map<char, size_t> stat;
    // state0=state;
    const int N = 1000;
    optional<int> firstrx;
    int cycles = 0;
    vector<BitHistory> bh(~state);
    for (;; ++cycles) {
        ++stat['0'];
        vector<Sending> sendings;
        for (auto& i : inputs) {
            sendings.push_back(Sending{"broadcaster", '0', i});
        }
        for (;;) {
            vector<Sending> newSendings;
            for (auto& s : sendings) {
                stat[s.signal]++;
                if (modules.contains(s.target)) {
                    modules.at(s.target).receive(s.source, s.signal, state, newSendings);
                } else {
                    assert(s.target == "rx");
                    if (s.signal == '0' && !firstrx) {
                        firstrx = cycles + 1;
                        printf("p2 %d\n", *firstrx);
                    }
                }
            }
            if (newSendings.empty()) {
                break;
            }
            sendings = std::move(newSendings);
        }
        if (cycles == N) {
            printf("p1 %lu\n", stat['0'] * stat['1']);
        }
        for (auto& [k, v] : outputStateIdx) {
            bh[v].update(state[v]);
            if (bh[v].period.count >= 2 && cycles % 1000 == 0) {
                printf("%s: %lld\n", k.c_str(), bh[v].period.length);
            }
        }
        if (cycles % 1000 == 0) {
            printf("\n");
        }
        // printf("%s\n", state.c_str());
    }
}

// 3:30
