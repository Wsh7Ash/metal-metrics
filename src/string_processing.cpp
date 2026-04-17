#include <benchmark/benchmark.h>
#include <string>
#include <string_view>

// ---------------------------------------------------------
// String processing: Copying vs View
// ---------------------------------------------------------

// Pass by value (causes allocation if string is larger than SSO - Small String Optimization buffer)
void processStringValue(std::string s) {
    benchmark::DoNotOptimize(s.length());
}

// Pass by const reference (no allocation, just pointer indirection)
void processStringRef(const std::string& s) {
    benchmark::DoNotOptimize(s.length());
}

// Pass by string_view (fastest, lightweight struct containing pointer + size)
void processStringView(std::string_view s) {
    benchmark::DoNotOptimize(s.length());
}

static void BM_String_PassByValue(benchmark::State& state) {
    // 32 characters, usually defeats Small String Optimization (SSO) on modern stdlibs
    std::string data = "This is a relatively long string that will defeat SSO."; 
    for (auto _ : state) {
        processStringValue(data);
    }
}
BENCHMARK(BM_String_PassByValue);

static void BM_String_PassByConstRef(benchmark::State& state) {
    std::string data = "This is a relatively long string that will defeat SSO."; 
    for (auto _ : state) {
        processStringRef(data);
    }
}
BENCHMARK(BM_String_PassByConstRef);

static void BM_String_PassByStringView(benchmark::State& state) {
    std::string data = "This is a relatively long string that will defeat SSO."; 
    for (auto _ : state) {
        processStringView(data);
    }
}
BENCHMARK(BM_String_PassByStringView);

static void BM_String_Substring_Copy(benchmark::State& state) {
    std::string data = "This is a relatively long string that will defeat SSO."; 
    for (auto _ : state) {
        std::string sub = data.substr(10, 20); // Allocates new string
        benchmark::DoNotOptimize(sub);
    }
}
BENCHMARK(BM_String_Substring_Copy);

static void BM_String_Substring_View(benchmark::State& state) {
    std::string data = "This is a relatively long string that will defeat SSO."; 
    std::string_view view = data;
    for (auto _ : state) {
        std::string_view sub = view.substr(10, 20); // Just pointer math
        benchmark::DoNotOptimize(sub);
    }
}
BENCHMARK(BM_String_Substring_View);
