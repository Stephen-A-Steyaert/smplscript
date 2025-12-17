#pragma once

#include "constants/constants.hpp"
#include <variant>
#include <string_view>
#include <ostream>

namespace token {

    /**
     * @brief Represents a lexical token with an optional value.
     *
     * Supports integer, float, and string values. The type of the token
     * is stored as a string, and the value is stored using std::variant.
     */
    class Token {
    public:
        using Value = std::variant<std::monostate, int, float, std::string>; ///< Possible token values

    private:
        std::string mTokenType; ///< String representing the type of the token
        Value mValue;           ///< Value of the token (optional)

    public:

        /**
         * @brief Delete the default constructor for the Token class.
         */
        Token() = delete;

        /**
         * @brief Constructs a token with a given type and no value.
         *
         * @param tokenType The type of token.
         */
        explicit Token(std::string_view tokenType)
            : mTokenType(tokenType), mValue(std::monostate{}) {}

        /**
         * @brief Constructs a token with an integer value.
         *
         * @param intValue The integer value of the token.
         * @param tokenType The type of token (default is TT_INT).
         */
        explicit Token(int intValue, std::string_view tokenType = constants::TT_INT)
            : mTokenType(tokenType), mValue(intValue) {}

        /**
         * @brief Constructs a token with a float value.
         *
         * @param floatValue The float value of the token.
         * @param tokenType The type of token (default is TT_FLOAT).
         */
        explicit Token(float floatValue, std::string_view tokenType = constants::TT_FLOAT)
            : mTokenType(tokenType), mValue(floatValue) {}

        /**
         * @brief Constructs a token with a string value and type.
         *
         * @param tokenType The type of token.
         * @param stringValue The string value of the token.
         */
        explicit Token(std::string_view tokenType, std::string_view stringValue)
            : mTokenType(tokenType), mValue(std::string(stringValue)) {}

        /**
         * @brief Returns a const reference to the token's value.
         *
         * @return The stored value (int, float, string, or empty).
         */
        const Value& getValue() const { return mValue; }

        /**
         * @brief Returns a const reference to the token's type string.
         *
         * @return The token type.
         */
        const std::string& getTokenType() const { return mTokenType; }

        /**
         * @brief Outputs the token to an ostream in the format "TYPE[:value]".
         *
         * @param os Output stream.
         * @param token Token to output.
         * @return Reference to the output stream.
         */
        friend std::ostream& operator<<(std::ostream& os, const Token& token) {
            os << token.mTokenType;
            std::visit([&os](auto&& arg) {
                using T = std::decay_t<decltype(arg)>;
                if constexpr (!std::is_same_v<T, std::monostate>)
                    os << ":" << arg;
            }, token.mValue);
            return os;
        }
    };

} // namespace token
