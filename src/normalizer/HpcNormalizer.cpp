
#include <iostream>
#include "HpcNormalizer.h"
#include "input/InMemorySource.h"

HpcNormalizer::HpcNormalizer(const InMemorySource& source):
    source_(source)
    {}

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

bool HpcNormalizer::done() const
{
    return source_.done();
}