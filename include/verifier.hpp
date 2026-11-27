#pragma once

#include <vector>
#include <cstdint>
#include <algorithm>
#include <numeric>
#include <iostream>

struct ValidationResult {
    bool is_sorted;
    bool checksum_match;
};

inline ValidationResult verify_results(const std::vector<int64_t>& sorted_arr, 
                                      std::vector<int64_t> reference_arr) {
    ValidationResult res;
    
    // 1. Sorted invariant: A[i] <= A[i+1]
    res.is_sorted = std::is_sorted(sorted_arr.begin(), sorted_arr.end());

    // 2. Multiset checksum parity against std::sort
    std::sort(reference_arr.begin(), reference_arr.end());
    
    uint64_t sum_sorted = 0, xor_sorted = 0;
    uint64_t sum_ref = 0, xor_ref = 0;

    for (size_t i = 0; i < sorted_arr.size(); ++i) {
        sum_sorted += static_cast<uint64_t>(sorted_arr[i]);
        xor_sorted ^= static_cast<uint64_t>(sorted_arr[i]);
        
        sum_ref += static_cast<uint64_t>(reference_arr[i]);
        xor_ref ^= static_cast<uint64_t>(reference_arr[i]);
    }

    res.checksum_match = (sum_sorted == sum_ref) && (xor_sorted == xor_ref);
    return res;
}
