#include "generator.hpp"
#include "algorithms.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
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
                    << res_unw_greedy.count << ","
                    << res_unw_greedy.count << ","
                    << 0.0 << ","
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
