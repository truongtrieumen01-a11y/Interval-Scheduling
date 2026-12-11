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
