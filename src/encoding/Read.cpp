
#include <iostream>
#include <optional>
#include "Read.h"
#include "Kmer.h"
#include "exception/exceptions.h"
#include "normalizer/HpcNormalizer.h"

Read::Read(const std::string& read, KmerExtractor& extractor): 
    extractor_(&extractor) 
{
    size_ = read.size() - KMER_SIZE + 1;
    normalizer_ = HpcNormalizer(read);
}


std::optional<Kmer> Read::next() {
    return extractor_->extract((*this), index_);
}

int Read::at() const {
    return normalizer_.at();
}

bool Read::done() const {
    return normalizer_.done();
}

Kmer Read::window(int size) 
{
    return Kmer(normalizer_.extract(size));
}

