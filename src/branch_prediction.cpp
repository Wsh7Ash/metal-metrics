#include <benchmark/benchmark.h>
#include <vector>
#include <algorithm>
#include <random>

static void BM_BranchPrediction_Unsorted(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<int> data(size);
    std::mt19937 gen(42);
    std::uniform_int_distribution<int> dist(0, 255);

    for(auto& val : data) {
        val = dist(gen);
    }

    for (auto _ : state) {
        long long sum = 0;
        for (int val : data) {
            // Unpredictable branch
            if (val >= 128) {
                sum += val;
            }
        }
        benchmark::DoNotOptimize(sum);
    }
}
BENCHMARK(BM_BranchPrediction_Unsorted)->Range(8, 8 << 20);

static void BM_BranchPrediction_Sorted(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<int> data(size);
    std::mt19937 gen(42);
    std::uniform_int_distribution<int> dist(0, 255);

    for(auto& val : data) {
        val = dist(gen);
    }
    
    // Sort the data! The branch predictor will now easily predict the outcome.
    std::sort(data.begin(), data.end());

    for (auto _ : state) {
        long long sum = 0;
        for (int val : data) {
            // Predictable branch
            if (val >= 128) {
                sum += val;
            }
        }
        benchmark::DoNotOptimize(sum);
    }
}
BENCHMARK(BM_BranchPrediction_Sorted)->Range(8, 8 << 20);

static void BM_BranchPrediction_Branchless(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<int> data(size);
    std::mt19937 gen(42);
    std::uniform_int_distribution<int> dist(0, 255);

    for(auto& val : data) {
        val = dist(gen);
    }

    for (auto _ : state) {
        long long sum = 0;
        for (int val : data) {
            // Branchless equivalent using a bitmask trick or arithmetic
            sum += val * (val >= 128);
        }
        benchmark::DoNotOptimize(sum);
    }
}
BENCHMARK(BM_BranchPrediction_Branchless)->Range(8, 8 << 20);
