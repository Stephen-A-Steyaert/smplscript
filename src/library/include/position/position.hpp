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
#include <cstddef>

namespace position
{
    /**
     * @brief Tracks the current position in a source file for lexing.
     *
     * Maintains filename, contents, index, line, and column.
     * Provides functionality to advance through the contents and peek
     * at the current character, enabling lexers to process input efficiently.
     */
    class Position
    {
    private:
        std::string_view mFilename; ///< Name of the file being lexed
        std::string_view mContents; ///< Contents of the file
        size_t mIndex;              ///< Current index in contents
        size_t mLine;               ///< Current line number
        size_t mColumn;             ///< Current column number

    public:
        /**
         * @brief Constructs a Position object for the given file and contents.
         *
         * Initializes index, line, and column so that advance() can be called immediately.
         *
         * @param filename Name of the file.
         * @param contents Contents of the file.
         */
        Position(std::string_view filename, std::string_view contents)
            : mFilename(filename), mContents(contents), mIndex(0), mLine(1), mColumn(1)
        {
        }

        /**
         * @brief Advances the current position by one character.
         *
         * Updates the index, line, and column accordingly.
         *
         * @return The character at the new position, or '\0' if at the end of contents.
         */
        char advance()
        {
            if (mIndex >= mContents.size())
                return '\0'; // End of content

            char currentChar = mContents[mIndex++];

            if (currentChar == '\n')
            {
                ++mLine;
                mColumn = 1;
            }
            else
            {
                ++mColumn;
            }

            return currentChar;
        }

        /**
         * @brief Peeks at the current character without advancing.
         *
         * @return The character at the current index, or '\0' if at the end.
         */
        char peek() const
        {
            if (mIndex >= mContents.size())
                return '\0';
            return mContents[mIndex];
        }

        /**
         * @brief Returns the current index in the contents.
         *
         * @return The zero-based index of the next character to read.
         */
        size_t getIndex() const { return mIndex; }

        /**
         * @brief Returns the current line number.
         *
         * @return The one-based line number corresponding to the current position.
         */
        size_t getLine() const { return mLine; }

        /**
         * @brief Returns the current column number.
         *
         * @return The one-based column number within the current line.
         */
        size_t getColumn() const { return mColumn; }
    };
} // namespace position
