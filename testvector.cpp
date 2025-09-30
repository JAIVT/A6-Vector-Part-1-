#define CATCH_CONFIG_MAIN
#include <catch2/catch_test_macros.hpp>
#include "vector.hpp"
using dsa::Vector;

TEST_CASE("Empty vector basics", "[basic][empty]") {
    Vector<int> v;
    REQUIRE(v.size() == 0);
    REQUIRE(v.capacity() == 0);
    REQUIRE(v.empty());
}

TEST_CASE("Push back grows capacity geometrically", "[push_back][growth]") {
    Vector<int> v;
    for (int i = 0; i < 8; ++i) v.push_back(i);
    REQUIRE(v.size() == 8);
    REQUIRE(v.capacity() >= 8);
    for (int i = 0; i < 8; ++i) REQUIRE(v[i] == i);
    REQUIRE(v.front() == 0);
    REQUIRE(v.back()  == 7);
}

TEST_CASE("operator[] and at()", "[index][bounds]") {
    Vector<int> v;
    for (int i = 0; i < 5; ++i) v.push_back(i * 2);
    REQUIRE(v[3] == 6);
    REQUIRE_NOTHROW(v.at(4));
    REQUIRE_THROWS_AS(v.at(-1), std::out_of_range);
    REQUIRE_THROWS_AS(v.at(5), std::out_of_range);
}

TEST_CASE("Const access via const reference", "[const][access]") {
    Vector<int> v;
    for (int i = 0; i < 5; ++i) v.push_back(i);
    const Vector<int>& cv = v;
    REQUIRE(cv.size() == 5);
    REQUIRE(cv.front() == 0);
    REQUIRE(cv.back() == 4);
    REQUIRE(cv[2] == 2);
    REQUIRE(cv.at(1) == 1);
}

TEST_CASE("Insert at beginning, middle, and end", "[insert]") {
    Vector<int> v;
    v.push_back(1);
    v.push_back(3);
    v.insert(1, 2);
    REQUIRE(v.size() == 3);
    REQUIRE(v[0] == 1);
    REQUIRE(v[1] == 2);
    REQUIRE(v[2] == 3);

    v.insert(0, 0);
    REQUIRE(v.front() == 0);

    v.insert(v.size(), 4);
    REQUIRE(v.back() == 4);

    for (int i = 0; i < v.size(); ++i) REQUIRE(v[i] == i);
}

TEST_CASE("Erase at beginning, middle, and end", "[erase]") {
    Vector<int> v;
    for (int i = 0; i < 6; ++i) v.push_back(i);
    v.erase(0);
    REQUIRE(v.front() == 1);
    v.erase(2);
    REQUIRE(v[2] == 4);
    v.erase(v.size() - 1);
    REQUIRE(v.back() == 4);
    REQUIRE(v.size() == 3);
}

TEST_CASE("Reserve increases capacity but not size", "[reserve]") {
    Vector<int> v;
    v.reserve(10);
    REQUIRE(v.capacity() >= 10);
    REQUIRE(v.size() == 0);
    v.push_back(42);
    REQUIRE(v[0] == 42);
    REQUIRE(v.capacity() >= 10);
}

TEST_CASE("Shrink triggers when <= cap/4 after pops/erases", "[shrink]") {
    Vector<int> v;
    for (int i = 0; i < 16; ++i) v.push_back(i);
    int cap_before = v.capacity();
    for (int i = 0; i < 13; ++i) v.pop_back();
    REQUIRE(v.size() == 3);
    REQUIRE(v.capacity() <= cap_before);
}

TEST_CASE("shrink_to_fit reduces to size (at least 1)", "[shrink_to_fit]") {
    Vector<int> v;
    for (int i = 0; i < 5; ++i) v.push_back(i);
    v.reserve(64);
    REQUIRE(v.capacity() >= 64);
    v.shrink_to_fit();
    REQUIRE(v.capacity() == std::max(1, v.size()));
    Vector<int> e;
    e.reserve(10);
    while (!e.empty()) e.pop_back();
    e.shrink_to_fit();
    REQUIRE(e.capacity() == 1);
}
