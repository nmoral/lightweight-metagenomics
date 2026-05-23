#!/bin/bash
# run_all_benchmarks.sh

DIR=${1:?Usage: ./all_benchmarks.sh <BENCHMARK_RESULT_DIR>}
KMER_SIZE=${2:-31}

echo "==> KMER_SIZE=$KMER_SIZE"
make clean run_benchmark run_memory \
    KMER_SIZE=$KMER_SIZE \
    BENCHMARK_RESULT_DIR=$DIR

echo "==> Done. Generating report..."
make report BENCHMARK_RESULT_DIR=$DIR