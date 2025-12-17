#include "include/common/common.hpp"
#include <ctype.h>

namespace lexer
{

    token::Token Lexer::makeNumber(){
        char currentCharacter = mCurrentPosition.peek();
        while (currentCharacter != '\n') {
            if (!isdigit(currentCharacter) && currentCharacter != '.')
                throw errors::InvalidNumberError("%s", currentCharacter);
        }
    }

    containers::HybridVector<token::Token, 128> Lexer::generateTokens()
    {
        containers::HybridVector<token::Token, 128> tokens{};

        char currentCharacter = mCurrentPosition.peek();
        while (currentCharacter != '\0')
        {
            // Skip whitespace
            if (isspace(currentCharacter))
            {
                currentCharacter = mCurrentPosition.advance();
                continue;
            }

            // TODO: Add cases for identifiers, numbers, operators, etc.

            // Advance by default to prevent infinite loop
            currentCharacter = mCurrentPosition.advance();
        }

        return tokens;
    }

}