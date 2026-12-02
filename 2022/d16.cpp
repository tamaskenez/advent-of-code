#include "util.h"

namespace {
string_view filename = "16.txt";
}  // namespace

struct LeadTo {
    int rate;
    vector<string> vs;
    map<string, int> distances_to;
};

struct WTBResult {
    int minutes_spent = 0;
    int total_rate_after_minutes = 0;
    int total_gain_in_minutes_spent = 0;
    int total_gain_in_minutes(int total_minutes) const {
        assert(total_minutes >= minutes_spent);
        return total_gain_in_minutes_spent
             + (total_minutes - minutes_spent) * total_rate_after_minutes;
    }
};

struct K1 {
    string start_pos;
    std::set<string> closed_valves;
    bool operator<(const K1& y) const {
        if (start_pos < y.start_pos) {
            return true;
        }
        if (start_pos > y.start_pos) {
            return false;
        }
        return closed_valves < y.closed_valves;
    }
};

struct Task {
    string dest;
    int left;
    auto operator<=>(const Task&) const = default;
};

struct K2 {
    AS2 starts;
    array<optional<Task>, 2> tasks;
    std::set<string> closed_valves;
    auto operator<=>(const K2& y) const = default;
};

using Valves = std::map<string, LeadTo>;

struct AStarPoint {
    int minutes_left;
    AS2 starts;
    array<optional<Task>, 2> tasks;
    std::set<string> closed_valves;
    int realizedGainUntilEnd=0;
    int maxTotalGainUntilEnd(const Valves&valves)const{
        int r =realizedGainUntilEnd;
        for(auto cv:closed_valves){
            r += valves.at(cv).rate * minutes_left;
        }
        return r;
    }
    void switch_actors(){
        std::swap(starts[0],starts[1]);
        std::swap(tasks[0], tasks[1]);
        
    }
};


void d16_2B() {
    auto lines = ReadFileByLines(filename);
    Valves valves;
    std::set<string> closed_valves;
    for (auto& l : lines) {
        auto words = Split(l, " ,");
        auto source = words.at(1);
        auto rateword = Split(words[4], ";=");
        int rate = std::stoi(string(rateword[1]));
        if (rate > 0) {
            closed_valves.insert(string(source));
        }
        auto lt = LeadTo{.rate = rate};
        for (int i = int(words.size() - 1); i >= 0; --i) {
            if (words[i] == "valve" || words[i] == "valves") {
                for (++i; i < int(words.size()); ++i) {
                    lt.vs.push_back(string(words[i]));
                }
                break;
            }
        }
        valves[string(source)] = MOVE(lt);
    }

    std::multimap<int,AStarPoint> MS;
    constexpr int total_minutes = 26;


    
    auto p0 = AStarPoint {
        .minutes_left = total_minutes,
        .starts = AS2{"AA","AA"},
        .closed_valves = closed_valves,
    };
    
    MS.emplace(p0.maxTotalGainUntilEnd(valves), p0);

    vector<AStarPoint> front;
    while(!MS.empty()){
        int front_key = std::prev(MS.end())->first;
        auto er = MS.equal_range(front_key);
        front.clear();
        for(auto it = er.first; it != er.second; ++it){
            front.emplace_back(MOVE(it->second));
        }
        MS.erase(er.first, er.second);
        for(auto fi:front){
            assert(!(tasks[0]&&tasks[1])); // both can't have task
            if(fi.tasks[0]&&!fi.tasks[0]){
                fi.switch_actors();
            }
            //Always [0] is empty.
            bool found_task_for_empty_actor = false;
            for(auto&cv:fi.closed_valves){
                if (fi.tasks[1] && fi.tasks[1]->dest == cv) {
                    continue;
                }
                auto distance = valves.at(fi.starts[0]).distances_to.at(cv);
                if (fi.minutes_left <= distance + 1) {
                    continue;
                }
                found_task_for_empty_actor = true;
                int this_actor_opens_in = distance + 1;
                if(!fi.tasks[1]) {
                    for(auto&cw:fi.closed_valves){
                    }
                }
            }
        }
    }
}


