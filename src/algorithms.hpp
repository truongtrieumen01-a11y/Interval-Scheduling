#pragma once

#include "interval.hpp"
#include <vector>

// Unweighted greedy (Earliest Finish Time), O(n log n).
// Ignores interval.weight and maximizes count of selected intervals.
ScheduleResult greedy_unweighted(const std::vector<Interval>& intervals);

// Weighted greedy heuristics (for comparison and gap study against DP).
ScheduleResult greedy_weighted_eft(const std::vector<Interval>& intervals);
ScheduleResult greedy_weighted_max_weight(const std::vector<Interval>& intervals);
ScheduleResult greedy_weighted_density(const std::vector<Interval>& intervals);

// Exact Weighted Interval Scheduling via Dynamic Programming:
// 1) O(n log n) using sort by finish + binary search for p(i)
ScheduleResult dp_weighted_nlogn(const std::vector<Interval>& intervals,
                                 std::vector<DPTraceStep>* trace_out = nullptr);

// 2) O(n^2) using sort by finish + linear scan for p(i)
ScheduleResult dp_weighted_n2(const std::vector<Interval>& intervals);

// Bitmask brute-force verifiers (2^n, requires n <= 30).
ScheduleResult bruteforce_unweighted(const std::vector<Interval>& intervals);
ScheduleResult bruteforce_weighted(const std::vector<Interval>& intervals);
