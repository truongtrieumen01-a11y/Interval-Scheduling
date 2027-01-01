#include "generator.hpp"
#include "algorithms.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>

std::string regime_to_string(Regime r) {
    switch (r) {
        case Regime::UNIFORM:   return "uniform";
        case Regime::CLUSTERED: return "clustered";
        case Regime::LONG_TAIL: return "long_tail";
    }
    return "uniform";
}

Regime parse_regime(const std::string& s) {
    if (s == "uniform")   return Regime::UNIFORM;
    if (s == "clustered") return Regime::CLUSTERED;
    if (s == "long_tail") return Regime::LONG_TAIL;
    throw std::invalid_argument("Unknown regime: " + s);
}

std::vector<Interval> generate_intervals(int n, Regime regime, uint64_t seed,
                                         long long horizon, long long max_weight) {
    if (n < 0) {
        throw std::invalid_argument("n must be >= 0");
    }
    if (horizon < 1) {
        throw std::invalid_argument("horizon must be >= 1");
    }
    if (max_weight < 1) {
        throw std::invalid_argument("max_weight must be >= 1");
    }
    std::mt19937_64 rng(seed);
    std::vector<Interval> out;
    out.reserve(n);

    std::uniform_int_distribution<long long> weight_dist(1, max_weight);

    if (regime == Regime::UNIFORM) {
        std::uniform_int_distribution<long long> start_dist(0, horizon - 1);
        std::uniform_int_distribution<long long> dur_dist(10, std::max(20LL, horizon / 20));
        for (int i = 1; i <= n; ++i) {
            long long s = start_dist(rng);
            long long d = dur_dist(rng);
            out.push_back(Interval{i, s, s + d, weight_dist(rng)});
        }
    } else if (regime == Regime::CLUSTERED) {
        // 3 rush-hour peak centers across the horizon
        const double centers[3] = {0.15 * horizon, 0.50 * horizon, 0.85 * horizon};
        std::uniform_int_distribution<int> cluster_pick(0, 2);
        std::normal_distribution<double> offset_dist(0.0, 0.035 * horizon);
        std::uniform_int_distribution<long long> dur_dist(20, std::max(40LL, horizon / 25));

        for (int i = 1; i <= n; ++i) {
            double c = centers[cluster_pick(rng)];
            long long s = static_cast<long long>(std::llround(c + offset_dist(rng)));
            s = std::max(0LL, std::min(horizon - 1, s));
            long long d = dur_dist(rng);
            out.push_back(Interval{i, s, s + d, weight_dist(rng)});
        }
    } else { // Regime::LONG_TAIL
        std::uniform_int_distribution<long long> start_dist(0, horizon - 1);
        // Avoid exact 1.0 in uniform_real_distribution
        std::uniform_real_distribution<double> u_dist(0.0, 0.999999);
        const double scale = 20.0;
        const double alpha = 1.3;
        const long long max_dur = std::max(100LL, horizon / 2);

        for (int i = 1; i <= n; ++i) {
            long long s = start_dist(rng);
            double u = u_dist(rng);
            double raw_dur = scale / std::pow(1.0 - u, 1.0 / alpha);
            long long d = static_cast<long long>(std::llround(raw_dur));
            d = std::max(10LL, std::min(max_dur, d));
            out.push_back(Interval{i, s, s + d, weight_dist(rng)});
        }
    }
    return out;
}

std::vector<Interval> generate_nested_adversarial(int n) {
    // Nested intervals where outer intervals have larger weights or dense overlapping chains
    std::vector<Interval> out;
    out.reserve(n);
    for (int i = 0; i < n; ++i) {
        long long s = i;
        long long f = 2LL * n - i;
        long long w = (i % 2 == 0) ? (n - i) * 10LL : 1LL;
        out.push_back(Interval{i + 1, s, f, w});
    }
    return out;
}

