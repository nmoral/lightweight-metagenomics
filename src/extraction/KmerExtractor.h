
#pragma once
#include <iostream>
#include <optional>

class Sequence;
class Kmer;


template <typename SequenceT>
class KmerExtractor {
    public: 
        explicit KmerExtractor(SequenceT& sequence);

        std::optional<Kmer> extract();
        bool done() const;
    
    private:
        typename SequenceT::cursor_type cursor_;
        std::string window_;
};

#include "KmerExtractor.tpp"