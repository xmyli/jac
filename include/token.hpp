#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <string>

enum class TokenType {
    IDENTIFIER,

    INTEGER_LITERAL,
    FLOAT_LITERAL,
    BOOLEAN_LITERAL,
    CHARACTER_LITERAL,
    STRING_LITERAL,

    VOID_TYPE,
    UNSIGNED64_TYPE,
    UNSIGNED32_TYPE,
    UNSIGNED16_TYPE,
    UNSIGNED8_TYPE,
    SIGNED64_TYPE,
    SIGNED32_TYPE,
    SIGNED16_TYPE,
    SIGNED8_TYPE,
    FLOAT64_TYPE,
    FLOAT32_TYPE,
    BOOLEAN_TYPE,

    AS_KEYWORD,
    SIZEOF_KEYWORD,
    IF_KEYWORD,
    ELSE_KEYWORD,
    WHILE_KEYWORD,
    FOR_KEYWORD,
    RETURN_KEYWORD,
    LET_KEYWORD,
    TYPE_KEYWORD,
    STRUCTURAL_KEYWORD,
    NOMINAL_KEYWORD,
    FUNCTION_KEYWORD,

    EXCLAMATION_MARK,
    EXCLAMATION_MARK_EQUALS_SIGN,
    PERCENT_SIGN,
    PERCENT_SIGN_EQUALS_SIGN,
    AMPERSAND,
    AMPERSAND_EQUALS_SIGN,
    DOUBLE_AMPERSAND,
    LEFT_PARENTHESIS,
    RIGHT_PARENTHESIS,
    ASTERISK,
    ASTERISK_EQUALS_SIGN,
    PLUS_SIGN,
    PLUS_SIGN_EQUALS_SIGN,
    COMMA,
    HYPHEN_MINUS,
    HYPHEN_MINUS_EQUALS_SIGN,
    HYPHEN_MINUS_GREATER_THAN_SIGN,
    FULL_STOP,
    SOLIDUS,
    SOLIDUS_EQUALS_SIGN,
    COLON,
    SEMICOLON,
    LESS_THAN_SIGN,
    DOUBLE_LESS_THAN_SIGN,
    DOUBLE_LESS_THAN_SIGN_EQUALS_SIGN,
    LESS_THAN_SIGN_EQUALS_SIGN,
    EQUALS_SIGN,
    DOUBLE_EQUALS_SIGN,
    GREATER_THAN_SIGN,
    GREATER_THAN_SIGN_EQUALS_SIGN,
    DOUBLE_GREATER_THAN_SIGN,
    DOUBLE_GREATER_THAN_SIGN_EQUALS_SIGN,
    LEFT_SQUARE_BRACKET,
    RIGHT_SQUARE_BRACKET,
    CIRCUMFLEX_ACCENT,
    CIRCUMFLEX_ACCENT_EQUALS_SIGN,
    LEFT_CURLY_BRACKET,
    VERTICAL_LINE,
    VERTICAL_LINE_EQUALS_SIGN,
    DOUBLE_VERTICAL_LINE,
    RIGHT_CURLY_BRACKET,
    TILDE,

    END_OF_FILE,
    UNDEFINED
};

inline auto isLiteral(TokenType type) -> bool {
    switch (type) {
    case TokenType::INTEGER_LITERAL:
    case TokenType::FLOAT_LITERAL:
    case TokenType::BOOLEAN_LITERAL:
    case TokenType::CHARACTER_LITERAL:
    case TokenType::STRING_LITERAL:
        return true;
    default:
        return false;
    }
}

inline auto isIntegerType(TokenType type) -> bool {
    switch (type) {
    case TokenType::UNSIGNED8_TYPE:
    case TokenType::UNSIGNED16_TYPE:
    case TokenType::UNSIGNED32_TYPE:
    case TokenType::UNSIGNED64_TYPE:
    case TokenType::SIGNED8_TYPE:
    case TokenType::SIGNED16_TYPE:
    case TokenType::SIGNED32_TYPE:
    case TokenType::SIGNED64_TYPE:
        return true;
    default:
        return false;
    }
}

inline auto isFloatType(TokenType type) -> bool {
    switch (type) {
    case TokenType::FLOAT32_TYPE:
    case TokenType::FLOAT64_TYPE:
        return true;
    default:
        return false;
    }
}

inline auto isType(TokenType type) -> bool {
    switch (type) {
    case TokenType::UNSIGNED8_TYPE:
    case TokenType::UNSIGNED16_TYPE:
    case TokenType::UNSIGNED32_TYPE:
    case TokenType::UNSIGNED64_TYPE:
    case TokenType::SIGNED8_TYPE:
    case TokenType::SIGNED16_TYPE:
    case TokenType::SIGNED32_TYPE:
    case TokenType::SIGNED64_TYPE:
    case TokenType::FLOAT32_TYPE:
    case TokenType::FLOAT64_TYPE:
    case TokenType::BOOLEAN_TYPE:
        return true;
    default:
        return false;
    }
}

inline auto isBinaryOperator(TokenType type) -> bool {
    switch (type) {
    case TokenType::EXCLAMATION_MARK_EQUALS_SIGN:
    case TokenType::PERCENT_SIGN:
    case TokenType::PERCENT_SIGN_EQUALS_SIGN:
    case TokenType::AMPERSAND:
    case TokenType::AMPERSAND_EQUALS_SIGN:
    case TokenType::DOUBLE_AMPERSAND:
    case TokenType::ASTERISK:
    case TokenType::ASTERISK_EQUALS_SIGN:
    case TokenType::PLUS_SIGN:
    case TokenType::PLUS_SIGN_EQUALS_SIGN:
    case TokenType::HYPHEN_MINUS:
    case TokenType::HYPHEN_MINUS_EQUALS_SIGN:
    case TokenType::SOLIDUS:
    case TokenType::SOLIDUS_EQUALS_SIGN:
    case TokenType::LESS_THAN_SIGN:
    case TokenType::DOUBLE_LESS_THAN_SIGN:
    case TokenType::DOUBLE_LESS_THAN_SIGN_EQUALS_SIGN:
    case TokenType::LESS_THAN_SIGN_EQUALS_SIGN:
    case TokenType::EQUALS_SIGN:
    case TokenType::DOUBLE_EQUALS_SIGN:
    case TokenType::GREATER_THAN_SIGN:
    case TokenType::GREATER_THAN_SIGN_EQUALS_SIGN:
    case TokenType::DOUBLE_GREATER_THAN_SIGN:
    case TokenType::DOUBLE_GREATER_THAN_SIGN_EQUALS_SIGN:
    case TokenType::CIRCUMFLEX_ACCENT:
    case TokenType::CIRCUMFLEX_ACCENT_EQUALS_SIGN:
    case TokenType::VERTICAL_LINE:
    case TokenType::VERTICAL_LINE_EQUALS_SIGN:
    case TokenType::DOUBLE_VERTICAL_LINE:
        return true;
    default:
        return false;
    }
}

struct Token {
    TokenType type;
    std::string value;
    std::string suffix;
    std::string file;
    int line;
    int column;
};

#endif
