#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_template_test_macros.hpp>

#include "exception/exceptions.h"
#include "normalizer/HpcNormalizer.h"


TEST_CASE("Read normalizer", "[Read][Normalizer]") {
    SECTION("Normalizing read") {
        HpcNormalizer h("AATCG");


        REQUIRE(h.extract(2) == "AT");
        REQUIRE(h.at() == 3);
        REQUIRE(h.extract(2) == "TC");
        REQUIRE(h.extract(2) == "CG");
        REQUIRE(h.extract(2) == "G");
        REQUIRE(h.extract(2) == "G");
        REQUIRE(h.at() == 5);
        REQUIRE(h.done());
    }
}