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
#include <iostream>
#include <cstring>
#include <cstddef>
#include <string>
#include <string_view>
#include <sstream>
#include <algorithm>
#include "position/position.hpp"

namespace errors
{

    /**
     * @brief Base class for error types.
     *
     * Stores an error message and optional position range within the source text.
     * The what() method automatically generates a snippet with arrows pointing
     * to the problematic text.
     */
    class Error
    {
    public:
        static constexpr std::size_t kMessageSize = 256; ///< Max size of message buffer

        /**
         * @brief Constructs an Error with a message only (no positions).
         * @param message Null-terminated C-string describing the error.
         */
        explicit Error(const char *message)
        {
            std::strncpy(mMessage, message, kMessageSize - 1);
            mMessage[kMessageSize - 1] = '\0';
        }

        /**
         * @brief Constructs an Error with message and source positions.
         * @param message Description of the error.
         * @param text The source text where the error occurred.
         * @param start Starting position of the error.
         * @param end Ending position of the error.
         */
        Error(const char *message, std::string_view text, const position::Position &start, const position::Position &end)
        {
            std::string full = std::string(message) + "\n" + stringWithArrows(text, start, end);
            std::strncpy(mMessage, full.c_str(), kMessageSize - 1);
            mMessage[kMessageSize - 1] = '\0';
        }
        
        Error(const Error &) = delete;
        Error &operator=(const Error &) = delete;

        virtual const char *what() const noexcept
        {
            return mMessage;
        }

        virtual const char *type() const noexcept = 0;

        /**
         * @brief Outputs the error's type and message to the given stream.
         * @param os Output stream.
         * @param err Error instance to output.
         * @return Reference to the output stream.
         */
        friend std::ostream &operator<<(std::ostream &os, const Error &err)
        {
            return os << "[" << err.type() << "] " << err.what();
        }

        virtual ~Error() = default;

    protected:
        char mMessage[kMessageSize]; ///< Buffer holding the full error message

    private:
        /**
         * @brief Generates a string with arrows pointing to the error span.
         * @param text Source text.
         * @param pos_start Start position of the error.
         * @param pos_end End position of the error.
         * @return A string with lines of text and '^' under the error.
         */
        static std::string stringWithArrows(std::string_view text,
                                            const position::Position &pos_start,
                                            const position::Position &pos_end)
        {
            std::ostringstream result;

            size_t idx_start = text.rfind('\n', pos_start.getIndex());
            if (idx_start == std::string_view::npos)
                idx_start = 0;
            else
                idx_start += 1;

            size_t idx_end = text.find('\n', idx_start);
            if (idx_end == std::string_view::npos)
                idx_end = text.size();

            size_t line_count = pos_end.getLine() - pos_start.getLine() + 1;

            for (size_t i = 0; i < line_count; ++i)
            {
                std::string_view line = text.substr(idx_start, idx_end - idx_start);

                size_t col_start = (i == 0) ? pos_start.getColumn() - 1 : 0;
                size_t col_end = (i == line_count - 1) ? pos_end.getColumn() - 1 : line.size();

                result << line << '\n';
                result << std::string(col_start, ' ') << std::string(col_end - col_start, '^') << '\n';

                idx_start = idx_end + 1;
                idx_end = text.find('\n', idx_start);
                if (idx_end == std::string_view::npos)
                    idx_end = text.size();
            }

            std::string final_result = result.str();
            final_result.erase(std::remove(final_result.begin(), final_result.end(), '\t'), final_result.end());
            return final_result;
        }
    };

    /**
     * @brief Error thrown when an illegal character is encountered in the input.
     */
    class IllegalCharacterError : public Error
    {
    public:
        /**
         * @brief Constructs an IllegalCharacterError with a descriptive message.
         * @param message Description of the illegal character encountered.
         */
        explicit IllegalCharacterError(const char *message)
            : Error(message) {}

        /**
         * @brief Returns the error type.
         * @return A string literal identifying this error type.
         */
        const char *type() const noexcept override
        {
            return "IllegalCharacterError";
        }
    };

    /**
     * @brief Error thrown when an illegal character is encountered during lexical analysis.
     *
     * This error is intended for use in the lexer when a character in the input does not
     * conform to the allowed syntax of the language, such as unsupported symbols or
     * invalid tokens.
     */
    class InvalidNumberError : public Error
    {
    public:
        /**
         * @brief Constructs an InvalidNumberError with a descriptive message.
         * @param message Description of the formatting issue encountered.
         */
        explicit InvalidNumberError(const char *message) : Error(message) {}

        /**
         * @brief Returns the error type.
         * @return A string literal identifying this error type.
         */
        const char *type() const noexcept override { return "InvalidNumberError"; }
    };

} // namespace errors
