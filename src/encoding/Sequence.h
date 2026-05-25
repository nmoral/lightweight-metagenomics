#pragma once

#include <iostream>
#include <optional>
#include "Kmer.h"
#include "extraction/KmerExtractor.h"
#include "normalizer/HpcNormalizer.h"

class Sequence {
    public:
        explicit Sequence(const std::string& read, KmerExtractor& extractor);
        std::optional<Kmer> next();
        int at() const;
        bool done() const;
        Kmer window(int size);
        
    private:
        int size_ = 0;
        int index_ = 0;
        KmerExtractor* extractor_;
        HpcNormalizer normalizer_;
};