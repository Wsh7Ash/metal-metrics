#include <benchmark/benchmark.h>
#include <vector>
#include <numeric>

// ---------------------------------------------------------
// Structure of Arrays (SoA) vs Array of Structures (AoS)
// ---------------------------------------------------------

struct PointAoS {
    float x, y, z, w;
};

struct PointSoA {
    std::vector<float> x, y, z, w;
};

static void BM_AoS_Update(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<PointAoS> points(size, {1.0f, 2.0f, 3.0f, 4.0f});

    for (auto _ : state) {
        for (auto& p : points) {
            p.x += 1.0f;
            p.y += 1.0f;
            // Z and W are not accessed (simulating partial access)
        }
        benchmark::DoNotOptimize(points);
    }
}
BENCHMARK(BM_AoS_Update)->Range(8, 8 << 20);

static void BM_SoA_Update(benchmark::State& state) {
    size_t size = state.range(0);
    PointSoA points;
    points.x.assign(size, 1.0f);
    points.y.assign(size, 2.0f);
    points.z.assign(size, 3.0f);
    points.w.assign(size, 4.0f);

    for (auto _ : state) {
        for (size_t i = 0; i < size; ++i) {
            points.x[i] += 1.0f;
            points.y[i] += 1.0f;
            // Z and W are not accessed, they reside in different memory arrays!
        }
        benchmark::DoNotOptimize(points);
    }
}
BENCHMARK(BM_SoA_Update)->Range(8, 8 << 20);

// ---------------------------------------------------------
// Matrix Multiplication (Naive vs Cache-Tiled)
// ---------------------------------------------------------
static void BM_MatrixMult_Naive(benchmark::State& state) {
    size_t N = state.range(0);
    std::vector<float> A(N * N, 1.0f);
    std::vector<float> B(N * N, 2.0f);
    std::vector<float> C(N * N, 0.0f);

    for (auto _ : state) {
        for (size_t i = 0; i < N; ++i) {
            for (size_t j = 0; j < N; ++j) {
                float sum = 0.0f;
                for (size_t k = 0; k < N; ++k) {
                    sum += A[i * N + k] * B[k * N + j];
                }
                C[i * N + j] = sum;
            }
        }
        benchmark::DoNotOptimize(C);
    }
}
BENCHMARK(BM_MatrixMult_Naive)->Arg(256)->Arg(512);

static void BM_MatrixMult_Tiled(benchmark::State& state) {
    size_t N = state.range(0);
    std::vector<float> A(N * N, 1.0f);
    std::vector<float> B(N * N, 2.0f);
    std::vector<float> C(N * N, 0.0f);
    size_t blockSize = 32; // cache tile size

    for (auto _ : state) {
        for (size_t i = 0; i < N; i += blockSize) {
            for (size_t j = 0; j < N; j += blockSize) {
                for (size_t k = 0; k < N; k += blockSize) {
                    for (size_t ii = i; ii < std::min(i + blockSize, N); ++ii) {
                        for (size_t jj = j; jj < std::min(j + blockSize, N); ++jj) {
                            float sum = 0.0f;
                            for (size_t kk = k; kk < std::min(k + blockSize, N); ++kk) {
                                sum += A[ii * N + kk] * B[kk * N + jj];
                            }
                            C[ii * N + jj] += sum;
                        }
                    }
                }
            }
        }
        benchmark::DoNotOptimize(C);
    }
}
BENCHMARK(BM_MatrixMult_Tiled)->Arg(256)->Arg(512);
