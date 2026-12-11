#include "algorithms.hpp"

#include <algorithm>
#include <cstdint>
#include <stdexcept>

namespace {

template <typename Comparator>
ScheduleResult greedy_by_order(const std::vector<Interval>& intervals, Comparator comp, bool count_only) {
    ScheduleResult res;
    if (intervals.empty()) return res;

    std::vector<Interval> sorted = intervals;
    std::sort(sorted.begin(), sorted.end(), comp);

    std::vector<Interval> selected;
    selected.reserve(sorted.size());

    for (const auto& cand : sorted) {
        bool ok = true;
        for (const auto& picked : selected) {
            if (!intervals_compatible(cand, picked)) {
                ok = false;
                break;
            }
        }
        if (ok) {
            selected.push_back(cand);
            res.chosen_ids.push_back(cand.id);
            res.total_weight += (count_only ? 1LL : cand.weight);
            res.count += 1;
        }
    }
    return res;
}

} // namespace

ScheduleResult greedy_unweighted(const std::vector<Interval>& intervals) {
    ScheduleResult res;
    if (intervals.empty()) return res;

    std::vector<Interval> sorted = intervals;
    std::sort(sorted.begin(), sorted.end(), [](const Interval& a, const Interval& b) {
        if (a.finish != b.finish) return a.finish < b.finish;
        if (a.start != b.start) return a.start < b.start;
        return a.id < b.id;
    });

    long long last_finish = 0;
    bool has_picked = false;
    for (const auto& iv : sorted) {
        if (!has_picked || iv.start >= last_finish) {
            res.chosen_ids.push_back(iv.id);
            res.total_weight += 1;
            res.count += 1;
            last_finish = iv.finish;
            has_picked = true;
        }
    }
    return res;
}

ScheduleResult greedy_weighted_eft(const std::vector<Interval>& intervals) {
    ScheduleResult res;
    if (intervals.empty()) return res;

    std::vector<Interval> sorted = intervals;
    std::sort(sorted.begin(), sorted.end(), [](const Interval& a, const Interval& b) {
        if (a.finish != b.finish) return a.finish < b.finish;
        if (a.weight != b.weight) return a.weight > b.weight;
        return a.id < b.id;
    });

    long long last_finish = 0;
    bool has_picked = false;
    for (const auto& iv : sorted) {
        if (!has_picked || iv.start >= last_finish) {
            res.chosen_ids.push_back(iv.id);
            res.total_weight += iv.weight;
            res.count += 1;
            last_finish = iv.finish;
            has_picked = true;
        }
    }
    return res;
}

ScheduleResult greedy_weighted_max_weight(const std::vector<Interval>& intervals) {
    return greedy_by_order(
        intervals,
        [](const Interval& a, const Interval& b) {
            if (a.weight != b.weight) return a.weight > b.weight;
            if (a.finish != b.finish) return a.finish < b.finish;
            return a.id < b.id;
        },
        false);
}

ScheduleResult greedy_weighted_density(const std::vector<Interval>& intervals) {
    return greedy_by_order(
        intervals,
        [](const Interval& a, const Interval& b) {
            long long len_a = std::max(1LL, a.finish - a.start);
            long long len_b = std::max(1LL, b.finish - b.start);
            // Cross-multiply to avoid floating-point inaccuracy: w_a / len_a > w_b / len_b
            __int128 lhs = static_cast<__int128>(a.weight) * static_cast<__int128>(len_b);
            __int128 rhs = static_cast<__int128>(b.weight) * static_cast<__int128>(len_a);
            if (lhs != rhs) return lhs > rhs;
            if (a.weight != b.weight) return a.weight > b.weight;
            return a.id < b.id;
        },
        false);
}

ScheduleResult dp_weighted_nlogn(const std::vector<Interval>& intervals,
                                 std::vector<DPTraceStep>* trace_out) {
    ScheduleResult res;
    if (trace_out) trace_out->clear();
    int n = static_cast<int>(intervals.size());
    if (n == 0) return res;

    std::vector<Interval> sorted = intervals;
    std::sort(sorted.begin(), sorted.end(), [](const Interval& a, const Interval& b) {
        if (a.finish != b.finish) return a.finish < b.finish;
        if (a.start != b.start) return a.start < b.start;
        return a.id < b.id;
    });

    std::vector<long long> finishes(n);
    for (int i = 0; i < n; ++i) {
        finishes[i] = sorted[i].finish;
    }

    std::vector<int> p(n, -1);
    std::vector<long long> dp(n, 0);
    std::vector<bool> take(n, false);

    for (int i = 0; i < n; ++i) {
        // Find largest j < i with finishes[j] <= sorted[i].start
        auto it = std::upper_bound(finishes.begin(), finishes.begin() + i, sorted[i].start);
        int idx = static_cast<int>(it - finishes.begin());
        p[i] = (idx > 0) ? (idx - 1) : -1;

        long long opt_skip = (i > 0) ? dp[i - 1] : 0;
        long long opt_take = sorted[i].weight + (p[i] >= 0 ? dp[p[i]] : 0);

        if (opt_take > opt_skip) {
            dp[i] = opt_take;
            take[i] = true;
        } else {
            dp[i] = opt_skip;
            take[i] = false;
        }

        if (trace_out) {
            trace_out->push_back(DPTraceStep{
                i, sorted[i].id, sorted[i].start, sorted[i].finish,
                sorted[i].weight, p[i], dp[i], take[i]
            });
        }
    }

    res.total_weight = dp[n - 1];
    int cur = n - 1;
    while (cur >= 0) {
        if (take[cur]) {
            res.chosen_ids.push_back(sorted[cur].id);
            res.count += 1;
            cur = p[cur];
        } else {
            --cur;
        }
    }
    std::reverse(res.chosen_ids.begin(), res.chosen_ids.end());
    return res;
}

