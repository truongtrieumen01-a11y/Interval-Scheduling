#include "algorithms.hpp"
#include "generator.hpp"
#include "interval.hpp"

#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void require_check(bool cond, const std::string& msg) {
    if (!cond) {
        throw std::runtime_error("TEST FAILED: " + msg);
    }
}

std::string format_ids(const std::vector<int>& ids) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < ids.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << ids[i];
    }
    oss << "]";
    return oss.str();
}

void print_result(const std::string& label, const ScheduleResult& r) {
    std::cout << "  " << std::left << std::setw(26) << label
              << " | weight=" << std::setw(6) << r.total_weight
              << " | count=" << std::setw(3) << r.count
              << " | ids=" << format_ids(r.chosen_ids) << "\n";
}

int run_verify(int weighted_trials, uint64_t seed) {
    if (weighted_trials <= 0) {
        throw std::invalid_argument("weighted_trials must be > 0");
    }
    std::mt19937_64 rng(seed);
    std::uniform_int_distribution<int> n_dist(1, 20);
    std::uniform_int_distribution<int> regime_dist(0, 2);

    int weighted_mismatches = 0;
    int unweighted_mismatches = 0;
    const int unweighted_trials = 500;

    auto t0 = std::chrono::steady_clock::now();

    for (int t = 1; t <= weighted_trials; ++t) {
        int n = n_dist(rng);
        Regime r = static_cast<Regime>(regime_dist(rng));
        uint64_t trial_seed = rng();
        // Use tighter horizon for small n so overlaps are frequent and non-trivial
        auto items = generate_intervals(n, r, trial_seed, 200, 100);

        auto bf = bruteforce_weighted(items);
        auto dp1 = dp_weighted_nlogn(items);
        auto dp2 = dp_weighted_n2(items);

        if (bf.total_weight != dp1.total_weight || bf.total_weight != dp2.total_weight) {
            ++weighted_mismatches;
            std::cerr << "[MISMATCH] Weighted trial=" << t
                      << " seed=" << trial_seed << " n=" << n
                      << " bf=" << bf.total_weight
                      << " dp_nlogn=" << dp1.total_weight
                      << " dp_n2=" << dp2.total_weight << "\n";
        }
    }

    for (int t = 1; t <= unweighted_trials; ++t) {
        int n = n_dist(rng);
        Regime r = static_cast<Regime>(regime_dist(rng));
        uint64_t trial_seed = rng();
        auto items = generate_intervals(n, r, trial_seed, 200, 1);

        auto bf = bruteforce_unweighted(items);
        auto grd = greedy_unweighted(items);
        if (bf.count != grd.count) {
            ++unweighted_mismatches;
            std::cerr << "[MISMATCH] Unweighted trial=" << t
                      << " seed=" << trial_seed << " n=" << n
                      << " bf=" << bf.count
                      << " greedy=" << grd.count << "\n";
        }
    }

    auto t1 = std::chrono::steady_clock::now();
    double elapsed_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

    std::cout << "=== VERIFICATION SUMMARY ===\n";
    std::cout << "Base Seed               : " << seed << "\n";
    std::cout << "Weighted Trials (n<=20) : " << weighted_trials << "\n";
    std::cout << "Weighted Mismatches     : " << weighted_mismatches << "\n";
    std::cout << "Unweighted Trials(n<=20): " << unweighted_trials << "\n";
    std::cout << "Unweighted Mismatches   : " << unweighted_mismatches << "\n";
    std::cout << "Elapsed Time            : " << std::fixed << std::setprecision(2) << elapsed_ms << " ms\n";

    return (weighted_mismatches == 0 && unweighted_mismatches == 0) ? 0 : 1;
}