void write_gap_csv_sample(const std::string& output_path, uint64_t base_seed) {
    std::filesystem::path p(output_path);
    if (p.has_parent_path()) {
        std::filesystem::create_directories(p.parent_path());
    }
    std::ofstream out(output_path);
    if (!out.is_open()) {
        throw std::runtime_error("Cannot open output CSV: " + output_path);
    }

    out << "regime,n,trial,seed,opt_unweighted,greedy_unweighted,unweighted_gap,"
        << "opt_weighted_dp,greedy_eft_w,gap_eft,greedy_maxw_w,gap_maxw,greedy_dens_w,gap_dens\n";
    out << std::fixed << std::setprecision(6);

    const std::vector<Regime> regimes = {Regime::UNIFORM, Regime::CLUSTERED, Regime::LONG_TAIL};
    const std::vector<int> ns = {50, 100, 200, 300, 400, 500};
    const int trials_per_point = 10;

    uint64_t idx = 0;
    for (Regime r : regimes) {
        for (int n : ns) {
            for (int t = 1; t <= trials_per_point; ++t) {
                uint64_t trial_seed = base_seed + (++idx) * 1000003ULL;
                auto items = generate_intervals(n, r, trial_seed);

                auto res_unw_greedy = greedy_unweighted(items);
                // Compute exact unweighted optimum via unit-weight DP (never hardcode 0.0)
                std::vector<Interval> unit_items = items;
                for (auto& iv : unit_items) iv.weight = 1;
                auto res_unw_dp = dp_weighted_nlogn(unit_items);

                auto res_dp = dp_weighted_nlogn(items);
                auto res_eft = greedy_weighted_eft(items);
                auto res_maxw = greedy_weighted_max_weight(items);
                auto res_dens = greedy_weighted_density(items);

                auto calc_gap = [](long long opt, long long grd) -> double {
                    if (grd <= 0) return 0.0;
                    return static_cast<double>(opt) / static_cast<double>(grd) - 1.0;
                };

                out << regime_to_string(r) << ","
                    << n << ","
                    << t << ","
                    << trial_seed << ","
                    << res_unw_dp.total_weight << ","
                    << res_unw_greedy.count << ","
                    << calc_gap(res_unw_dp.total_weight, res_unw_greedy.count) << ","
                    << res_dp.total_weight << ","
                    << res_eft.total_weight << ","
                    << calc_gap(res_dp.total_weight, res_eft.total_weight) << ","
                    << res_maxw.total_weight << ","
                    << calc_gap(res_dp.total_weight, res_maxw.total_weight) << ","
                    << res_dens.total_weight << ","
                    << calc_gap(res_dp.total_weight, res_dens.total_weight) << "\n";
            }
        }
    }
}

namespace {

void ensure_parent_dir(const std::string& filepath) {
    std::filesystem::path p(filepath);
    if (p.has_parent_path()) {
        std::filesystem::create_directories(p.parent_path());
    }
}

double compute_median(std::vector<double> vals) {
    if (vals.empty()) return 0.0;
    std::sort(vals.begin(), vals.end());
    size_t k = vals.size();
    if (k % 2 == 1) return vals[k / 2];
    return 0.5 * (vals[k / 2 - 1] + vals[k / 2]);
}

double compute_gap_ratio(long long opt_val, long long greedy_val) {
    if (greedy_val <= 0) return 0.0;
    return static_cast<double>(opt_val) / static_cast<double>(greedy_val) - 1.0;
}

} // namespace

