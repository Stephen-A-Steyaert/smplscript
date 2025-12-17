/*

    smplscript, A Simple Scripting Language for Beginners
    Copyright (C) 2025  Stephen Steyaert

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.

*/

#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>
#include "../src/library/include/common/common.hpp"

using containers::HybridVector;

TEST_CASE("HybridVector basic push and access on stack", "[stack]")
{
    HybridVector<int, 4> vec;

    REQUIRE(vec.empty());
    REQUIRE(vec.size() == 0);
    REQUIRE(vec.capacity() == 4);

    REQUIRE(vec.emplace_back(1));
    REQUIRE(vec.emplace_back(2));
    REQUIRE(vec.emplace_back(3));

    REQUIRE_FALSE(vec.empty());
    REQUIRE(vec.size() == 3);

    REQUIRE(vec[0] == 1);
    REQUIRE(vec[1] == 2);
    REQUIRE(vec[2] == 3);
}

TEST_CASE("HybridVector negative indexing", "[index]")
{
    HybridVector<int, 4> vec;
    for (int i = 1; i <= 4; ++i)
    {
        REQUIRE(vec.emplace_back(i));
    }

    REQUIRE(vec[-1] == 4);
    REQUIRE(vec[-2] == 3);
    REQUIRE(vec.at(-4) == 1);

    REQUIRE_THROWS_AS(vec.at(-5), std::out_of_range);
}

TEST_CASE("HybridVector grows to heap", "[heap]")
{
    HybridVector<int, 2> vec;
    REQUIRE(vec.emplace_back(1));
    REQUIRE(vec.emplace_back(2));
    REQUIRE(vec.capacity() == 2);

    REQUIRE(vec.emplace_back(3)); // should trigger grow
    REQUIRE(vec.capacity() > 2);
    REQUIRE(vec.size() == 3);

    REQUIRE(vec[0] == 1);
    REQUIRE(vec[2] == 3);
}

TEST_CASE("HybridVector move constructor and assignment", "[move]")
{
    HybridVector<std::string, 2> a;
    a.emplace_back("hello");
    a.emplace_back("world");

    HybridVector<std::string, 2> b(std::move(a));

    REQUIRE(b.size() == 2);
    REQUIRE(b[0] == "hello");
    REQUIRE(b[1] == "world");

    HybridVector<std::string, 2> c;
    c = std::move(b);

    REQUIRE(c.size() == 2);
    REQUIRE(c[0] == "hello");
    REQUIRE(c[1] == "world");
}

TEST_CASE("HybridVector bounds checking", "[exceptions]")
{
    HybridVector<int, 3> vec;
    vec.emplace_back(10);

    REQUIRE_THROWS_AS(vec.at(1), std::out_of_range);
    REQUIRE_THROWS_AS(vec.at(-2), std::out_of_range);
}

TEST_CASE("HybridVector works with non-trivial types", "[objects]")
{
    static int count = 0;

    struct Tracker
    {
        Tracker() { ++count; }
        Tracker(const Tracker &) { ++count; }
        Tracker(Tracker &&) noexcept { ++count; }
        Tracker &operator=(const Tracker &) = default;
        Tracker &operator=(Tracker &&) noexcept = default;
        ~Tracker() { --count; }
    };

    {
        HybridVector<Tracker, 2> vec;
        vec.emplace_back();
        vec.emplace_back();
        vec.emplace_back();
        REQUIRE(vec.size() == 3);
        REQUIRE(count == 3);
    }

    REQUIRE(count == 0);
}