using BestsAtMinutesSpent = std::map<K1, WTBResult>;
using BestsAtMinutesSpent2 = std::map<K2, WTBResult>;

std::map<int, BestsAtMinutesSpent> M1;
std::map<int, BestsAtMinutesSpent2> M2;

WTBResult whats_the_best(int max_minutes_left,
                         const string& start_pos,
                         const std::map<string, LeadTo>& valves,
                         const std::set<string> closed_valves) {
    auto it_m1 = M1.upper_bound(max_minutes_left);
    if (it_m1 != M1.begin()) {
        --it_m1;
        assert(it_m1->first <= max_minutes_left);
        auto& m1 = it_m1->second;
        auto it2 = m1.find(K1{start_pos, closed_valves});
        if (it2 != m1.end()) {
            WTBResult& result = it2->second;
            return result;
        }
    }

    WTBResult result;
    for (auto& closed_valve : closed_valves) {
        auto distance = valves.at(start_pos).distances_to.at(closed_valve);
        if (max_minutes_left <= distance + 1) {
            continue;
        }
        auto closed_valve_rate = valves.at(closed_valve).rate;
        auto closed_valves2 = closed_valves;
        closed_valves2.erase(closed_valve);
        int max_minutes_for_tr = max_minutes_left - distance - 1;
        auto tr = whats_the_best(max_minutes_for_tr, closed_valve, valves, closed_valves2);
        assert(tr.minutes_spent <= max_minutes_for_tr);
        tr.total_gain_in_minutes_spent += tr.minutes_spent * closed_valve_rate;
        tr.minutes_spent += distance + 1;
        tr.total_rate_after_minutes += closed_valve_rate;
        if (result.total_gain_in_minutes(max_minutes_left)
            < tr.total_gain_in_minutes(max_minutes_left)) {
            result = MOVE(tr);
        }
    }
    assert(result.minutes_spent <= max_minutes_left);

    auto& m1 = M1[result.minutes_spent];
    m1[K1{start_pos, closed_valves}] = result;

    return result;
}