int run_counterexamples() {
    struct Case {
        std::string name;
        std::string path;
        std::string target_greedy;
    };
    const std::vector<Case> cases = {
        {"Counterexample 1 (EFT Greedy fails)", "tests/counterexample_1_eft.csv", "EFT"},
        {"Counterexample 2 (Max-Weight Greedy fails)", "tests/counterexample_2_maxw.csv", "MaxWeight"},
        {"Counterexample 3 (Max-Density Greedy fails)", "tests/counterexample_3_density.csv", "Density"}
    };

    int failures = 0;
    std::cout << "=== COUNTEREXAMPLES: GREEDY STRICTLY SUBOPTIMAL ON WEIGHTED INTERVALS ===\n";
    for (const auto& c : cases) {
        auto items = load_intervals_csv(c.path);
        auto bf = bruteforce_weighted(items);
        auto dp = dp_weighted_nlogn(items);
        auto eft = greedy_weighted_eft(items);
        auto maxw = greedy_weighted_max_weight(items);
        auto dens = greedy_weighted_density(items);

        std::cout << "\n[" << c.name << "] (" << c.path << ", n=" << items.size() << ")\n";
        print_result("Brute-Force (Optimal)", bf);
        print_result("DP O(n log n) (Optimal)", dp);
        print_result("Greedy EFT", eft);
        print_result("Greedy Max-Weight", maxw);
        print_result("Greedy Max-Density", dens);

        if (bf.total_weight != dp.total_weight) {
            std::cerr << "ERROR: DP != Brute-Force!\n";
            ++failures;
        }
        bool strictly_suboptimal = false;
        if (c.target_greedy == "EFT") strictly_suboptimal = (eft.total_weight < bf.total_weight);
        if (c.target_greedy == "MaxWeight") strictly_suboptimal = (maxw.total_weight < bf.total_weight);
        if (c.target_greedy == "Density") strictly_suboptimal = (dens.total_weight < bf.total_weight);

        std::cout << "  -> Target heuristic strictly suboptimal? "
                  << (strictly_suboptimal ? "YES" : "NO") << "\n";
        if (!strictly_suboptimal) ++failures;
    }
    return failures == 0 ? 0 : 1;
}

