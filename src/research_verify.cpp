// src/research_verify.cpp
// Compile: g++ -std=c++17 -O2 -Wall -Wextra -Isrc src/algorithms.cpp src/generator.cpp src/research_verify.cpp -o build/research_verify.exe
// Run:     .\build\research_verify.exe
#include "algorithms.hpp"
#include "generator.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

struct JobInterval {
    int id;
    int job_id;     // For WIS (1 interval/job), job_id == id
    int64_t start;
    int64_t finish;
    int64_t weight;
};

static inline bool overlaps(const JobInterval& a, const JobInterval& b) {
    // Half-open [start, finish): touching endpoints are compatible (f_j <= s_i)
    return a.start < b.finish && b.start < a.finish;
}

// ---------- 1. Research-specific Generator (lognormal/spike stress profile) ----------
std::vector<JobInterval> generate_instances(
    int num_jobs, int k_per_job, bool unit_weight,
    const std::string& regime, std::mt19937_64& rng) {

    std::uniform_int_distribution<int64_t> unif_start(0, 1000);
    std::uniform_int_distribution<int64_t> unif_dur(10, 120);
    std::uniform_int_distribution<int64_t> unif_w(1, 200);
    std::uniform_int_distribution<int> cluster_pick(0, 2);
    std::normal_distribution<double> cluster_offset(0.0, 45.0);
    std::uniform_real_distribution<double> prob(0.0, 1.0);
    std::lognormal_distribution<double> lt_dur(2.8, 1.15);

    const int64_t centers[3] = {150, 500, 850};
    std::vector<JobInterval> out;
    out.reserve(static_cast<size_t>(num_jobs * k_per_job));

    int id = 0;
    for (int j = 0; j < num_jobs; ++j) {
        for (int c = 0; c < k_per_job; ++c) {
            int64_t s = 0, dur = 10;
            if (regime == "uniform") {
                s = unif_start(rng);
                dur = unif_dur(rng);
            } else if (regime == "clustered") {
                int64_t ctr = centers[cluster_pick(rng)];
                s = std::max<int64_t>(0, ctr + static_cast<int64_t>(std::llround(cluster_offset(rng))));
                dur = unif_dur(rng);
            } else { // long_tail
                s = unif_start(rng);
                dur = std::max<int64_t>(5, static_cast<int64_t>(std::llround(lt_dur(rng))));
                if (prob(rng) < 0.08) dur *= 4; // rare very long blocking intervals
                dur = std::min<int64_t>(dur, 800);
            }
            int64_t w = unit_weight ? 1 : unif_w(rng);
            // Skewed weight spikes occasionally appear in long_tail / arbitrary tests
            if (!unit_weight && prob(rng) < 0.05) w *= 10;
            out.push_back({id++, j, s, s + dur, w});
        }
    }
    return out;
}

// ---------- 2. Erlebach & Spieksma (2003) GREEDY_alpha (single machine m = 1) ----------
// Scans by nondecreasing finish time; accepts cur iff w(C_i) <= (alpha_num / alpha_den) * w(cur)
// where C_i is the set of currently accepted intervals conflicting with cur (overlap or same job).
// Note: scanning `accepted` per item makes this implementation O(n^2).
int64_t greedy_alpha_m1(std::vector<JobInterval> items, int64_t alpha_num, int64_t alpha_den) {
    std::sort(items.begin(), items.end(), [](const JobInterval& a, const JobInterval& b) {
        if (a.finish != b.finish) return a.finish < b.finish;
        if (a.start != b.start) return a.start < b.start;
        return a.id < b.id;
    });

    std::vector<JobInterval> accepted;
    std::vector<char> remove_flag;
    for (const auto& cur : items) {
        remove_flag.assign(accepted.size(), 0);
        int64_t conflict_w = 0;
        for (size_t idx = 0; idx < accepted.size(); ++idx) {
            if (accepted[idx].job_id == cur.job_id || overlaps(accepted[idx], cur)) {
                remove_flag[idx] = 1;
                conflict_w += accepted[idx].weight;
            }
        }
        if (conflict_w * alpha_den <= cur.weight * alpha_num) {
            std::vector<JobInterval> next;
            next.reserve(accepted.size() + 1);
            for (size_t idx = 0; idx < accepted.size(); ++idx) {
                if (!remove_flag[idx]) next.push_back(accepted[idx]);
            }
            next.push_back(cur);
            accepted.swap(next);
        }
    }

    int64_t total = 0;
    for (const auto& it : accepted) total += it.weight;
    return total;
}

// ---------- 3. Exact WIS DP O(n log n) (for k = 1 interval/job) ----------
int64_t weighted_dp_wis(std::vector<JobInterval> items) {
    if (items.empty()) return 0;
    std::sort(items.begin(), items.end(), [](const JobInterval& a, const JobInterval& b) {
        return a.finish < b.finish;
    });
    const int n = static_cast<int>(items.size());
    std::vector<int64_t> ends(n);
    for (int i = 0; i < n; ++i) ends[i] = items[i].finish;

    std::vector<int64_t> dp(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        const int64_t s = items[i - 1].start;
        // Count of items with finish <= s
        int p = static_cast<int>(std::upper_bound(ends.begin(), ends.begin() + (i - 1), s) - ends.begin());
        dp[i] = std::max(dp[i - 1], items[i - 1].weight + dp[p]);
    }
    return dp[n];
}

