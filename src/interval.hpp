#pragma once

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct Interval {
    int id;
    long long start;
    long long finish;
    long long weight;
};

struct ScheduleResult {
    long long total_weight = 0;
    int count = 0;
    std::vector<int> chosen_ids;
};

struct DPTraceStep {
    int index;
    int id;
    long long start;
    long long finish;
    long long weight;
    int p_index;
    long long dp_value;
    bool taken;
};

inline bool intervals_compatible(const Interval& a, const Interval& b) {
    return a.finish <= b.start || b.finish <= a.start;
}

inline std::vector<Interval> load_intervals_csv(const std::string& filepath) {
    std::ifstream in(filepath);
    if (!in.is_open()) {
        throw std::runtime_error("Cannot open CSV file: " + filepath);
    }
    std::vector<Interval> items;
    std::string line;
    int line_no = 0;
    while (std::getline(in, line)) {
        ++line_no;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        // Skip header row if non-numeric
        if (line_no == 1 && (line.find("id") != std::string::npos || line.find("start") != std::string::npos)) {
            continue;
        }
        std::stringstream ss(line);
        std::string c1, c2, c3, c4;
        if (!std::getline(ss, c1, ',') || !std::getline(ss, c2, ',') || !std::getline(ss, c3, ',')) {
            throw std::runtime_error("Malformed CSV row at line " + std::to_string(line_no));
        }
        Interval iv;
        iv.id = std::stoi(c1);
        iv.start = std::stoll(c2);
        iv.finish = std::stoll(c3);
        if (std::getline(ss, c4, ',') && !c4.empty()) {
            iv.weight = std::stoll(c4);
        } else {
            iv.weight = 1;
        }
        if (iv.finish <= iv.start) {
            throw std::runtime_error("Invalid interval (finish <= start) at line " + std::to_string(line_no));
        }
        items.push_back(iv);
    }
    return items;
}
