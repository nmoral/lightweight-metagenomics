#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_template_test_macros.hpp>

#include "input/InMemorySource.h"

TEST_CASE("In Memory source", "[source][InMemory]") {
    SECTION("Creating in memory source") {
        InMemorySource s("TC");
        
        REQUIRE(s.next() == 'T');
        REQUIRE(s.next() == 'C');
        REQUIRE(!s.next());
    }
    SECTION("Creating empty source") {
        InMemorySource s("");
        
        REQUIRE(!s.next());
    }
    SECTION("reset source") {
        InMemorySource s("ATCG");
        
        auto base = s.next();

        REQUIRE(base == 'A');
        REQUIRE(s.begin().next() == base);
    }
}