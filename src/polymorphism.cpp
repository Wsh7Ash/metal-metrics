#include <benchmark/benchmark.h>
#include <vector>
#include <memory>

// ---------------------------------------------------------
// Runtime Polymorphism (Virtual Functions)
// ---------------------------------------------------------
class BaseVirtual {
public:
    virtual ~BaseVirtual() = default;
    virtual void doWork(int& val) const = 0;
};

class DerivedVirtualA : public BaseVirtual {
public:
    void doWork(int& val) const override {
        val += 1;
    }
};

class DerivedVirtualB : public BaseVirtual {
public:
    void doWork(int& val) const override {
        val *= 2;
    }
};

static void BM_Polymorphism_Virtual(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<std::unique_ptr<BaseVirtual>> objects;
    for (size_t i = 0; i < size; ++i) {
        if (i % 2 == 0) objects.push_back(std::make_unique<DerivedVirtualA>());
        else objects.push_back(std::make_unique<DerivedVirtualB>());
    }

    int value = 0;
    for (auto _ : state) {
        for (const auto& obj : objects) {
            obj->doWork(value);
        }
        benchmark::DoNotOptimize(value);
    }
}
BENCHMARK(BM_Polymorphism_Virtual)->Range(8, 8 << 12);

// ---------------------------------------------------------
// Compile-Time Polymorphism (CRTP)
// ---------------------------------------------------------
template <typename Derived>
class BaseCRTP {
public:
    void doWork(int& val) const {
        static_cast<const Derived*>(this)->doWorkImpl(val);
    }
};

class DerivedCRTPA : public BaseCRTP<DerivedCRTPA> {
public:
    void doWorkImpl(int& val) const {
        val += 1;
    }
};

class DerivedCRTPB : public BaseCRTP<DerivedCRTPB> {
public:
    void doWorkImpl(int& val) const {
        val *= 2;
    }
};

template <typename T>
void executeCRTP(const std::vector<T>& objects, int& value) {
    for (const auto& obj : objects) {
        obj.doWork(value);
    }
}

static void BM_Polymorphism_CRTP(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<DerivedCRTPA> objectsA(size / 2);
    std::vector<DerivedCRTPB> objectsB(size / 2);

    int value = 0;
    for (auto _ : state) {
        // With CRTP, we typically process homogeneous collections, 
        // which avoids vtable lookups and allows aggressive inlining.
        executeCRTP(objectsA, value);
        executeCRTP(objectsB, value);
        benchmark::DoNotOptimize(value);
    }
}
BENCHMARK(BM_Polymorphism_CRTP)->Range(8, 8 << 12);
