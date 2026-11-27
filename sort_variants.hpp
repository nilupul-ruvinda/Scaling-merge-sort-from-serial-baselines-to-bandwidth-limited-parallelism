#pragma once

#include <cstdint>
#include <vector>

// Empirical threshold: switch to std::sort for subproblems <= 64 elements
constexpr size_t SERIAL_LEAF_CUTOFF = 64;

// Variant 1: Optimized Serial Merge Sort
void serial_merge_sort(int64_t* arr, int64_t* aux, size_t left, size_t right);

// Variant 2: Task-Parallel Divide with Serial Merge
void omp_divide_merge_sort(int64_t* arr, int64_t* aux, size_t left, size_t right, int depth);

// Variant 3: Work-Efficient Dual Binary-Search Parallel Merge
void omp_blelloch_merge_sort(int64_t* arr, int64_t* aux, size_t left, size_t right, int depth);