void write_gap_study_full(const std::string& raw_csv_path,
                          const std::string& summary_csv_path,
                          int trials_per_point,
                          uint64_t base_seed) {
    if (trials_per_point <= 0) {
        throw std::invalid_argument("trials_per_point must be > 0");
    }
    ensure_parent_dir(raw_csv_path);
    ensure_parent_dir(summary_csv_path);

    std::ofstream raw(raw_csv_path);
    if (!raw.is_open()) {
        throw std::runtime_error("Cannot open raw CSV: " + raw_csv_path);
    }
    std::ofstream sum(summary_csv_path);
    if (!sum.is_open()) {
        throw std::runtime_error("Cannot open summary CSV: " + summary_csv_path);
    }

    raw << "regime,n,trial,seed,opt_unweighted_dp,greedy_unweighted,unweighted_gap,"
        << "opt_weighted_dp,greedy_eft_w,gap_eft,greedy_maxw_w,gap_maxw,greedy_dens_w,gap_dens\n";
    raw << std::fixed << std::setprecision(6);

    sum << "regime,n,trials,unw_median_gap,unw_max_gap,"
        << "eft_median_gap,eft_max_gap,maxw_median_gap,maxw_max_gap,"
        << "dens_median_gap,dens_max_gap,worst_seed_eft,worst_seed_maxw,worst_seed_dens\n";
    sum << std::fixed << std::setprecision(6);

    const std::vector<Regime> regimes = {Regime::UNIFORM, Regime::CLUSTERED, Regime::LONG_TAIL};
    const std::vector<int> ns = {50, 100, 150, 200, 250, 300, 350, 400, 450, 500};

    std::mt19937_64 seed_gen(base_seed);
    int total_instances = 0;
    int unweighted_nonzero = 0;

    for (Regime r : regimes) {
        for (int n : ns) {
            std::vector<double> unw_gaps, eft_gaps, maxw_gaps, dens_gaps;
            unw_gaps.reserve(trials_per_point);
            eft_gaps.reserve(trials_per_point);
            maxw_gaps.reserve(trials_per_point);
            dens_gaps.reserve(trials_per_point);

            double max_unw = -1.0, max_eft = -1.0, max_maxw = -1.0, max_dens = -1.0;
            uint64_t worst_seed_eft = 0, worst_seed_maxw = 0, worst_seed_dens = 0;

            for (int t = 1; t <= trials_per_point; ++t) {
                uint64_t trial_seed = seed_gen();
                auto items = generate_intervals(n, r, trial_seed);

                // Compute exact unweighted optimum via unit-weight DP (no hardcoding!)
                std::vector<Interval> unit_items = items;
                for (auto& iv : unit_items) iv.weight = 1;
                auto res_unw_dp = dp_weighted_nlogn(unit_items);
                auto res_unw_greedy = greedy_unweighted(items);
                double g_unw = compute_gap_ratio(res_unw_dp.total_weight, res_unw_greedy.count);
                if (res_unw_dp.total_weight != res_unw_greedy.count) {
                    ++unweighted_nonzero;
                }

                // Weighted algorithms
                auto res_dp = dp_weighted_nlogn(items);
                auto res_eft = greedy_weighted_eft(items);
                auto res_maxw = greedy_weighted_max_weight(items);
                auto res_dens = greedy_weighted_density(items);

                double g_eft = compute_gap_ratio(res_dp.total_weight, res_eft.total_weight);
                double g_maxw = compute_gap_ratio(res_dp.total_weight, res_maxw.total_weight);
                double g_dens = compute_gap_ratio(res_dp.total_weight, res_dens.total_weight);

                unw_gaps.push_back(g_unw);
                eft_gaps.push_back(g_eft);
                maxw_gaps.push_back(g_maxw);
                dens_gaps.push_back(g_dens);

                if (g_unw > max_unw) max_unw = g_unw;
                if (g_eft > max_eft) { max_eft = g_eft; worst_seed_eft = trial_seed; }
                if (g_maxw > max_maxw) { max_maxw = g_maxw; worst_seed_maxw = trial_seed; }
                if (g_dens > max_dens) { max_dens = g_dens; worst_seed_dens = trial_seed; }

                raw << regime_to_string(r) << ","
                    << n << ","
                    << t << ","
                    << trial_seed << ","
                    << res_unw_dp.total_weight << ","
                    << res_unw_greedy.count << ","
                    << g_unw << ","
                    << res_dp.total_weight << ","
                    << res_eft.total_weight << ","
                    << g_eft << ","
                    << res_maxw.total_weight << ","
                    << g_maxw << ","
                    << res_dens.total_weight << ","
                    << g_dens << "\n";
                ++total_instances;
            }

            double med_unw = compute_median(unw_gaps);
            double med_eft = compute_median(eft_gaps);
            double med_maxw = compute_median(maxw_gaps);
            double med_dens = compute_median(dens_gaps);

            sum << regime_to_string(r) << ","
                << n << ","
                << trials_per_point << ","
                << med_unw << "," << max_unw << ","
                << med_eft << "," << max_eft << ","
                << med_maxw << "," << max_maxw << ","
                << med_dens << "," << max_dens << ","
                << worst_seed_eft << ","
                << worst_seed_maxw << ","
                << worst_seed_dens << "\n";

            std::cout << "  " << std::left << std::setw(10) << regime_to_string(r)
                      << " n=" << std::setw(3) << n
                      << " | unw(max)=" << std::setw(8) << max_unw
                      << " | EFT med/max=" << med_eft << "/" << max_eft
                      << " | MaxW med/max=" << med_maxw << "/" << max_maxw
                      << " | Dens med/max=" << med_dens << "/" << max_dens << "\n";
        }
    }

    std::cout << "Total instances: " << total_instances
              << " | Unweighted nonzero gaps: " << unweighted_nonzero << "\n";
}

