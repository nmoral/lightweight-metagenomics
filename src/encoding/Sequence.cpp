
#include <iostream>
#include <optional>
#include "Sequence.h"
#include "Kmer.h"
#include "exception/exceptions.h"
#include "normalizer/HpcNormalizer.h"

Sequence::Sequence(const std::string& read, KmerExtractor& extractor): 
    extractor_(&extractor) 
{
    normalizer_ = HpcNormalizer(read);
}


std::optional<Kmer> Sequence::next() {
    return extractor_->extract((*this), index_);
}

int Sequence::at() const {
    return normalizer_.at();
}

bool Sequence::done() const {
    return normalizer_.done();
}

Kmer Sequence::window(int size) 
{
    return Kmer(normalizer_.extract(size));
}