int run_min_tests() {
    std::cout << "=== 1. HAND-TRACEABLE EXAMPLE ===\n";
    auto hand = load_intervals_csv("tests/hand_traceable.csv");
    std::vector<DPTraceStep> trace;
    auto hand_dp = dp_weighted_nlogn(hand, &trace);
    auto hand_bf = bruteforce_weighted(hand);
    auto hand_unw = greedy_unweighted(hand);

    std::cout << "Sorted by finish time:\n";
    std::cout << "  idx | id | [start, finish) | weight | p(i) | dp[i] | take\n";
    for (const auto& st : trace) {
        std::cout << "  " << std::setw(3) << st.index
                  << " | " << std::setw(2) << st.id
                  << " | [" << std::setw(2) << st.start << ", " << std::setw(2) << st.finish << ")"
                  << "      | " << std::setw(6) << st.weight
                  << " | " << std::setw(4) << st.p_index
                  << " | " << std::setw(5) << st.dp_value
                  << " | " << (st.taken ? "YES" : "NO") << "\n";
    }
    print_result("Hand DP O(n log n)", hand_dp);
    print_result("Hand Brute-Force", hand_bf);
    print_result("Hand Unweighted Greedy", hand_unw);
    auto hand_dp2 = dp_weighted_n2(hand);
    require_check(hand_dp.total_weight == hand_bf.total_weight, "hand_traceable DP O(n log n) != BF");
    require_check(hand_dp2.total_weight == hand_bf.total_weight, "hand_traceable DP O(n^2) != BF");

    std::cout << "\n=== 2. EDGE CASES ===\n";
    // Edge 1: Empty input
    std::vector<Interval> empty_in;
    require_check(greedy_unweighted(empty_in).count == 0, "empty greedy != 0");
    require_check(dp_weighted_nlogn(empty_in).total_weight == 0, "empty DP nlogn != 0");
    require_check(dp_weighted_n2(empty_in).total_weight == 0, "empty DP n2 != 0");
    require_check(bruteforce_weighted(empty_in).total_weight == 0, "empty BF != 0");
    std::cout << "  [PASS] Empty input: count=0, weight=0\n";

    // Edge 2: Single element
    std::vector<Interval> single_in = {{1, 5, 12, 42}};
    require_check(greedy_unweighted(single_in).count == 1, "single greedy != 1");
    require_check(dp_weighted_nlogn(single_in).total_weight == 42, "single DP nlogn != 42");
    require_check(dp_weighted_n2(single_in).total_weight == 42, "single DP n2 != 42");
    require_check(bruteforce_weighted(single_in).total_weight == 42, "single BF != 42");
    std::cout << "  [PASS] Single element: count=1, weight=42\n";

    // Edge 3: All-duplicate intervals (identical start, finish, weight)
    std::vector<Interval> dup_in;
    for (int i = 1; i <= 10; ++i) dup_in.push_back({i, 3, 9, 15});
    require_check(greedy_unweighted(dup_in).count == 1, "all-dup greedy != 1");
    require_check(dp_weighted_nlogn(dup_in).total_weight == 15, "all-dup DP nlogn != 15");
    require_check(dp_weighted_n2(dup_in).total_weight == 15, "all-dup DP n2 != 15");
    require_check(bruteforce_weighted(dup_in).total_weight == 15, "all-dup BF != 15");
    std::cout << "  [PASS] All-duplicate (10 copies of [3,9), w=15): count=1, weight=15\n";

    // Edge 4: Touching endpoints [0,5) and [5,10) are compatible
    std::vector<Interval> touch_in = {{1, 0, 5, 7}, {2, 5, 10, 8}};
    require_check(greedy_unweighted(touch_in).count == 2, "touching greedy != 2");
    require_check(dp_weighted_nlogn(touch_in).total_weight == 15, "touching DP nlogn != 15");
    require_check(dp_weighted_n2(touch_in).total_weight == 15, "touching DP n2 != 15");
    require_check(bruteforce_weighted(touch_in).total_weight == 15, "touching BF != 15");
    std::cout << "  [PASS] Touching endpoints ([0,5) w=7, [5,10) w=8): count=2, weight=15\n";

    // Edge 5: Nested adversarial intervals
    auto nested = generate_nested_adversarial(18);
    auto nested_dp = dp_weighted_nlogn(nested);
    auto nested_dp2 = dp_weighted_n2(nested);
    auto nested_bf = bruteforce_weighted(nested);
    require_check(nested_dp.total_weight == nested_bf.total_weight, "nested DP nlogn != BF");
    require_check(nested_dp2.total_weight == nested_bf.total_weight, "nested DP n2 != BF");
    std::cout << "  [PASS] Nested adversarial (n=18): DP=" << nested_dp.total_weight
              << " == BF=" << nested_bf.total_weight << "\n";

    std::cout << "\n=== 3. LARGE-SCALE PERFORMANCE BENCHMARK ===\n";
    for (int n : {2000, 5000, 10000}) {
        auto big = generate_intervals(n, Regime::UNIFORM, 999ULL + n);

        auto s1 = std::chrono::steady_clock::now();
        auto r_gr = greedy_unweighted(big);
        auto e1 = std::chrono::steady_clock::now();

        auto s2 = std::chrono::steady_clock::now();
        auto r_dp_fast = dp_weighted_nlogn(big);
        auto e2 = std::chrono::steady_clock::now();

        auto s3 = std::chrono::steady_clock::now();
        auto r_dp_slow = dp_weighted_n2(big);
        auto e3 = std::chrono::steady_clock::now();

        require_check(r_dp_fast.total_weight == r_dp_slow.total_weight, "benchmark DP mismatch");

        double ms_gr = std::chrono::duration<double, std::milli>(e1 - s1).count();
        double ms_fast = std::chrono::duration<double, std::milli>(e2 - s2).count();
        double ms_slow = std::chrono::duration<double, std::milli>(e3 - s3).count();

        std::cout << "  [Uniform] n=" << std::setw(5) << n
                  << " | Greedy O(n log n): " << std::setw(7) << std::fixed << std::setprecision(3) << ms_gr << " ms"
                  << " | DP O(n log n): " << std::setw(7) << ms_fast << " ms"
                  << " | DP O(n^2): " << std::setw(8) << ms_slow << " ms"
                  << " | opt_w=" << r_dp_fast.total_weight << " (unw_cnt=" << r_gr.count << ")\n";
    }
    {
        int n = 10000;
        auto adv = generate_nested_adversarial(n);
        auto s2 = std::chrono::steady_clock::now();
        auto r_dp_fast = dp_weighted_nlogn(adv);
        auto e2 = std::chrono::steady_clock::now();
        auto s3 = std::chrono::steady_clock::now();
        auto r_dp_slow = dp_weighted_n2(adv);
        auto e3 = std::chrono::steady_clock::now();
        require_check(r_dp_fast.total_weight == r_dp_slow.total_weight, "benchmark DP mismatch");
        double ms_fast = std::chrono::duration<double, std::milli>(e2 - s2).count();
        double ms_slow = std::chrono::duration<double, std::milli>(e3 - s3).count();
        std::cout << "  [Nested Worst-Case] n=" << n
                  << " | DP O(n log n): " << std::setw(7) << std::fixed << std::setprecision(3) << ms_fast << " ms"
                  << " | DP O(n^2): " << std::setw(8) << ms_slow << " ms"
                  << " | opt_w=" << r_dp_fast.total_weight << "\n";
    }
    return 0;
}

