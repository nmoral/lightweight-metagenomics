#pragma once

#include <iostream>
#include <optional>

class HpcNormalizer {
    public:
        explicit HpcNormalizer(const std::string& read);
        explicit HpcNormalizer();
        std::string extract(const int size);
        bool done() const;
        int at() const;

    private:
        std::string read_;
        int read_size_;
        int pos_ = 0;
        std::optional<char> prev_;
        std::string kmer_ = "";
};