// ---------- 4. Exact WJISP solver (branch-and-bound for small num_jobs) ----------
struct WjispSolver {
    std::vector<JobInterval> items;
    std::vector<int64_t> suffix_sum;
    int num_jobs = 0;
    int64_t best = 0;

    void dfs(int idx, int64_t last_finish, uint32_t used_mask, int64_t cur_w) {
        if (cur_w > best) best = cur_w;
        if (idx == static_cast<int>(items.size())) return;
        if (cur_w + suffix_sum[idx] <= best) return;

        // Option 1: take items[idx] if compatible and job unused
        const auto& it = items[idx];
        bool job_free = ((used_mask >> it.job_id) & 1u) == 0;
        if (job_free && it.start >= last_finish) {
            dfs(idx + 1, it.finish, used_mask | (1u << it.job_id), cur_w + it.weight);
        }
        // Option 2: skip items[idx]
        dfs(idx + 1, last_finish, used_mask, cur_w);
    }

    int64_t solve(std::vector<JobInterval> in, int nj) {
        items = std::move(in);
        num_jobs = nj;
        std::sort(items.begin(), items.end(), [](const JobInterval& a, const JobInterval& b) {
            if (a.finish != b.finish) return a.finish < b.finish;
            return a.weight > b.weight;
        });
        suffix_sum.assign(items.size() + 1, 0);
        for (int i = static_cast<int>(items.size()) - 1; i >= 0; --i) {
            suffix_sum[i] = suffix_sum[i + 1] + items[i].weight;
        }
        best = 0;
        dfs(0, std::numeric_limits<int64_t>::min(), 0u, 0);
        return best;
    }
};