WTBResult whats_the_best2(int max_minutes_left,
                          const AS2& starts,
                          const std::array<optional<Task>, 2>& tasks,
                          const std::map<string, LeadTo>& valves,
                          const std::set<string> closed_valves) {
    auto it_m2 = M2.upper_bound(max_minutes_left);
    if (it_m2 != M2.begin()) {
        --it_m2;
        assert(it_m2->first <= max_minutes_left);
        auto& m2 = it_m2->second;
        auto it2 = m2.find(K2{starts, tasks, closed_valves});
        if (it2 != m2.end()) {
            WTBResult& result = it2->second;
            return result;
        }
        it2 = m2.find(K2{AS2{starts[1], starts[0]},
                         array<optional<Task>, 2>{tasks[1], tasks[0]},
                         closed_valves});
        if (it2 != m2.end()) {
            WTBResult& result = it2->second;
            return result;
        }
    }

    WTBResult result;

    assert(!tasks[0] || !tasks[1]);

    for (int a : {0, 1}) {
        if (tasks[a]) {
            continue;
        }
        bool found_task_for_empty_actor = false;
        for (auto& closed_valve : closed_valves) {
            if (tasks[1 - a] && tasks[1 - a]->dest == closed_valve) {
                continue;
            }
            auto distance = valves.at(starts[a]).distances_to.at(closed_valve);
            if (max_minutes_left <= distance + 1) {
                continue;
            }
            found_task_for_empty_actor = true;
            auto closed_valve_rate = valves.at(closed_valve).rate;

            auto new_starts = starts;
            auto new_tasks = tasks;

            int this_actor_opens_in = distance + 1;
            if (!tasks[1 - a]) {
                new_tasks[a] = Task{closed_valve, this_actor_opens_in};
                auto tr =
                    whats_the_best2(max_minutes_left, new_starts, new_tasks, valves, closed_valves);
                if (result.total_gain_in_minutes(max_minutes_left)
                    < tr.total_gain_in_minutes(max_minutes_left)) {
                    result = MOVE(tr);
                }
            } else {
                assert(tasks[1 - a]);
                int other_actor_opens_in = tasks[1 - a].value().left;
                if (this_actor_opens_in < other_actor_opens_in) {
                    int max_minutes_for_tr = max_minutes_left - this_actor_opens_in;
                    new_starts[a] = closed_valve;
                    new_tasks[a].reset();
                    new_tasks[1 - a].value().left -= this_actor_opens_in;
                    auto closed_valves2 = closed_valves;
                    CHECK(closed_valves2.erase(closed_valve) != 0);
                    auto tr = whats_the_best2(
                        max_minutes_for_tr, new_starts, new_tasks, valves, closed_valves2);
                    tr.total_gain_in_minutes_spent += tr.minutes_spent * closed_valve_rate;
                    tr.minutes_spent += this_actor_opens_in;
                    tr.total_rate_after_minutes += closed_valve_rate;
                    if (result.total_gain_in_minutes(max_minutes_left)
                        < tr.total_gain_in_minutes(max_minutes_left)) {
                        result = MOVE(tr);
                    }
                } else if (this_actor_opens_in > other_actor_opens_in) {
                    int max_minutes_for_tr = max_minutes_left - other_actor_opens_in;
                    new_tasks[a] = Task{closed_valve, this_actor_opens_in - other_actor_opens_in};
                    new_starts[1 - a] = tasks[1 - a].value().dest;
                    new_tasks[1 - a].reset();
                    auto closed_valves2 = closed_valves;
                    CHECK(closed_valves2.erase(tasks[1 - a].value().dest) != 0);
                    auto tr = whats_the_best2(
                        max_minutes_for_tr, new_starts, new_tasks, valves, closed_valves2);
                    int other_rate = valves.at(tasks[1 - a].value().dest).rate;
                    tr.total_gain_in_minutes_spent += tr.minutes_spent * other_rate;
                    tr.minutes_spent += other_actor_opens_in;
                    tr.total_rate_after_minutes += other_rate;
                    if (result.total_gain_in_minutes(max_minutes_left)
                        < tr.total_gain_in_minutes(max_minutes_left)) {
                        result = MOVE(tr);
                    }
                } else {
                    assert(this_actor_opens_in == other_actor_opens_in);
                    assert(this_actor_opens_in != 0);
                    int max_minutes_for_tr = max_minutes_left - other_actor_opens_in;
                    new_starts[a] = closed_valve;
                    new_tasks[a].reset();
                    new_starts[1 - a] = tasks[1 - a].value().dest;
                    new_tasks[1 - a].reset();
                    auto closed_valves2 = closed_valves;
                    CHECK(closed_valves2.erase(closed_valve) != 0);
                    CHECK(closed_valves2.erase(tasks[1 - a].value().dest) != 0);
                    auto tr = whats_the_best2(
                        max_minutes_for_tr, new_starts, new_tasks, valves, closed_valves2);
                    int other_rate = valves.at(tasks[1 - a].value().dest).rate;
                    int the_two_rates = closed_valve_rate + other_rate;
                    tr.total_gain_in_minutes_spent += tr.minutes_spent * the_two_rates;
                    tr.minutes_spent += this_actor_opens_in;
                    tr.total_rate_after_minutes += the_two_rates;
                    if (result.total_gain_in_minutes(max_minutes_left)
                        < tr.total_gain_in_minutes(max_minutes_left)) {
                        result = MOVE(tr);
                    }
                }
            }
        }
        if (!found_task_for_empty_actor && tasks[1 - a]) {
            auto result2 =
                WTBResult{.minutes_spent = tasks[1 - a].value().left,
                          .total_rate_after_minutes = valves.at(tasks[1 - a].value().dest).rate,
                          .total_gain_in_minutes_spent = 0};
            if (result.total_gain_in_minutes(max_minutes_left)
                < result2.total_gain_in_minutes(max_minutes_left)) {
                result = MOVE(result2);
            }
        }
    }
    assert(result.minutes_spent <= max_minutes_left);

    auto& m2 = M2[result.minutes_spent];
    m2[K2{starts, tasks, closed_valves}] = result;

    return result;
}

