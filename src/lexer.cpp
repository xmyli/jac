#include "../include/lexer.hpp"
#include "../include/logger.hpp"

Lexer::Lexer(std::string &file, std::string &code) : file(file), code(code), index(0), character(code[0]), line(1), column(1) {}

void Lexer::next() {
    if (index < static_cast<int>(code.size())) {
        index += 1;
        character = code[index];
        column += 1;
    } else {
        character = EOF;
    }
};

auto Lexer::scan() -> Token {
    buffer = "";

    while (isspace(character) != 0) {
        if (character == '\n') {
            line += 1;
            column = 0;
        }
        next();
    }

    if (isdigit(character) != 0) {
        buffer = static_cast<char>(character);
        next();
        while (isdigit(character) != 0) {
            buffer += static_cast<char>(character);
            next();
        }
        bool isFloat = false;
        if (character == '.') {
            isFloat = true;
            buffer += static_cast<char>(character);
            next();
            while (isdigit(character) != 0) {
                buffer += static_cast<char>(character);
                next();
            }
        }
        if (character == 'u') {
            next();
            if (character == '6') {
                next();
                if (character == '4') {
                    next();
                    return {TokenType::INTEGER_LITERAL, buffer, "u64", file, line, column};
                }
            } else if (character == '3') {
                next();
                if (character == '2') {
                    next();
                    return {TokenType::INTEGER_LITERAL, buffer, "u32", file, line, column};
                }
            } else if (character == '1') {
                next();
                if (character == '6') {
                    next();
                    return {TokenType::INTEGER_LITERAL, buffer, "u16", file, line, column};
                }
            } else if (character == '8') {
                next();
                return {TokenType::INTEGER_LITERAL, buffer, "u8", file, line, column};
            }
            Logger::get().raiseIllegalSuffixError(file, line, buffer, false);
            return {TokenType::UNDEFINED, buffer, "", file, line, column};
        }
        if (character == 's') {
            next();
            if (character == '6') {
                next();
                if (character == '4') {
                    next();
                    return {TokenType::INTEGER_LITERAL, buffer, "s64", file, line, column};
                }
            } else if (character == '3') {
                next();
                if (character == '2') {
                    next();
                    return {TokenType::INTEGER_LITERAL, buffer, "s32", file, line, column};
                }
            } else if (character == '1') {
                next();
                if (character == '6') {
                    next();
                    return {TokenType::INTEGER_LITERAL, buffer, "s16", file, line, column};
                }
            } else if (character == '8') {
                next();
                return {TokenType::INTEGER_LITERAL, buffer, "s8", file, line, column};
            }
            Logger::get().raiseIllegalSuffixError(file, line, buffer, false);
            return {TokenType::UNDEFINED, buffer, "", file, line, column};
        }
        if (character == 'f') {
            next();
            if (character == '6') {
                next();
                if (character == '4') {
                    next();
                    return {TokenType::FLOAT_LITERAL, buffer, "f64", file, line, column};
                }
            } else if (character == '3') {
                next();
                if (character == '2') {
                    next();
                    return {TokenType::FLOAT_LITERAL, buffer, "f32", file, line, column};
                }
            }
            Logger::get().raiseIllegalSuffixError(file, line, buffer, false);
            return {TokenType::UNDEFINED, buffer, "", file, line, column};
        }
        if (isFloat) {
            return {TokenType::FLOAT_LITERAL, buffer, "", file, line, column};
        }
        return {TokenType::INTEGER_LITERAL, buffer, "", file, line, column};
    }

    if (character == '\'') {
        next();
        while (character != '\'') {
            buffer += static_cast<char>(character);
            next();
        }
        next();
        return {TokenType::CHARACTER_LITERAL, buffer, "", file, line, column};
    }

    if (character == '"') {
        next();
        while (character != '"') {
            buffer += static_cast<char>(character);
            next();
        }
        next();
        return {TokenType::STRING_LITERAL, buffer, "", file, line, column};
    }

    if (isalpha(character) != 0) {
        buffer = static_cast<char>(character);
        next();
        while (isalnum(character) != 0) {
            buffer += static_cast<char>(character);
            next();
        }
        if (buffer == "true") {
            return {TokenType::BOOLEAN_LITERAL, "true", "", file, line, column};
        }
        if (buffer == "false") {
            return {TokenType::BOOLEAN_LITERAL, "false", "", file, line, column};
        }
        if (buffer == "void") {
            return {TokenType::VOID_TYPE, "void", "", file, line, column};
        }
        if (buffer == "unsigned64") {
            return {TokenType::UNSIGNED64_TYPE, "unsigned64", "", file, line, column};
        }
        if (buffer == "unsigned32") {
            return {TokenType::UNSIGNED32_TYPE, "unsigned32", "", file, line, column};
        }
        if (buffer == "unsigned16") {
            return {TokenType::UNSIGNED16_TYPE, "unsigned16", "", file, line, column};
        }
        if (buffer == "unsigned8") {
            return {TokenType::UNSIGNED8_TYPE, "unsigned8", "", file, line, column};
        }
        if (buffer == "signed64") {
            return {TokenType::SIGNED64_TYPE, "signed64", "", file, line, column};
        }
        if (buffer == "signed32") {
            return {TokenType::SIGNED32_TYPE, "signed32", "", file, line, column};
        }
        if (buffer == "signed16") {
            return {TokenType::SIGNED16_TYPE, "signed16", "", file, line, column};
        }
        if (buffer == "signed8") {
            return {TokenType::SIGNED8_TYPE, "signed8", "", file, line, column};
        }
        if (buffer == "float64") {
            return {TokenType::FLOAT64_TYPE, "float64", "", file, line, column};
        }
        if (buffer == "float32") {
            return {TokenType::FLOAT32_TYPE, "float32", "", file, line, column};
        }
        if (buffer == "boolean") {
            return {TokenType::BOOLEAN_TYPE, "boolean", "", file, line, column};
        }
        if (buffer == "as") {
            return {TokenType::AS_KEYWORD, "as", "", file, line, column};
        }
        if (buffer == "sizeof") {
            return {TokenType::SIZEOF_KEYWORD, "sizeof", "", file, line, column};
        }
        if (buffer == "if") {
            return {TokenType::IF_KEYWORD, "if", "", file, line, column};
        }
        if (buffer == "else") {
            return {TokenType::ELSE_KEYWORD, "else", "", file, line, column};
        }
        if (buffer == "while") {
            return {TokenType::WHILE_KEYWORD, "while", "", file, line, column};
        }
        if (buffer == "for") {
            return {TokenType::FOR_KEYWORD, "for", "", file, line, column};
        }
        if (buffer == "return") {
            return {TokenType::RETURN_KEYWORD, "return", "", file, line, column};
        }
        if (buffer == "let") {
            return {TokenType::LET_KEYWORD, "let", "", file, line, column};
        }
        if (buffer == "type") {
            return {TokenType::TYPE_KEYWORD, "type", "", file, line, column};
        }
        if (buffer == "structural") {
            return {TokenType::STRUCTURAL_KEYWORD, "structural", "", file, line, column};
        }
        if (buffer == "nominal") {
            return {TokenType::NOMINAL_KEYWORD, "nominal", "", file, line, column};
        }
        if (buffer == "function") {
            return {TokenType::FUNCTION_KEYWORD, "function", "", file, line, column};
        }
        return {TokenType::IDENTIFIER, buffer, "", file, line, column};
    }

    switch (character) {
    case '!':
        next();
        if (character == '=') {
            next();
            return {TokenType::EXCLAMATION_MARK_EQUALS_SIGN, "!=", "", file, line, column};
        }
        return {TokenType::EXCLAMATION_MARK, "!", "", file, line, column};
    case '%':
        next();
        if (character == '=') {
            next();
            return {TokenType::PERCENT_SIGN_EQUALS_SIGN, "%=", "", file, line, column};
        }
        return {TokenType::PERCENT_SIGN, "%", "", file, line, column};
    case '&':
        next();
        if (character == '&') {
            next();
            return {TokenType::DOUBLE_AMPERSAND, "&&", "", file, line, column};
        }
        if (character == '=') {
            next();
            return {TokenType::AMPERSAND_EQUALS_SIGN, "&=", "", file, line, column};
        }
        return {TokenType::AMPERSAND, "&", "", file, line, column};
    case '(':
        next();
        return {TokenType::LEFT_PARENTHESIS, "(", "", file, line, column};
    case ')':
        next();
        return {TokenType::RIGHT_PARENTHESIS, ")", "", file, line, column};
    case '*':
        next();
        if (character == '=') {
            next();
            return {TokenType::ASTERISK_EQUALS_SIGN, "*=", "", file, line, column};
        }
        return {TokenType::ASTERISK, "*", "", file, line, column};
    case '+':
        next();
        if (character == '=') {
            next();
            return {TokenType::PLUS_SIGN_EQUALS_SIGN, "+=", "", file, line, column};
        }
        return {TokenType::PLUS_SIGN, "+", "", file, line, column};
    case ',':
        next();
        return {TokenType::COMMA, ",", "", file, line, column};
    case '-':
        next();
        if (character == '=') {
            next();
            return {TokenType::HYPHEN_MINUS_EQUALS_SIGN, "-=", "", file, line, column};
        }
        if (character == '>') {
            next();
            return {TokenType::HYPHEN_MINUS_GREATER_THAN_SIGN, "->", "", file, line, column};
        }
        return {TokenType::HYPHEN_MINUS, "-", "", file, line, column};
    case '.':
        next();
        return {TokenType::FULL_STOP, ".", "", file, line, column};
    case '/':
        next();
        if (character == '/') {
            next();
            while (character != '\n') {
                next();
            }
            next();
            line += 1;
            return scan();
        }
        if (character == '=') {
            next();
            return {TokenType::SOLIDUS_EQUALS_SIGN, "/=", "", file, line, column};
        }
        return {TokenType::SOLIDUS, "/", "", file, line, column};
    case ':':
        next();
        return {TokenType::COLON, ":", "", file, line, column};
    case ';':
        next();
        return {TokenType::SEMICOLON, ";", "", file, line, column};
    case '<':
        next();
        if (character == '=') {
            next();
            return {TokenType::LESS_THAN_SIGN_EQUALS_SIGN, "<=", "", file, line, column};
        }
        if (character == '<') {
            next();
            if (character == '=') {
                next();
                return {TokenType::DOUBLE_LESS_THAN_SIGN_EQUALS_SIGN, "<<=", "", file, line, column};
            }
            return {TokenType::DOUBLE_LESS_THAN_SIGN, "<<", "", file, line, column};
        }
        return {TokenType::LESS_THAN_SIGN, "<", "", file, line, column};
    case '=':
        next();
        if (character == '=') {
            next();
            return {TokenType::DOUBLE_EQUALS_SIGN, "==", "", file, line, column};
        }
        return {TokenType::EQUALS_SIGN, "=", "", file, line, column};
    case '>':
        next();
        if (character == '=') {
            next();
            return {TokenType::GREATER_THAN_SIGN_EQUALS_SIGN, ">=", "", file, line, column};
        }
        if (character == '>') {
            next();
            if (character == '=') {
                next();
                return {TokenType::DOUBLE_LESS_THAN_SIGN_EQUALS_SIGN, ">>=", "", file, line, column};
            }
            return {TokenType::DOUBLE_GREATER_THAN_SIGN, ">>", "", file, line, column};
        }
        return {TokenType::GREATER_THAN_SIGN, ">", "", file, line, column};
    case '[':
        next();
        return {TokenType::LEFT_SQUARE_BRACKET, "[", "", file, line, column};
    case ']':
        next();
        return {TokenType::RIGHT_SQUARE_BRACKET, "]", "", file, line, column};
    case '^':
        next();
        if (character == '=') {
            next();
            return {TokenType::CIRCUMFLEX_ACCENT_EQUALS_SIGN, "^=", "", file, line, column};
        }
        return {TokenType::CIRCUMFLEX_ACCENT, "^", "", file, line, column};
    case '{':
        next();
        return {TokenType::LEFT_CURLY_BRACKET, "{", "", file, line, column};
    case '|':
        next();
        if (character == '=') {
            next();
            return {TokenType::VERTICAL_LINE_EQUALS_SIGN, "|=", "", file, line, column};
        }
        if (character == '|') {
            next();
            return {TokenType::DOUBLE_VERTICAL_LINE, "||", "", file, line, column};
        }
        return {TokenType::VERTICAL_LINE, "|", "", file, line, column};
    case '}':
        next();
        return {TokenType::RIGHT_CURLY_BRACKET, "}", "", file, line, column};
    case '~':
        next();
        return {TokenType::TILDE, "~", "", file, line, column};
    case 0:
        next();
        return {TokenType::END_OF_FILE, "EOF", "", file, line, column};
    default:
        Logger::get().raiseIllegalTokenError(file, line, buffer, false);
        return {TokenType::UNDEFINED, std::to_string(static_cast<char>(character)), "", file, line, column};
    }
}
