
#include <iostream>
#include "HpcNormalizer.h"
#include "input/InMemorySource.h"

HpcNormalizer::HpcNormalizer(const std::string& read):
    read_(read),
    read_size_((int) read.size())
{
}


HpcNormalizer::HpcNormalizer(const InMemorySource& source):
    source_(source)
    {}

HpcNormalizer::HpcNormalizer()
{
}

std::string HpcNormalizer::extract(const int size)
{
    if (done()) {
        return kmer_;
    }
    
    while (kmer_.size() < (size_t) size && !done()) {
        char val = read_[pos_];
        if (val == prev_) {
            ++pos_;
            continue;
        }
        kmer_ += val;
        if (val != prev_) {
            prev_ = val;
        }
        ++pos_;
    }
    std::string local = kmer_;
    kmer_ = kmer_.substr(1, size - 1);
    
    return local;
}

bool HpcNormalizer::done() const {
    return pos_ == read_size_;
}

int HpcNormalizer::at() const 
{
    return pos_;
}

std::optional<char> HpcNormalizer::next()
{
    auto base = source_.next();
    if (!base) {
        return std::nullopt;
    }

    if (base == prev_) {
        return next();
    }

    prev_ = base;

    return base;
}

HpcNormalizer HpcNormalizer::begin()
{
    return HpcNormalizer(source_.begin());
}