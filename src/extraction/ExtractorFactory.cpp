
#include "ExtractorFactory.h"
#include "KmerExtractor.h"


std::unique_ptr<KmerExtractor<Sequence>> createExtractor(Sequence& seq) {
    return std::make_unique<KmerExtractor<Sequence>>(seq);
}