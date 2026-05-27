#pragma once

#include <iostream>
#include <optional>

#include "input/InMemorySource.h"

class HpcNormalizer {
    public:
        explicit HpcNormalizer(const InMemorySource& source);
        bool done() const;
        std::optional<char> next();
        HpcNormalizer begin();

    private:
        std::optional<char> prev_;
        InMemorySource source_;
};