void write_complexity_scaling_csv(const std::string& output_path, uint64_t base_seed) {
    ensure_parent_dir(output_path);
    std::ofstream out(output_path);
    if (!out.is_open()) {
        throw std::runtime_error("Cannot open scaling CSV: " + output_path);
    }

    out << "case,n,repeats,greedy_ms,dp_nlogn_ms,dp_n2_ms,opt_weight\n";
    out << std::fixed << std::setprecision(4);

    const std::vector<int> ns = {500, 1000, 2000, 5000, 10000, 20000};
    const int repeats = 5;

    for (int n : ns) {
        // Uniform
        auto uni = generate_intervals(n, Regime::UNIFORM, base_seed + static_cast<uint64_t>(n));
        double sum_gr = 0.0, sum_fast = 0.0, sum_slow = 0.0;
        long long opt_w = 0;
        for (int k = 0; k < repeats; ++k) {
            auto t0 = std::chrono::steady_clock::now();
            auto rg = greedy_unweighted(uni);
            auto t1 = std::chrono::steady_clock::now();
            auto rf = dp_weighted_nlogn(uni);
            auto t2 = std::chrono::steady_clock::now();
            auto rs = dp_weighted_n2(uni);
            auto t3 = std::chrono::steady_clock::now();
            if (rf.total_weight != rs.total_weight) {
                throw std::runtime_error("DP mismatch during scaling test");
            }
            (void)rg;
            opt_w = rf.total_weight;
            sum_gr += std::chrono::duration<double, std::milli>(t1 - t0).count();
            sum_fast += std::chrono::duration<double, std::milli>(t2 - t1).count();
            sum_slow += std::chrono::duration<double, std::milli>(t3 - t2).count();
        }
        out << "uniform," << n << "," << repeats << ","
            << (sum_gr / repeats) << ","
            << (sum_fast / repeats) << ","
            << (sum_slow / repeats) << ","
            << opt_w << "\n";

        // Nested worst-case (every pair overlaps)
        auto adv = generate_nested_adversarial(n);
        sum_gr = sum_fast = sum_slow = 0.0;
        for (int k = 0; k < repeats; ++k) {
            auto t0 = std::chrono::steady_clock::now();
            auto rg = greedy_unweighted(adv);
            auto t1 = std::chrono::steady_clock::now();
            auto rf = dp_weighted_nlogn(adv);
            auto t2 = std::chrono::steady_clock::now();
            auto rs = dp_weighted_n2(adv);
            auto t3 = std::chrono::steady_clock::now();
            if (rf.total_weight != rs.total_weight) {
                throw std::runtime_error("DP mismatch during nested scaling test");
            }
            (void)rg;
            opt_w = rf.total_weight;
            sum_gr += std::chrono::duration<double, std::milli>(t1 - t0).count();
            sum_fast += std::chrono::duration<double, std::milli>(t2 - t1).count();
            sum_slow += std::chrono::duration<double, std::milli>(t3 - t2).count();
        }
        out << "nested_worst," << n << "," << repeats << ","
            << (sum_gr / repeats) << ","
            << (sum_fast / repeats) << ","
            << (sum_slow / repeats) << ","
            << opt_w << "\n";
    }
}
