#include <benchmark/benchmark.h>
#include <vector>
#include <memory>
#include <memory_resource>

struct Node {
    int data;
    Node* next;
    Node(int d) : data(d), next(nullptr) {}
};

static void BM_Memory_StandardNew(benchmark::State& state) {
    size_t numNodes = state.range(0);
    for (auto _ : state) {
        std::vector<Node*> nodes;
        nodes.reserve(numNodes);
        for (size_t i = 0; i < numNodes; ++i) {
            nodes.push_back(new Node(i));
        }

        // Cleanup
        for (Node* n : nodes) {
            delete n;
        }
    }
}
BENCHMARK(BM_Memory_StandardNew)->Range(8, 8 << 12);

static void BM_Memory_PMR_Monotonic(benchmark::State& state) {
    size_t numNodes = state.range(0);
    
    for (auto _ : state) {
        // Allocate a large enough buffer on the stack (or use heap if very large)
        // Here we just use the default resource for the monotonic buffer backing,
        // but the allocations themselves will be extremely fast.
        std::pmr::monotonic_buffer_resource pool;
        std::pmr::polymorphic_allocator<Node> alloc(&pool);

        std::vector<Node*> nodes;
        nodes.reserve(numNodes);
        for (size_t i = 0; i < numNodes; ++i) {
            Node* n = alloc.allocate(1);
            alloc.construct(n, i);
            nodes.push_back(n);
        }

        // Cleanup: We do not need to delete individual nodes! The pool clears itself.
        // This is a massive performance win.
    }
}
BENCHMARK(BM_Memory_PMR_Monotonic)->Range(8, 8 << 12);
