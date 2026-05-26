
#pragma once
#include <iostream>
#include <optional>

class Sequence;
class Kmer;


template <typename SequenceT>
class KmerExtractor {
    public: 
        explicit KmerExtractor(SequenceT& sequence);

        virtual std::optional<Kmer> extract();
    
    private:
        typename SequenceT::cursor_type cursor_;
        std::string window_;
};

#include "KmerExtractor.tpp"