std::map<string, int> get_distance_from_pos(const std::map<string, LeadTo>& valves,
                                            const string& pos) {
    std::set<string> front = {pos};
    std::map<string, int> distance_from_pos = {{pos, 0}};

    while (!front.empty()) {
        std::set<string> next_front;

        for (auto& src_in_front : front) {
            for (auto& dst : valves.at(src_in_front).vs) {
                if (distance_from_pos.contains(dst)) {
                    continue;
                }
                next_front.insert(dst);
            }
            for (auto& nf : next_front) {
                auto d = distance_from_pos[src_in_front] + 1;
                if (!distance_from_pos.contains(nf) || distance_from_pos[nf] > d) {
                    distance_from_pos[nf] = d;
                }
            }
        }
        front = MOVE(next_front);
    }
    return distance_from_pos;
}

void d16_1();
void d16_2();

void d16() {
    // d16_1();
    d16_2();
}

void d16_1() {
    auto lines = ReadFileByLines(filename);
    std::map<string, LeadTo> valves;
    std::set<string> closed_valves;
    for (auto& l : lines) {
        auto words = Split(l, " ,");
        UNUSED auto source = words.at(1);
        auto rateword = Split(words[4], ";=");
        int rate = std::stoi(string(rateword[1]));
        if (rate > 0) {
            closed_valves.insert(string(source));
        }
        auto lt = LeadTo{.rate = rate};
        for (int i = int(words.size() - 1); i >= 0; --i) {
            if (words[i] == "valve" || words[i] == "valves") {
                for (++i; i < int(words.size()); ++i) {
                    lt.vs.push_back(string(words[i]));
                }
                break;
            }
        }
        valves[string(source)] = MOVE(lt);
    }

    for (auto& [k, v] : valves) {
        if (v.rate > 0 || k == "AA") {
            v.distances_to = get_distance_from_pos(valves, k);
        }
    }

    {
        auto result = whats_the_best(30, "AA", valves, closed_valves);
        auto r = result.total_gain_in_minutes(30);
        println("P1: {}", r);
    }
}

void d16_2() {
    auto lines = ReadFileByLines(filename);
    std::map<string, LeadTo> valves;
    std::set<string> closed_valves;
    for (auto& l : lines) {
        auto words = Split(l, " ,");
        auto source = words.at(1);
        auto rateword = Split(words[4], ";=");
        int rate = std::stoi(string(rateword[1]));
        if (rate > 0) {
            closed_valves.insert(string(source));
        }
        auto lt = LeadTo{.rate = rate};
        for (int i = int(words.size() - 1); i >= 0; --i) {
            if (words[i] == "valve" || words[i] == "valves") {
                for (++i; i < int(words.size()); ++i) {
                    lt.vs.push_back(string(words[i]));
                }
                break;
            }
        }
        valves[string(source)] = MOVE(lt);
    }

    for (auto& [k, v] : valves) {
        //        if (v.rate > 0 || k == "AA") {
        v.distances_to = get_distance_from_pos(valves, k);
        //      }
    }

    {
        constexpr int total_minutes = 26;
        int total_rate_before_minutes = 0;
        // for(string s: {}){
        //     total_rate_before_minutes += valves.at(s).rate;
        //     closed_valves.erase(s);
        // }

        const array<optional<Task>, 2> two_no_tasks;
        auto result =
            whats_the_best2(total_minutes, AS2{"AA", "AA"}, two_no_tasks, valves, closed_valves);
        result.total_rate_after_minutes += total_rate_before_minutes;
        auto r = result.total_gain_in_minutes(total_minutes)
               + total_rate_before_minutes * result.minutes_spent;
        println("P2: {}", r);
        NOP;
        // < 6030
    }
}
