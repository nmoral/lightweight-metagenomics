#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_template_test_macros.hpp>

#include <iostream>

#include "encoding/Sequence.h"
#include "input/InMemorySource.h"
#include "normalizer/HpcNormalizer.h"



TEST_CASE("Extraction valid read", "[extractor]") {
    SECTION("ENCODING CORRECT READ") {
        Sequence s(InMemorySource("TCG"));

        HpcNormalizer normalizer = s.begin();
        
        auto base = normalizer.next();
        REQUIRE(base == 'T');
        REQUIRE(base == s.begin().next());
    }
}