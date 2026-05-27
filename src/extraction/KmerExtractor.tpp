

#include <optional>
#include "KmerExtractor.h"
#include "encoding/Sequence.h"
#include "encoding/Kmer.h"


template <typename SequenceT>
KmerExtractor<SequenceT>::KmerExtractor(SequenceT& sequence):
cursor_(sequence.begin())
{}

template <typename SequenceT>
std::optional<Kmer> KmerExtractor<SequenceT>::extract() 
{
    if (done()) {
        return std::nullopt;
    }

    while (auto base = cursor_.next())
    {
        if (!base) {
            break;
        }
        window_ += *base;
        if (window_.size() == KMER_SIZE) {
            break;
        }
    }
    
    Kmer kmer(window_);
    window_.erase(0, 1);

    return kmer;
}


template <typename SequenceT>
bool KmerExtractor<SequenceT>::done() const
{
    return cursor_.done();
}