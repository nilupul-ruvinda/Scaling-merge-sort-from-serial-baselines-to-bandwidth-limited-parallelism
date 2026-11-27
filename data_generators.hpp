#pragma once

#include <vector>
#include <cstdint>
#include <random>
#include <string>
#include <stdexcept>

enum class DistributionType {
    UNIFORM_RANDOM,
    PRE_SORTED,
    REVERSE_SORTED,
    ORGAN_PIPE,
    DUPLICATE_DENSE
};

inline DistributionType parse_distribution_type(const std::string& dist_str) {
    if (dist_str == "uniform")     return DistributionType::UNIFORM_RANDOM;
    if (dist_str == "sorted")      return DistributionType::PRE_SORTED;
    if (dist_str == "reverse")     return DistributionType::REVERSE_SORTED;
    if (dist_str == "organ_pipe")  return DistributionType::ORGAN_PIPE;
    if (dist_str == "duplicates")  return DistributionType::DUPLICATE_DENSE;
    throw std::invalid_argument("Unknown distribution: " + dist_str);
}

inline void generate_data(std::vector<int64_t>& data, DistributionType type, uint64_t seed = 42) {
    const size_t n = data.size();
    if (n == 0) return;

    std::mt19937_64 rng(seed);

    switch (type) {
        case DistributionType::UNIFORM_RANDOM: {
            std::uniform_int_distribution<int64_t> dist(INT64_MIN, INT64_MAX);
            for (size_t i = 0; i < n; ++i) {
                data[i] = dist(rng);
            }
            break;
        }
        case DistributionType::PRE_SORTED: {
            for (size_t i = 0; i < n; ++i) {
                data[i] = static_cast<int64_t>(i * 2);
            }
            break;
        }
        case DistributionType::REVERSE_SORTED: {
            for (size_t i = 0; i < n; ++i) {
                data[i] = static_cast<int64_t>((n - i) * 2);
            }
            break;
        }
        case DistributionType::ORGAN_PIPE: {
            const size_t mid = n / 2;
            for (size_t i = 0; i < mid; ++i) {
                data[i] = static_cast<int64_t>(i);
            }
            for (size_t i = mid; i < n; ++i) {
                data[i] = static_cast<int64_t>(n - i);
            }
            break;
        }
        case DistributionType::DUPLICATE_DENSE: {
            std::uniform_int_distribution<int64_t> dist(0, 15);
            for (size_t i = 0; i < n; ++i) {
                data[i] = dist(rng);
            }
            break;
        }
    }
}
