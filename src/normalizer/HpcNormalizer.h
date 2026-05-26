#pragma once

#include <iostream>
#include <optional>

#include "input/InMemorySource.h"

class HpcNormalizer {
    public:
        explicit HpcNormalizer(const std::string& read);
        explicit HpcNormalizer(const InMemorySource& source);
        explicit HpcNormalizer();
        std::string extract(const int size);
        bool done() const;
        int at() const;
        std::optional<char> next();
        HpcNormalizer begin();

    private:
        std::string read_;
        int read_size_;
        int pos_ = 0;
        std::optional<char> prev_;
        std::string kmer_ = "";
        InMemorySource source_;
};