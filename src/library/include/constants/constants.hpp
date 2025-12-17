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
#include "containers/hybrid_vector.hpp"
#include <string_view>

namespace constants
{
    constexpr std::string_view TT_INT          = "TT_INT";                             ///< Token type for integer literals
    constexpr std::string_view TT_FLOAT        = "TT_FLOAT";                           ///< Token type for float literals
    constexpr std::string_view TT_PLUS         = "TT_PLUS";                            ///< Token type for the plus operator '+'
    constexpr std::string_view TT_MINUS        = "TT_MINUS";                           ///< Token type for the minus operator '-'
    constexpr std::string_view TT_MUL          = "TT_MUL";                             ///< Token type for the multiplication operator '*'
    constexpr std::string_view TT_DIV          = "TT_DIV";                             ///< Token type for the division operator '/'
    constexpr std::string_view TT_ASSIGN       = "TT_ASSIGN";                          ///< Token type for the assignment operator '='
    constexpr std::string_view TT_PLUS_ASSIGN  = "TT_PLUS_ASSIGN";                     ///< Token type for the plus-assignment operator '+='
    constexpr std::string_view TT_MINUS_ASSIGN = "TT_MINUS_ASSIGN";                    ///< Token type for the minus-assignment operator '-='
    constexpr std::string_view TT_EQ           = "TT_EQ";                              ///< Token type for equality comparison '=='
    constexpr std::string_view TT_NEQ          = "TT_NEQ";                             ///< Token type for inequality comparison '!='
    constexpr std::string_view TT_LT           = "TT_LT";                              ///< Token type for less than '<'
    constexpr std::string_view TT_GT           = "TT_GT";                              ///< Token type for greater than '>'
    constexpr std::string_view TT_LTE          = "TT_LTE";                             ///< Token type for less than or equal '<='
    constexpr std::string_view TT_GTE          = "TT_GTE";                             ///< Token type for greater than or equal '>='
    constexpr std::string_view TT_LPAREN       = "TT_LPAREN";                          ///< Token type for left parenthesis '('
    constexpr std::string_view TT_RPAREN       = "TT_RPAREN";                          ///< Token type for right parenthesis ')'
    constexpr std::string_view TT_LCURLYBRACE  = "TT_LCURLYBRACE";                     ///< Token type for left curly brace '{'
    constexpr std::string_view TT_RCURLYBRACE  = "TT_RCURLYBRACE";                     ///< Token type for right curly brace '}'

    constexpr std::string_view keyWords[] = {
        "def",
        "class",
        "return",
        "and", 
        "or", 
        "not", 
        "for", 
        "while",
        "break",
        "continue",
        "if", 
        "elif", 
        "else",
        "int",
        "float",
        "bool",
        "char",
        "string",
        "true",
        "false",
        "None",
        "print",
    };                                                                                 ///< List of all keywords supported in the language

    const containers::HybridVector<std::string_view, std::size(keyWords)> keywords = {
        std::begin(keyWords), std::end(keyWords)
    };                                                                                 ///< HybridVector containing all keywords for easy lookup

} // namespace constants
