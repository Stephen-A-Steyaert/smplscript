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

#pragma once

#include <string_view>
#include "containers/hybrid_vector.hpp"
#include "position/position.hpp"
#include "token/token.hpp"

namespace lexer
{
    /**
     * @brief A lexical analyzer that converts file contents into tokens.
     *
     * The Lexer processes the input character by character, tracking
     * position for error reporting and producing a sequence of tokens
     * suitable for parsing.
     */
    class Lexer
    {
    public:
        /**
         * @brief Deleted default constructor to enforce providing filename and contents.
         */
        Lexer() = delete;

        /**
         * @brief Constructs a Lexer for a given file and its contents.
         *
         * @param filename The name of the source file (used for error reporting).
         * @param filecontents The contents of the file to lex.
         */
        explicit Lexer(std::string_view filename, std::string_view filecontents)
            : mCurrentPosition(filename, filecontents) {}

        /**
         * @brief Generates tokens from the file contents.
         *
         * Performs lexical analysis on the entire input and returns a HybridVector of tokens.
         *
         * @throws IllegalCharacterError If an invalid character is encountered in the input.
         *
         * @return A HybridVector containing all generated tokens.
         */
        containers::HybridVector<token::Token, 128> generateTokens();

    private:
        position::Position mCurrentPosition; ///< Tracks filename, content, line, column for errors.

        /**
         * @brief Constructs a numeric token from the current position in the input.
         *
         * Reads consecutive digits (and optionally a single decimal point) to form
         * an integer or floating-point number. Advances the current position as it
         * consumes characters.
         *
         * @throws errors::InvalidNumberError if the number format is invalid (e.g., multiple decimal points).
         *
         * @return token::Token representing the parsed number (either integer or float).
         */
        token::Token makeNumber();
    };
} // namespace lexer