int run_solve(const std::string& csv_path) {
    auto items = load_intervals_csv(csv_path);
    std::cout << "=== SOLVING " << csv_path << " (n=" << items.size() << ") ===\n";
    print_result("Unweighted Greedy", greedy_unweighted(items));
    print_result("Weighted Greedy EFT", greedy_weighted_eft(items));
    print_result("Weighted Greedy MaxW", greedy_weighted_max_weight(items));
    print_result("Weighted Greedy Density", greedy_weighted_density(items));
    print_result("Weighted DP O(n log n)", dp_weighted_nlogn(items));
    if (items.size() <= 20) {
        print_result("Weighted Brute-Force", bruteforce_weighted(items));
    }
    return 0;
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage:\n"
                  << "  scheduler --verify [trials=1500] [seed=20261211]\n"
                  << "  scheduler --counterexamples\n"
                  << "  scheduler --min-tests\n"
                  << "  scheduler --generate-sample-csv <out.csv> [seed=42]\n"
                  << "  scheduler --gap-study [trials=100] [seed=20261219] [raw.csv] [summary.csv]\n"
                  << "  scheduler --scaling [out.csv] [seed=20261219]\n"
                  << "  scheduler --solve <input.csv>\n";
        return 0;
    }

    std::string cmd = argv[1];
    try {
        if (cmd == "--verify") {
            int trials = (argc >= 3) ? std::stoi(argv[2]) : 1500;
            uint64_t seed = (argc >= 4) ? std::stoull(argv[3]) : 20261211ULL;
            return run_verify(trials, seed);
        }
        if (cmd == "--counterexamples") {
            return run_counterexamples();
        }
        if (cmd == "--min-tests") {
            return run_min_tests();
        }
        if (cmd == "--generate-sample-csv") {
            std::string out_path = (argc >= 3) ? argv[2] : "data/week1_gap_prototype.csv";
            uint64_t seed = (argc >= 4) ? std::stoull(argv[3]) : 42ULL;
            write_gap_csv_sample(out_path, seed);
            std::cout << "Generated sample gap CSV at: " << out_path << " (base_seed=" << seed << ")\n";
            return 0;
        }
        if (cmd == "--gap-study") {
            int trials = (argc >= 3) ? std::stoi(argv[2]) : 100;
            uint64_t seed = (argc >= 4) ? std::stoull(argv[3]) : 20261219ULL;
            std::string raw_path = (argc >= 5) ? argv[4] : "data/gap_study_raw.csv";
            std::string sum_path = (argc >= 6) ? argv[5] : "data/gap_study_summary.csv";
            std::cout << "=== RUNNING FULL GAP STUDY (n=50..500, 3 regimes, trials=" << trials
                      << ", base_seed=" << seed << ") ===\n";
            write_gap_study_full(raw_path, sum_path, trials, seed);
            std::cout << "Raw CSV    : " << raw_path << "\n";
            std::cout << "Summary CSV: " << sum_path << "\n";
            return 0;
        }
        if (cmd == "--scaling") {
            std::string out_path = (argc >= 3) ? argv[2] : "data/complexity_scaling.csv";
            uint64_t seed = (argc >= 4) ? std::stoull(argv[3]) : 20261219ULL;
            write_complexity_scaling_csv(out_path, seed);
            std::cout << "Generated complexity scaling CSV at: " << out_path << " (base_seed=" << seed << ")\n";
            return 0;
        }
        if (cmd == "--solve") {
            if (argc < 3) {
                std::cerr << "Missing CSV path for --solve\n";
                return 1;
            }
            return run_solve(argv[2]);
        }
        std::cerr << "Unknown command: " << cmd << "\n";
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
}
