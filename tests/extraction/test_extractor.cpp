#include <catch2/catch_test_macros.hpp>

#include "encoding/Sequence.h"
#include "extraction/KmerExtractor.h"
#include "extraction/ExtractorFactory.h"

TEST_CASE("Test Extractor", "[extractor]") {
    SECTION("Create Extractor") {
        Sequence s(InMemorySource("ATCG"));
        auto e = createExtractor(s);

        std::optional<Kmer> k = e->extract();

        REQUIRE(k->valid());
        REQUIRE(k->value() == 3);

        k = e->extract();
        Kmer k1("TC");

        k1.valid();

        REQUIRE(k->valid());
        REQUIRE(k == k1);

    }
}