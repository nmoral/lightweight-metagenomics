#pragma once

#include <iostream>
#include <optional>
#include "Kmer.h"
#include "extraction/KmerExtractor.h"
#include "input/InMemorySource.h"
#include "normalizer/HpcNormalizer.h"

class Sequence {
    public:
        using cursor_type = HpcNormalizer;

        explicit Sequence(const InMemorySource& source);
        cursor_type begin();
        
    private:
        InMemorySource source_;
};