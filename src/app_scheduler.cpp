// src/app_scheduler.cpp
// Compile: g++ -O2 -std=c++17 src/app_scheduler.cpp -o app_scheduler
// Run:     ./app_scheduler
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Event {
    std::string id;
    int64_t start;
    int64_t finish;
    int64_t duration;
    int64_t speakers;
    int64_t weight;
};

struct Result {
    int count = 0;
    int64_t total_weight = 0;
};

// Simple CSV splitter handling quoted commas (for title/room/track)
std::vector<std::string> parse_csv_line(const std::string& line) {
    std::vector<std::string> cols;
    std::string cur;
    bool in_quotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == '"') {
            if (in_quotes && i + 1 < line.size() && line[i + 1] == '"') {
                cur.push_back('"');
                ++i;
            } else {
                in_quotes = !in_quotes;
            }
        } else if (ch == ',' && !in_quotes) {
            cols.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(ch);
        }
    }
    cols.push_back(cur);
    return cols;
}

static inline bool overlaps(const Event& a, const Event& b) {
    return a.start < b.finish && b.start < a.finish;
}

// Greedy by custom ordering (no preemption)
template <typename Comp>
Result greedy_non_preemptive(std::vector<Event> evs, Comp comp) {
    std::sort(evs.begin(), evs.end(), comp);
    std::vector<Event> chosen;
    int64_t total_w = 0;
    for (const auto& e : evs) {
        bool ok = true;
        for (const auto& c : chosen) {
            if (overlaps(e, c)) { ok = false; break; }
        }
        if (ok) {
            chosen.push_back(e);
            total_w += e.weight;
        }
    }
    return {static_cast<int>(chosen.size()), total_w};
}

// Erlebach-Spieksma GREEDY_{0.5} (with preemption)
Result greedy_alpha_half(std::vector<Event> evs) {
    std::sort(evs.begin(), evs.end(), [](const Event& a, const Event& b) {
        if (a.finish != b.finish) return a.finish < b.finish;
        return a.start < b.start;
    });
    std::vector<Event> accepted;
    for (const auto& cur : evs) {
        int64_t conflict_w = 0;
        std::vector<char> rm(accepted.size(), 0);
        for (size_t i = 0; i < accepted.size(); ++i) {
            if (overlaps(accepted[i], cur)) {
                rm[i] = 1;
                conflict_w += accepted[i].weight;
            }
        }
        if (conflict_w * 2 <= cur.weight) {
            std::vector<Event> next;
            for (size_t i = 0; i < accepted.size(); ++i)
                if (!rm[i]) next.push_back(accepted[i]);
            next.push_back(cur);
            accepted.swap(next);
        }
    }
    int64_t total_w = 0;
    for (const auto& e : accepted) total_w += e.weight;
    return {static_cast<int>(accepted.size()), total_w};
}

// Exact Weighted Interval Scheduling DP O(n log n) + traceback
Result weighted_dp(std::vector<Event> evs) {
    if (evs.empty()) return {0, 0};
    std::sort(evs.begin(), evs.end(), [](const Event& a, const Event& b) {
        return a.finish < b.finish;
    });
    int n = static_cast<int>(evs.size());
    std::vector<int64_t> ends(n);
    for (int i = 0; i < n; ++i) ends[i] = evs[i].finish;

    std::vector<int64_t> dp(n + 1, 0);
    std::vector<int> prev(n + 1, 0);
    std::vector<char> take(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        int p = static_cast<int>(
            std::upper_bound(ends.begin(), ends.begin() + (i - 1), evs[i - 1].start) - ends.begin()
        );
        prev[i] = p;
        int64_t cand = evs[i - 1].weight + dp[p];
        if (cand > dp[i - 1]) {
            dp[i] = cand;
            take[i] = 1;
        } else {
            dp[i] = dp[i - 1];
        }
    }
    // Traceback count
    int cnt = 0, i = n;
    while (i > 0) {
        if (take[i]) { ++cnt; i = prev[i]; }
        else { --i; }
    }
    return {cnt, dp[n]};
}

void run_scenario(const std::string& name, std::vector<Event> evs, std::ofstream& csv) {
    auto r_eft = greedy_non_preemptive(evs, [](const Event& a, const Event& b) {
        if (a.finish != b.finish) return a.finish < b.finish;
        return a.weight > b.weight;
    });
    auto r_maxw = greedy_non_preemptive(evs, [](const Event& a, const Event& b) {
        if (a.weight != b.weight) return a.weight > b.weight;
        return a.finish < b.finish;
    });
    auto r_dens = greedy_non_preemptive(evs, [](const Event& a, const Event& b) {
        // Cross-multiply to avoid float issues: a.w/a.dur > b.w/b.dur
        __int128 lhs = static_cast<__int128>(a.weight) * b.duration;
        __int128 rhs = static_cast<__int128>(b.weight) * a.duration;
        if (lhs != rhs) return lhs > rhs;
        return a.finish < b.finish;
    });
    auto r_g05 = greedy_alpha_half(evs);
    auto r_dp = weighted_dp(evs);

    auto print_row = [&](const std::string& algo, const Result& r) {
        double gap = (r.total_weight > 0)
            ? static_cast<double>(r_dp.total_weight) / r.total_weight - 1.0 : 0.0;
        std::cout << std::left << std::setw(22) << algo
                  << " | count=" << std::setw(4) << r.count
                  << " | total_w=" << std::setw(6) << r.total_weight
                  << " | gap=" << std::fixed << std::setprecision(4) << gap << "\n";
        csv << name << "," << algo << "," << r.count << "," << r.total_weight << ","
            << std::fixed << std::setprecision(6) << gap << "\n";
    };

    std::cout << "\n--- Scenario: " << name << " (n=" << evs.size() << ") ---\n";
    print_row("Greedy_EFT", r_eft);
    print_row("Greedy_MaxWeight", r_maxw);
    print_row("Greedy_MaxDensity", r_dens);
    print_row("GREEDY_alpha_0.5", r_g05);
    print_row("Weighted_DP_OPT", r_dp);
}

int main() {
    std::ifstream fin("data/app_fosdem2026.csv");
    if (!fin) {
        std::cerr << "Cannot open data/app_fosdem2026.csv\n";
        return 1;
    }
    std::string line;
    std::getline(fin, line); // skip header

    std::vector<Event> base;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;
        auto cols = parse_csv_line(line);
        if (cols.size() < 5) continue;
        base.push_back({cols[0], std::stoll(cols[1]), std::stoll(cols[2]),
                        std::stoll(cols[3]), std::stoll(cols[4]), 1});
    }

    std::ofstream out("data/app_results.csv");
    out << "scenario,algorithm,selected_count,total_weight,gap_vs_opt\n";

    // Scenario 0: Unweighted (w = 1)
    auto s0 = base;
    for (auto& e : s0) e.weight = 1;
    run_scenario("unweighted_count", s0, out);

    // Scenario 1: Weighted by real talk duration (minutes)
    auto s1 = base;
    for (auto& e : s1) e.weight = e.duration;
    run_scenario("weight_duration_min", s1, out);

    // Scenario 2: Weighted by real number of speakers
    auto s2 = base;
    for (auto& e : s2) e.weight = e.speakers;
    run_scenario("weight_num_speakers", s2, out);

    out.close();
    std::cout << "\nSaved data/app_results.csv\n";
    return 0;
}