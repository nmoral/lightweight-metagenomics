
#pragma once
#include <optional>

class Read;
class Kmer;


class KmerExtractor {
    public: 
        explicit KmerExtractor();

        virtual std::optional<Kmer> extract(Read& read, int& at);
};