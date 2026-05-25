
#pragma once
#include <optional>

class Sequence;
class Kmer;


class KmerExtractor {
    public: 
        explicit KmerExtractor();

        virtual std::optional<Kmer> extract(Sequence& read, int& at);
};