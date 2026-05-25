

#include <optional>
#include "KmerExtractor.h"
#include "encoding/Sequence.h"
#include "encoding/Kmer.h"

KmerExtractor::KmerExtractor() {}

std::optional<Kmer> KmerExtractor::extract(Sequence& read, int& at) 
{
    Kmer k = read.window(KMER_SIZE);
    ++at;

     if (k.valid() ) {
        return k;
    }

    if (read.done()) {
        return std::nullopt;
    }

    return read.next();
}