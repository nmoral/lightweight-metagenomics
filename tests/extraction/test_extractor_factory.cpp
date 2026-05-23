#include <catch2/catch_test_macros.hpp>

#include "extraction/KmerExtractor.h"
#include "extraction/ExtractorFactory.h"

TEST_CASE("ExtractorFactory", "[factory]") {
    SECTION("Creates NaiveKmerExtractor in NAIVE mode") {
        auto extractor = createExtractor();
        REQUIRE(dynamic_cast<KmerExtractor*>(extractor.get()) != nullptr);
    }
}