int main() {
    const std::vector<std::string> regimes = {"uniform", "clustered", "long_tail"};
    const uint64_t BASE_SEED = 20261218ULL;

    // --- Experiment A: True WJISP (m=1, k=2..3 intervals/job) ---
    std::ofstream f_wjisp("data/erlebach_verify_wjisp.csv");
    f_wjisp << "seed,regime,variant,num_jobs,k_per_job,opt_val,greedy_val,ratio,bound,passed\n";

    int wjisp_violations = 0;
    double max_ratio_unit = 0.0, max_ratio_arb = 0.0;
    const int trials_per_regime_a = 100; // 3 * 2 * 100 = 600 exact WJISP trials

    for (size_t ri = 0; ri < regimes.size(); ++ri) {
        for (int is_unit = 0; is_unit <= 1; ++is_unit) {
            for (int t = 0; t < trials_per_regime_a; ++t) {
                uint64_t seed = BASE_SEED + ri * 10000ULL + is_unit * 1000ULL + t;
                std::mt19937_64 rng(seed);
                int num_jobs = 8;
                int k = (t % 2 == 0) ? 2 : 3;
                auto inst = generate_instances(num_jobs, k, is_unit == 1, regimes[ri], rng);

                WjispSolver solver;
                int64_t opt = solver.solve(inst, num_jobs);
                // Unit weight: alpha = 0 (never preempts); Arbitrary weight: alpha = 1/2
                int64_t alg = is_unit ? greedy_alpha_m1(inst, 0, 1)
                                      : greedy_alpha_m1(inst, 1, 2);
                double ratio = (alg > 0) ? static_cast<double>(opt) / alg : 1e9;
                double bound = is_unit ? 2.0 : 8.0;
                bool ok = (ratio <= bound + 1e-9);
                if (!ok) ++wjisp_violations;
                if (is_unit) max_ratio_unit = std::max(max_ratio_unit, ratio);
                else max_ratio_arb = std::max(max_ratio_arb, ratio);

                f_wjisp << seed << "," << regimes[ri] << ","
                        << (is_unit ? "unit_jisp" : "arb_wjisp") << ","
                        << num_jobs << "," << k << ","
                        << opt << "," << alg << ","
                        << std::fixed << std::setprecision(4) << ratio << ","
                        << bound << "," << (ok ? 1 : 0) << "\n";
            }
        }
    }
    f_wjisp.close();

    // --- Experiment B: Single-interval WIS (n=50..500, research generator): GREEDY_0 vs GREEDY_0.5 vs DP ---
    std::ofstream f_wis("data/erlebach_verify_wis.csv");
    f_wis << "seed,regime,n,dp_opt,greedy_eft_no_preempt,greedy_alpha_0_5,ratio_no_preempt,ratio_alpha_0_5,bound_4_ok\n";

    int wis_violations = 0;
    double max_wis_no_preempt = 0.0, max_wis_alpha = 0.0;
    const std::vector<int> ns = {50, 100, 200, 300, 400, 500};
    const int trials_per_n = 30; // 3 * 6 * 30 = 540 trials

    for (size_t ri = 0; ri < regimes.size(); ++ri) {
        for (int n : ns) {
            for (int t = 0; t < trials_per_n; ++t) {
                uint64_t seed = BASE_SEED + 500000ULL + ri * 10000ULL + n * 10ULL + t;
                std::mt19937_64 rng(seed);
                auto inst = generate_instances(n, 1, false, regimes[ri], rng);

                int64_t opt = weighted_dp_wis(inst);
                int64_t g0 = greedy_alpha_m1(inst, 0, 1);     // non-preemptive EFT
                int64_t g_half = greedy_alpha_m1(inst, 1, 2); // preemptive alpha=0.5

                double r0 = static_cast<double>(opt) / g0;
                double rh = static_cast<double>(opt) / g_half;
                bool ok = (rh <= 4.0 + 1e-9);
                if (!ok) ++wis_violations;
                max_wis_no_preempt = std::max(max_wis_no_preempt, r0);
                max_wis_alpha = std::max(max_wis_alpha, rh);

                f_wis << seed << "," << regimes[ri] << "," << n << ","
                      << opt << "," << g0 << "," << g_half << ","
                      << std::fixed << std::setprecision(4) << r0 << "," << rh << ","
                      << (ok ? 1 : 0) << "\n";
            }
        }
    }
    f_wis.close();

    // --- Experiment C: Cross-check Erlebach & Spieksma (2003) claim directly on the team's official generator ---
    // Uses generate_intervals() from src/generator.cpp (Pareto alpha=1.3, horizon=10000, max_weight=100)
    // and dp_weighted_nlogn() from src/algorithms.cpp across n = 50..500 (step 50).
    std::ofstream f_main_gen("data/erlebach_verify_main_gen.csv");
    f_main_gen << "seed,regime,n,dp_opt,greedy_eft_no_preempt,greedy_alpha_0_5,ratio_no_preempt,ratio_alpha_0_5,bound_4_ok\n";

    const std::vector<Regime> main_regimes = {Regime::UNIFORM, Regime::CLUSTERED, Regime::LONG_TAIL};
    const int main_trials_per_n = 30; // 3 * 10 * 30 = 900 instances
    const uint64_t MAIN_GEN_SEED = 20261225ULL;
    int main_gen_violations = 0;
    double max_main_no_preempt = 0.0, max_main_alpha = 0.0;

    uint64_t seq = 0;
    for (Regime reg : main_regimes) {
        std::string reg_name = regime_to_string(reg);
        for (int n = 50; n <= 500; n += 50) {
            for (int t = 0; t < main_trials_per_n; ++t) {
                uint64_t seed = MAIN_GEN_SEED + (++seq) * 1000003ULL;
                auto main_items = generate_intervals(n, reg, seed);
                auto dp_res = dp_weighted_nlogn(main_items);

                std::vector<JobInterval> job_items;
                job_items.reserve(main_items.size());
                for (const auto& iv : main_items) {
                    job_items.push_back({iv.id, iv.id, iv.start, iv.finish, iv.weight});
                }

                int64_t g0 = greedy_alpha_m1(job_items, 0, 1);
                int64_t g_half = greedy_alpha_m1(job_items, 1, 2);
                double r0 = static_cast<double>(dp_res.total_weight) / g0;
                double rh = static_cast<double>(dp_res.total_weight) / g_half;
                bool ok = (rh <= 4.0 + 1e-9);
                if (!ok) ++main_gen_violations;
                max_main_no_preempt = std::max(max_main_no_preempt, r0);
                max_main_alpha = std::max(max_main_alpha, rh);

                f_main_gen << seed << "," << reg_name << "," << n << ","
                           << dp_res.total_weight << "," << g0 << "," << g_half << ","
                           << std::fixed << std::setprecision(4) << r0 << "," << rh << ","
                           << (ok ? 1 : 0) << "\n";
            }
        }
    }
    f_main_gen.close();

    std::cout << "=== Erlebach & Spieksma (2003) Verification ===\n";
    std::cout << "[WJISP] Unit-weight max OPT/ALG = " << max_ratio_unit << " (bound <= 2.0)\n";
    std::cout << "[WJISP] Arb-weight  max OPT/ALG = " << max_ratio_arb  << " (bound <= 8.0)\n";
    std::cout << "[WJISP] Total violations        = " << wjisp_violations << "\n";
    std::cout << "[WIS]   GREEDY_0 (no preempt) max OPT/ALG = " << max_wis_no_preempt << " (unbounded)\n";
    std::cout << "[WIS]   GREEDY_0.5 (preempt)  max OPT/ALG = " << max_wis_alpha      << " (bound <= 4.0)\n";
    std::cout << "[WIS]   Total violations                  = " << wis_violations << "\n";
    std::cout << "[MainGen 900] GREEDY_0 max OPT/ALG   = " << max_main_no_preempt << " (unbounded)\n";
    std::cout << "[MainGen 900] GREEDY_0.5 max OPT/ALG = " << max_main_alpha      << " (bound <= 4.0)\n";
    std::cout << "[MainGen 900] Total violations       = " << main_gen_violations << "\n";
    return (wjisp_violations == 0 && wis_violations == 0 && main_gen_violations == 0) ? 0 : 1;
}
