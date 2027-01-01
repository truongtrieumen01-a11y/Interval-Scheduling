#pragma once

#include "interval.hpp"
#include <cstdint>
#include <string>
#include <vector>

enum class Regime {
    UNIFORM,
    CLUSTERED,
    LONG_TAIL
};

std::string regime_to_string(Regime r);
Regime parse_regime(const std::string& s);

// Generates n weighted intervals under the given regime using a deterministic 64-bit seed.
std::vector<Interval> generate_intervals(int n, Regime regime, uint64_t seed,
                                         long long horizon = 10000,
                                         long long max_weight = 100);

// Generates an adversarial unweighted/weighted instance for edge testing.
std::vector<Interval> generate_nested_adversarial(int n);

// Writes a sample CSV summarizing greedy vs optimal DP across regimes (with seeds).
void write_gap_csv_sample(const std::string& output_path, uint64_t base_seed);

// Runs the full Week 2 Gap Study for n = 50..500 (step 50) across all 3 regimes.
// Computes exact unweighted optimum via unit-weight DP (never hardcoded 0),
// and compares weighted DP O(n log n) against EFT, Max-Weight, and Max-Density greedy heuristics.
// Writes both per-trial raw data (with exact 64-bit seeds) and per-(regime, n) median/max summary CSVs.
void write_gap_study_full(const std::string& raw_csv_path,
                          const std::string& summary_csv_path,
                          int trials_per_point = 100,
                          uint64_t base_seed = 20261219ULL);

// Writes empirical runtime scaling CSV comparing Greedy O(n log n), DP O(n log n), and DP O(n^2).
void write_complexity_scaling_csv(const std::string& output_path,
                                  uint64_t base_seed = 20261219ULL);