ScheduleResult dp_weighted_n2(const std::vector<Interval>& intervals) {
    ScheduleResult res;
    int n = static_cast<int>(intervals.size());
    if (n == 0) return res;

    std::vector<Interval> sorted = intervals;
    std::sort(sorted.begin(), sorted.end(), [](const Interval& a, const Interval& b) {
        if (a.finish != b.finish) return a.finish < b.finish;
        if (a.start != b.start) return a.start < b.start;
        return a.id < b.id;
    });

    std::vector<int> p(n, -1);
    std::vector<long long> dp(n, 0);
    std::vector<bool> take(n, false);

    for (int i = 0; i < n; ++i) {
        for (int j = i - 1; j >= 0; --j) {
            if (sorted[j].finish <= sorted[i].start) {
                p[i] = j;
                break;
            }
        }
        long long opt_skip = (i > 0) ? dp[i - 1] : 0;
        long long opt_take = sorted[i].weight + (p[i] >= 0 ? dp[p[i]] : 0);
        if (opt_take > opt_skip) {
            dp[i] = opt_take;
            take[i] = true;
        } else {
            dp[i] = opt_skip;
            take[i] = false;
        }
    }

    res.total_weight = dp[n - 1];
    int cur = n - 1;
    while (cur >= 0) {
        if (take[cur]) {
            res.chosen_ids.push_back(sorted[cur].id);
            res.count += 1;
            cur = p[cur];
        } else {
            --cur;
        }
    }
    std::reverse(res.chosen_ids.begin(), res.chosen_ids.end());
    return res;
}

static ScheduleResult bruteforce_impl(const std::vector<Interval>& intervals, bool count_only) {
    int n = static_cast<int>(intervals.size());
    if (n > 30) {
        throw std::invalid_argument("Bitmask brute-force requires n <= 30");
    }
    ScheduleResult best;
    if (n == 0) return best;

    std::vector<uint32_t> conflict(n, 0);
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (!intervals_compatible(intervals[i], intervals[j])) {
                conflict[i] |= (1U << j);
                conflict[j] |= (1U << i);
            }
        }
    }

    uint32_t best_mask = 0;
    long long best_val = 0;

    if (n <= 20) {
        uint32_t total_masks = (1U << n);
        std::vector<uint8_t> valid(total_masks, 0);
        std::vector<long long> val(total_masks, 0);
        valid[0] = 1;
        val[0] = 0;

        for (uint32_t mask = 1; mask < total_masks; ++mask) {
            uint32_t lsb = mask & (~mask + 1U);
            int bit = __builtin_ctz(lsb);
            uint32_t prev = mask ^ lsb;
            if (valid[prev] && (prev & conflict[bit]) == 0) {
                valid[mask] = 1;
                long long w = val[prev] + (count_only ? 1LL : intervals[bit].weight);
                val[mask] = w;
                if (w > best_val) {
                    best_val = w;
                    best_mask = mask;
                }
            }
        }
    } else {
        // Direct bitmask enumeration for 21 <= n <= 30 without allocating 2^n array
        uint32_t total_masks = (1U << n);
        for (uint32_t mask = 1; mask < total_masks; ++mask) {
            bool ok = true;
            long long w = 0;
            uint32_t tmp = mask;
            while (tmp) {
                int bit = __builtin_ctz(tmp);
                if ((mask & conflict[bit]) != 0) {
                    ok = false;
                    break;
                }
                w += (count_only ? 1LL : intervals[bit].weight);
                tmp &= (tmp - 1U);
            }
            if (ok && w > best_val) {
                best_val = w;
                best_mask = mask;
            }
        }
    }

    best.total_weight = best_val;
    for (int i = 0; i < n; ++i) {
        if (best_mask & (1U << i)) {
            best.chosen_ids.push_back(intervals[i].id);
            best.count += 1;
        }
    }
    return best;
}

ScheduleResult bruteforce_unweighted(const std::vector<Interval>& intervals) {
    return bruteforce_impl(intervals, true);
}

ScheduleResult bruteforce_weighted(const std::vector<Interval>& intervals) {
    return bruteforce_impl(intervals, false);
}
