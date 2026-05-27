// src/mains/main_benchmark.cpp
#include <benchmark/benchmark.h>
#include <string>
#include <random>
#include "encoding/Sequence.h"
#include "extraction/ExtractorFactory.h"
#include "input/InMemorySource.h"

// --- Générateur de reads synthétiques ---
static std::string generate_read(int length, float error_rate = 0.0) {
    const std::string nucleotides = "ACGT";

    std::mt19937 gen(42);  // seed fixe — résultats reproductibles
    std::uniform_real_distribution<float> dist(0.0, 1.0);
    std::uniform_int_distribution<int>    nuc(0, 3);

    std::string read;
    read.reserve(length);

    for (int i = 0; i < length; i++) {
        if (dist(gen) < error_rate && !read.empty()) {
            read += read.back();
        } else {
            read += nucleotides[nuc(gen)];
        }
    }

    return read;
}

// Reads générés une seule fois
static const std::string PERFECT_READ  = generate_read(1000, 0.0);
static const std::string NANOPORE_READ = generate_read(1000, 0.05);  // 5% erreurs

// --- Benchmarks ---

static void BM_Perfect_Read(benchmark::State& state) {
    Sequence s = Sequence(InMemorySource(PERFECT_READ));
    for (auto _ : state) {
        auto extractor = createExtractor(s);
        int count = 0;
        while (!extractor->done()) {
            extractor->extract();
            ++count;
        }
        state.counters["raw_len"]  = PERFECT_READ.size();
        state.counters["kmers"]  = count;
    }
}

static void BM_Nanopore_Read(benchmark::State& state) {
    Sequence s = Sequence(InMemorySource(NANOPORE_READ));
    for (auto _ : state) {
        auto extractor = createExtractor(s);
        int count = 0;
        while (!extractor->done()) {
            extractor->extract();
            ++count;
        }
        state.counters["raw_len"]  = NANOPORE_READ.size();
        state.counters["kmers"]  = count;
    }
}

BENCHMARK(BM_Perfect_Read);
BENCHMARK(BM_Nanopore_Read);

BENCHMARK_MAIN();