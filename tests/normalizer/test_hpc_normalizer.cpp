#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_template_test_macros.hpp>

#include "exception/exceptions.h"
#include "normalizer/HpcNormalizer.h"
#include "input/InMemorySource.h"

TEST_CASE("Normalizer", "[Normalizer]") {
    SECTION("Normalizing source") {
        HpcNormalizer h(InMemorySource("TTCG"));

        REQUIRE(h.next() == 'T');
        REQUIRE(h.next() == 'C');
        REQUIRE(h.next() == 'G');
        REQUIRE_FALSE(h.next());

        auto base = h.begin().next();
        
        REQUIRE(base == 'T');
        REQUIRE(h.begin().next() == base);
    }
    SECTION("Normalizing empty source") {
        HpcNormalizer h(InMemorySource(""));

        REQUIRE_FALSE(h.next());
    }
    SECTION("Normalizing string with homopolymere at end") {
        HpcNormalizer h(InMemorySource("TT"));

        REQUIRE(h.next() == 'T');
        REQUIRE_FALSE(h.next());

    }
}