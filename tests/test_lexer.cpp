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
#include <sstream>

TEST_CASE("Lexer generates float token", "[lexer]") {
    std::string input = "12.345";
    lexer::Lexer lexer("<test>", input);

    auto tokens = lexer.generateTokens();

    REQUIRE(!tokens.empty());

    std::stringstream output;
    output << tokens.at(0);

    CHECK(output.str() == "TT_FLOAT:12.345");
}

TEST_CASE("Lexer generates integer token", "[lexer]") {
    std::string input = "12345";
    lexer::Lexer lexer("<test>", input);

    auto tokens = lexer.generateTokens();

    REQUIRE(!tokens.empty());

    std::stringstream output;
    output << tokens.at(0);

    CHECK(output.str() == "TT_INT:12345");
}

TEST_CASE("Lexer generates keyword token", "[lexer]") {
    std::string input = "def";
    lexer::Lexer lexer("<test>", input);

    auto tokens = lexer.generateTokens();

    REQUIRE(!tokens.empty());

    std::stringstream output;
    output << tokens.at(0);

    CHECK(output.str() == "TT_KEYWORD:def");
}

// ----------- Edge Cases -------------

TEST_CASE("Lexer handles empty input", "[lexer][edge]") {
    std::string input = "";
    lexer::Lexer lexer("<test>", input);

    auto tokens = lexer.generateTokens();

    CHECK(tokens.empty());
}

TEST_CASE("Lexer handles whitespace input", "[lexer][edge]") {
    std::string input = "    \t\n  ";
    lexer::Lexer lexer("<test>", input);

    auto tokens = lexer.generateTokens();

    // Assuming lexer ignores whitespace tokens and returns empty
    CHECK(tokens.empty());
}

TEST_CASE("Lexer handles multiple tokens in a row", "[lexer][edge]") {
    std::string input = "123 45.67 def";
    lexer::Lexer lexer("<test>", input);

    auto tokens = lexer.generateTokens();

    REQUIRE(tokens.size() == 3);

    std::stringstream output0, output1, output2;
    output0 << tokens[0];
    output1 << tokens[1];
    output2 << tokens[2];

    CHECK(output0.str() == "TT_INT:123");
    CHECK(output1.str() == "TT_FLOAT:45.67");
    CHECK(output2.str() == "TT_KEYWORD:def");
}

// ----------- Error Handling -------------

TEST_CASE("Lexer handles invalid characters", "[lexer][error]") {
    std::string input = "@#$%^&";
    lexer::Lexer lexer("<test>", input);

    CHECK_THROWS_AS(lexer.generateTokens(), errors::Error);
}

TEST_CASE("Lexer throws on incomplete token (if applicable)", "[lexer][error]") {
    std::string input = "\"unterminated string";
    lexer::Lexer lexer("<test>", input);

    CHECK_THROWS_AS(lexer.generateTokens(), errors::Error);
}
