
#include "ExtractorFactory.h"
#include "KmerExtractor.h"


std::unique_ptr<KmerExtractor> createExtractor() {
    return std::make_unique<KmerExtractor>();
}