#include "../include/parser.hpp"
#include "../include/logger.hpp"

Parser::Parser(std::vector<Token> &tokens) : tokens(tokens), currentIndex(0) {
    this->operatorPrecedence = std::map<TokenType, int>();
    constexpr int NotEqualOperatorPrecedence = 1024 * 6;
    constexpr int ModuloOperatorPrecedence = 1024 * 10;
    constexpr int ModuloAssignmentOperatorPrecedence = 1024 * 0;
    constexpr int BitwiseAndOperatorPrecedence = 1024 * 5;
    constexpr int BitwiseAndAssignmentOperatorPrecedence = 1024 * 0;
    constexpr int LogicalAndOperatorPrecedence = 1024 * 2;
    constexpr int MultiplicationOperatorPrecedence = 1024 * 10;
    constexpr int MultiplicationAssignmentOperatorPrecedence = 1024 * 0;
    constexpr int AdditionOperatorPrecedence = 1024 * 9;
    constexpr int AdditionAssignmentOperatorPrecedence = 1024 * 0;
    constexpr int SubtractionOperatorPrecedence = 1024 * 9;
    constexpr int SubtractionAssignmentOperatorPrecedence = 1024 * 0;
    constexpr int DivisionOperatorPrecedence = 1024 * 10;
    constexpr int DivisionAssignmentOperatorPrecedence = 1024 * 0;
    constexpr int LessThanOperatorPrecedence = 1024 * 7;
    constexpr int LeftShiftOperatorPrecedence = 1024 * 8;
    constexpr int LeftShiftAssignmentOperatorPrecedence = 1024 * 0;
    constexpr int LessThanOrEqualOperatorPrecedence = 1024 * 7;
    constexpr int AssignmentOperatorPrecedence = 1024 * 0;
    constexpr int EqualOperatorPrecedence = 1024 * 6;
    constexpr int GreaterThanOperatorPrecedence = 1024 * 7;
    constexpr int GreaterThanOrEqualOperatorPrecedence = 1024 * 7;
    constexpr int RightShiftOperatorPrecedence = 1024 * 8;
    constexpr int RightShiftAssignmentOperatorPrecedence = 1024 * 0;
    constexpr int BitwiseXorOperatorPrecedence = 1024 * 4;
    constexpr int BitwiseXorAssignmentOperatorPrecedence = 1024 * 0;
    constexpr int BitwiseOrOperatorPrecedence = 1024 * 3;
    constexpr int BitwiseOrAssignmentOperatorPrecedence = 1024 * 0;
    constexpr int LogicalOrOperatorPrecedence = 1024 * 1;
    operatorPrecedence[TokenType::EXCLAMATION_MARK_EQUALS_SIGN] = NotEqualOperatorPrecedence;
    operatorPrecedence[TokenType::PERCENT_SIGN] = ModuloOperatorPrecedence;
    operatorPrecedence[TokenType::PERCENT_SIGN_EQUALS_SIGN] = ModuloAssignmentOperatorPrecedence;
    operatorPrecedence[TokenType::AMPERSAND] = BitwiseAndOperatorPrecedence;
    operatorPrecedence[TokenType::AMPERSAND_EQUALS_SIGN] = BitwiseAndAssignmentOperatorPrecedence;
    operatorPrecedence[TokenType::DOUBLE_AMPERSAND] = LogicalAndOperatorPrecedence;
    operatorPrecedence[TokenType::ASTERISK] = MultiplicationOperatorPrecedence;
    operatorPrecedence[TokenType::ASTERISK_EQUALS_SIGN] = MultiplicationAssignmentOperatorPrecedence;
    operatorPrecedence[TokenType::PLUS_SIGN] = AdditionOperatorPrecedence;
    operatorPrecedence[TokenType::PLUS_SIGN_EQUALS_SIGN] = AdditionAssignmentOperatorPrecedence;
    operatorPrecedence[TokenType::HYPHEN_MINUS] = SubtractionOperatorPrecedence;
    operatorPrecedence[TokenType::HYPHEN_MINUS_EQUALS_SIGN] = SubtractionAssignmentOperatorPrecedence;
    operatorPrecedence[TokenType::SOLIDUS] = DivisionOperatorPrecedence;
    operatorPrecedence[TokenType::SOLIDUS_EQUALS_SIGN] = DivisionAssignmentOperatorPrecedence;
    operatorPrecedence[TokenType::LESS_THAN_SIGN] = LessThanOperatorPrecedence;
    operatorPrecedence[TokenType::DOUBLE_LESS_THAN_SIGN] = LeftShiftOperatorPrecedence;
    operatorPrecedence[TokenType::DOUBLE_LESS_THAN_SIGN_EQUALS_SIGN] = LeftShiftAssignmentOperatorPrecedence;
    operatorPrecedence[TokenType::LESS_THAN_SIGN_EQUALS_SIGN] = LessThanOrEqualOperatorPrecedence;
    operatorPrecedence[TokenType::EQUALS_SIGN] = AssignmentOperatorPrecedence;
    operatorPrecedence[TokenType::DOUBLE_EQUALS_SIGN] = EqualOperatorPrecedence;
    operatorPrecedence[TokenType::GREATER_THAN_SIGN] = GreaterThanOperatorPrecedence;
    operatorPrecedence[TokenType::GREATER_THAN_SIGN_EQUALS_SIGN] = GreaterThanOrEqualOperatorPrecedence;
    operatorPrecedence[TokenType::DOUBLE_GREATER_THAN_SIGN] = RightShiftOperatorPrecedence;
    operatorPrecedence[TokenType::DOUBLE_GREATER_THAN_SIGN_EQUALS_SIGN] = RightShiftAssignmentOperatorPrecedence;
    operatorPrecedence[TokenType::CIRCUMFLEX_ACCENT] = BitwiseXorOperatorPrecedence;
    operatorPrecedence[TokenType::CIRCUMFLEX_ACCENT_EQUALS_SIGN] = BitwiseXorAssignmentOperatorPrecedence;
    operatorPrecedence[TokenType::VERTICAL_LINE] = BitwiseOrOperatorPrecedence;
    operatorPrecedence[TokenType::VERTICAL_LINE_EQUALS_SIGN] = BitwiseOrAssignmentOperatorPrecedence;
    operatorPrecedence[TokenType::DOUBLE_VERTICAL_LINE] = LogicalOrOperatorPrecedence;
}

auto Parser::getOperatorPrecedence(TokenType type) -> int {
    return operatorPrecedence[type];
}

auto Parser::is(TokenType type) -> bool {
    return tokens[currentIndex].type == type;
}

auto Parser::is(TokenType type, int k) -> bool {
    return tokens[currentIndex + k].type == type;
}

auto Parser::get() -> Token {
    return tokens[currentIndex];
}

void Parser::next() {
    currentIndex += 1;
}

// Identifier
auto Parser::parseIdentifier() -> IdentifierNode {
    // std::cout << "parseIdentifier" << std::endl;
    if (is(TokenType::IDENTIFIER)) {
        auto name = get().value;
        auto file = get().file;
        auto line = get().line;
        next();
        return std::make_unique<Identifier>(name, file, line);
    }
    Logger::get().raiseUnexpectedTokenError(get().file, get().line, "identifier", get(), false);
    return nullptr;
}

// Literal
auto Parser::parseLiteral() -> LiteralNode {
    // std::cout << "parseLiteral" << std::endl;
    if (is(TokenType::INTEGER_LITERAL)) {
        return parseIntegerLiteral();
    }
    if (is(TokenType::FLOAT_LITERAL)) {
        return parseFloatLiteral();
    }
    if (is(TokenType::BOOLEAN_LITERAL)) {
        return parseBooleanLiteral();
    }
    if (is(TokenType::CHARACTER_LITERAL)) {
        return parseCharacterLiteral();
    }
    if (is(TokenType::STRING_LITERAL)) {
        return parseStringLiteral();
    }
    Logger::get().raiseUnexpectedTokenError(get().file, get().line, "literal", get(), false);
    return nullptr;
}

// IntegerLiteral
auto Parser::parseIntegerLiteral() -> LiteralNode {
    // std::cout << "parseIntegerLiteral" << std::endl;
    if (is(TokenType::INTEGER_LITERAL)) {
        auto value = std::strtoull(get().value.c_str(), nullptr, 10);
        auto suffix = get().suffix;
        auto file = get().file;
        auto line = get().line;
        next();
        return std::make_unique<IntegerLiteral>(value, suffix, file, line);
    }
    Logger::get().raiseUnexpectedTokenError(get().file, get().line, "integer literal", get(), false);
    return nullptr;
}

// FloatLiteral
auto Parser::parseFloatLiteral() -> LiteralNode {
    // std::cout << "parseFloatLiteral" << std::endl;
    if (is(TokenType::FLOAT_LITERAL)) {
        auto value = std::stod(get().value);
        auto suffix = get().suffix;
        auto file = get().file;
        auto line = get().line;
        next();
        return std::make_unique<FloatLiteral>(value, suffix, file, line);
    }
    Logger::get().raiseUnexpectedTokenError(get().file, get().line, "float literal", get(), false);
    return nullptr;
}

// BooleanLiteral
auto Parser::parseBooleanLiteral() -> LiteralNode {
    // std::cout << "parseBooleanLiteral" << std::endl;
    if (is(TokenType::BOOLEAN_LITERAL)) {
        bool value = false;
        if (get().value == "true") {
            value = true;
        } else if (get().value == "false") {
            value = false;
        } else {
            Logger::get().raiseInternalError(get().file, get().line, "Parser::parseBooleanLiteral");
            return nullptr;
        }
        auto file = get().file;
        auto line = get().line;
        next();
        return std::make_unique<BooleanLiteral>(value, file, line);
    }
    Logger::get().raiseUnexpectedTokenError(get().file, get().line, "boolean literal", get(), false);
    return nullptr;
}

// CharacterLiteral
auto Parser::parseCharacterLiteral() -> LiteralNode {
    // std::cout << "parseCharacterLiteral" << std::endl;
    if (is(TokenType::CHARACTER_LITERAL)) {
        char value = 0;
        if (get().value.size() == 1) {
            value = get().value[0];
        } else {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "character literal", get(), false);
            return nullptr;
        }
        auto file = get().file;
        auto line = get().line;
        next();
        return std::make_unique<CharacterLiteral>(value, file, line);
    }
    Logger::get().raiseUnexpectedTokenError(get().file, get().line, "character literal", get(), false);
    return nullptr;
}

// StringLiteral
auto Parser::parseStringLiteral() -> LiteralNode {
    // std::cout << "parseStringLiteral" << std::endl;
    if (is(TokenType::STRING_LITERAL)) {
        auto value = get().value;
        auto file = get().file;
        auto line = get().line;
        next();
        return std::make_unique<StringLiteral>(value, file, line);
    }
    Logger::get().raiseUnexpectedTokenError(get().file, get().line, "string literal", get(), false);
    return nullptr;
}

// Type
auto Parser::parseType() -> TypeNode {
    // std::cout << "parseType" << std::endl;
    auto type = get().type;
    if (is(TokenType::VOID_TYPE)) {
        return parseVoidType();
    }
    if (isIntegerType(type)) {
        return parseIntegerType();
    }
    if (isFloatType(type)) {
        return parseFloatType();
    }
    if (is(TokenType::BOOLEAN_TYPE)) {
        return parseBooleanType();
    }
    if (is(TokenType::ASTERISK)) {
        return parsePointerType();
    }
    if (is(TokenType::LEFT_SQUARE_BRACKET)) {
        return parseArrayType();
    }
    if (is(TokenType::LEFT_PARENTHESIS)) {
        return parseTupleType();
    }
    if (is(TokenType::IDENTIFIER)) {
        return parseTypeAlias();
    }
    Logger::get().raiseUnexpectedTokenError(get().file, get().line, "type", get(), false);
    return nullptr;
}

// VoidType
auto Parser::parseVoidType() -> TypeNode {
    // std::cout << "parseVoidType" << std::endl;
    auto file = get().file;
    auto line = get().line;

    if (is(TokenType::VOID_TYPE)) {
        next();
        return std::make_unique<VoidType>(file, line);
    }
    Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'boolean'", get(), false);
    return nullptr;
}

// IntegerType
auto Parser::parseIntegerType() -> TypeNode {
    // std::cout << "parseIntegerType" << std::endl;
    auto file = get().file;
    auto line = get().line;

    auto dataType = get().type;
    switch (dataType) {
    case TokenType::UNSIGNED64_TYPE:
        next();
        return std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, false, file, line);
    case TokenType::UNSIGNED32_TYPE:
        next();
        return std::make_unique<IntegerType>(IntegerSize::FOUR_BYTE, false, file, line);
    case TokenType::UNSIGNED16_TYPE:
        next();
        return std::make_unique<IntegerType>(IntegerSize::TWO_BYTE, false, file, line);
    case TokenType::UNSIGNED8_TYPE:
        next();
        return std::make_unique<IntegerType>(IntegerSize::ONE_BYTE, false, file, line);
    case TokenType::SIGNED64_TYPE:
        next();
        return std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, true, file, line);
    case TokenType::SIGNED32_TYPE:
        next();
        return std::make_unique<IntegerType>(IntegerSize::FOUR_BYTE, true, file, line);
    case TokenType::SIGNED16_TYPE:
        next();
        return std::make_unique<IntegerType>(IntegerSize::TWO_BYTE, true, file, line);
    case TokenType::SIGNED8_TYPE:
        next();
        return std::make_unique<IntegerType>(IntegerSize::ONE_BYTE, true, file, line);
    default:
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "integer type", get(), false);
        return nullptr;
    }
}

// FloatType
auto Parser::parseFloatType() -> TypeNode {
    // std::cout << "parseFloatType" << std::endl;
    auto file = get().file;
    auto line = get().line;

    auto dataType = get().type;
    switch (dataType) {
    case TokenType::FLOAT64_TYPE:
        next();
        return std::make_unique<FloatType>(FloatSize::EIGHT_BYTE, file, line);
    case TokenType::FLOAT32_TYPE:
        next();
        return std::make_unique<FloatType>(FloatSize::FOUR_BYTE, file, line);
    default:
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "float type", get(), false);
        return nullptr;
    }
}

// BooleanType
auto Parser::parseBooleanType() -> TypeNode {
    // std::cout << "parseBooleanType" << std::endl;
    auto file = get().file;
    auto line = get().line;

    if (is(TokenType::BOOLEAN_TYPE)) {
        next();
        return std::make_unique<BooleanType>(file, line);
    }
    Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'boolean'", get(), false);
    return nullptr;
}

// PointerType
auto Parser::parsePointerType() -> TypeNode {
    // std::cout << "parsePointerType" << std::endl;
    auto file = get().file;
    auto line = get().line;

    if (is(TokenType::ASTERISK)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'*'", get(), false);
        return nullptr;
    }

    auto pointeeType = parseType();
    if (!pointeeType) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "type", get(), false);
        return nullptr;
    }

    return std::make_unique<PointerType>(std::move(pointeeType), file, line);
}

// ArrayType
auto Parser::parseArrayType() -> TypeNode {
    // std::cout << "parseArrayType" << std::endl;
    auto file = get().file;
    auto line = get().line;

    if (is(TokenType::LEFT_SQUARE_BRACKET)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'['", get(), false);
        return nullptr;
    }

    auto literal = parseLiteral();
    if (!literal) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "literal", get(), false);
        return nullptr;
    }
    auto integerLiteral = literal->toIntegerLiteral();
    if (!integerLiteral) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "integer literal", get(), false);
        return nullptr;
    }
    auto size = integerLiteral->getValue();

    if (is(TokenType::RIGHT_SQUARE_BRACKET)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'['", get(), false);
        return nullptr;
    }

    auto elementType = parseType();
    if (!elementType) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "type", get(), false);
        return nullptr;
    }

    return std::make_unique<ArrayType>(size, std::move(elementType), file, line);
}

auto Parser::parseTupleType() -> TypeNode {
    // std::cout << "parseTupleType" << std::endl;
    auto file = get().file;
    auto line = get().line;

    if (is(TokenType::LEFT_PARENTHESIS)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'('", get(), false);
        return nullptr;
    }

    bool hasFieldNames = false;
    if (is(TokenType::FULL_STOP)) {
        hasFieldNames = true;
    }

    std::map<std::string, int> fieldNames;
    std::vector<TypeNode> fieldTypes;

    while (!is(TokenType::RIGHT_PARENTHESIS)) {
        std::string fieldName;
        if (hasFieldNames) {
            // parse .
            if (is(TokenType::FULL_STOP)) {
                next();
            } else {
                // std::cout << "parseTupleType error 1" << std::endl;
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'.'", get(), false);
                return nullptr;
            }

            // parseIdentifier
            auto identifier = parseIdentifier();
            if (!identifier) {
                // std::cout << "parseTupleType error 2" << std::endl;
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "identifier", get(), false);
                return nullptr;
            }
            fieldName = identifier->getName();

            // parse :
            if (is(TokenType::COLON)) {
                next();
            } else {
                // std::cout << "parseTupleType error 1" << std::endl;
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "':'", get(), false);
                return nullptr;
            }
        }

        auto fieldType = parseType();
        if (!fieldType) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "type", get(), false);
            return nullptr;
        }
        fieldNames.emplace(fieldName, fieldTypes.size());
        fieldTypes.emplace_back(std::move(fieldType));

        if (is(TokenType::COMMA)) {
            next();
            if (is(TokenType::RIGHT_PARENTHESIS)) {
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "')'", get(), false);
                return nullptr;
            }
            continue;
        }

        if (is(TokenType::RIGHT_PARENTHESIS)) {
            break;
        }

        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "',' or ')'", get(), false);
        return nullptr;
    }

    if (is(TokenType::RIGHT_PARENTHESIS)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "')'", get(), false);
        return nullptr;
    }

    if (hasFieldNames) {
        return std::make_unique<TupleType>(std::make_optional(fieldNames), std::move(fieldTypes), file, line);
    }
    return std::make_unique<TupleType>(std::nullopt, std::move(fieldTypes), file, line);
}

// TypeAlias
auto Parser::parseTypeAlias() -> TypeNode {
    // std::cout << "parseTypeAlias" << std::endl;
    auto file = get().file;
    auto line = get().line;

    if (is(TokenType::IDENTIFIER)) {
        auto name = get().value;
        next();
        return std::make_unique<TypeAlias>(name, file, line);
    }
    Logger::get().raiseUnexpectedTokenError(get().file, get().line, "identifier", get(), false);
    return nullptr;
}

// ExpressionList
auto Parser::parseExpressionList() -> ExpressionListNode {
    // std::cout << "parseExpressionList" << std::endl;
    auto file = get().file;
    auto line = get().line;

    std::vector<ExpressionNode> expressions;

    while (!is(TokenType::RIGHT_PARENTHESIS)) {
        auto expression = parseExpression();
        if (!expression) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }
        expressions.push_back(std::move(expression));

        if (is(TokenType::COMMA)) {
            next();
            if (is(TokenType::RIGHT_PARENTHESIS) || is(TokenType::RIGHT_SQUARE_BRACKET)) {
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
                return nullptr;
            }
            continue;
        }

        if (is(TokenType::RIGHT_PARENTHESIS) || is(TokenType::RIGHT_SQUARE_BRACKET)) {
            break;
        }

        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "',' or closing bracket", get(), false);
        return nullptr;
    }

    return std::make_unique<ExpressionList>(std::move(expressions), file, line);
}

// Expression
auto Parser::parseExpression() -> ExpressionNode {
    // std::cout << "parseExpression" << std::endl;
    return parseBinaryExpression(parseUnaryPrefixExpression(), 0);
}

// IdentifierExpression
auto Parser::parseIdentifierExpression() -> ExpressionNode {
    // std::cout << "parseIdentifierExpression" << std::endl;
    auto file = get().file;
    auto line = get().line;
    auto identifier = parseIdentifier();
    if (!identifier) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "identifier", get(), false);
        return nullptr;
    }
    return std::make_unique<IdentifierExpression>(std::move(identifier), file, line);
}

// LiteralExpression
auto Parser::parseLiteralExpression() -> ExpressionNode {
    // std::cout << "parseLiteralExpression" << std::endl;
    auto file = get().file;
    auto line = get().line;
    auto literal = parseLiteral();
    if (!literal) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "literal", get(), false);
        return nullptr;
    }
    return std::make_unique<LiteralExpression>(std::move(literal), file, line);
}

// PrimaryExpression
auto Parser::parsePrimaryExpression() -> ExpressionNode {
    // std::cout << "parsePrimaryExpression" << std::endl;
    auto file = get().file;
    auto line = get().line;
    if (is(TokenType::LEFT_SQUARE_BRACKET)) {
        next();
        auto expressions = parseExpressionList();
        if (!expressions) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expressions", get(), false);
            return nullptr;
        }
        if (is(TokenType::RIGHT_SQUARE_BRACKET)) {
            next();
            return std::make_unique<ArrayExpression>(std::move(expressions), file, line);
        }
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "']'", get(), false);
        return nullptr;
    }
    if (is(TokenType::LEFT_PARENTHESIS)) {
        next();
        auto expression = parseExpression();
        if (!expression) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }
        std::vector<ExpressionNode> expressions;
        if (is(TokenType::COMMA)) {
            next();
            auto expressionList = parseExpressionList();
            if (!expressionList) {
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expressions", get(), false);
                return nullptr;
            }
            expressions.emplace_back(std::move(expression));
            for (auto &expressionListItem : expressionList->getExpressions()) {
                expressions.emplace_back(std::move(expressionListItem));
            }
        }
        if (is(TokenType::RIGHT_PARENTHESIS)) {
            next();
            if (!expressions.empty()) {
                auto expressionList = std::make_unique<ExpressionList>(std::move(expressions), file, line);
                return std::make_unique<TupleExpression>(std::move(expressionList), file, line);
            }
            return expression;
        }
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "')'", get(), false);
        return nullptr;
    }
    if (is(TokenType::IDENTIFIER)) {
        if (is(TokenType::LEFT_PARENTHESIS, 1)) {
            auto identifier = parseIdentifier();
            next();
            auto arguments = parseExpressionList();
            if (!arguments) {
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expressions", get(), false);
                return nullptr;
            }
            if (is(TokenType::RIGHT_PARENTHESIS)) {
                next();
                auto expression = std::make_unique<FunctionCallExpression>(std::move(identifier), std::move(arguments), file, line);
                return parseUnaryPostfixExpression(std::move(expression));
            }
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "')'", get(), false);
            return nullptr;
        }
        return parseIdentifierExpression();
    }
    if (isLiteral(get().type)) {
        return parseLiteralExpression();
    }
    Logger::get().raiseUnexpectedTokenError(get().file, get().line, "literal", get(), false);
    return nullptr;
}

// UnaryPostfixExpression
auto Parser::parseUnaryPostfixExpression(ExpressionNode operand) -> ExpressionNode {
    // std::cout << "parseUnaryPostfixExpression" << std::endl;
    auto file = get().file;
    auto line = get().line;
    if (!operand) {
        operand = parsePrimaryExpression();
    }

    // ReferenceExpression
    if (is(TokenType::FULL_STOP)) {
        next();

        std::variant<IdentifierNode, LiteralNode> identifierOrLiteral;
        if (is(TokenType::IDENTIFIER)) {
            auto identifier = parseIdentifier();
            if (!identifier) {
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "identifier", get(), false);
                return nullptr;
            }
            identifierOrLiteral = std::move(identifier);
        } else if (is(TokenType::INTEGER_LITERAL)) {
            auto literal = parseLiteral();
            if (!literal) {
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "literal", get(), false);
                return nullptr;
            }
            identifierOrLiteral = std::move(literal);
        } else {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "identifier or literal", get(), false);
            return nullptr;
        }

        auto expression = std::make_unique<ReferenceExpression>(std::move(operand), std::move(identifierOrLiteral), file, line);
        return parseUnaryPostfixExpression(std::move(expression));
    }

    // DereferenceExpression
    if (is(TokenType::HYPHEN_MINUS_GREATER_THAN_SIGN)) {
        next();

        std::variant<IdentifierNode, LiteralNode> identifierOrLiteral;
        if (is(TokenType::IDENTIFIER)) {
            auto identifier = parseIdentifier();
            if (!identifier) {
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "identifier", get(), false);
                return nullptr;
            }
            identifierOrLiteral = std::move(identifier);
        } else if (is(TokenType::INTEGER_LITERAL)) {
            auto literal = parseLiteral();
            if (!literal) {
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "literal", get(), false);
                return nullptr;
            }
            identifierOrLiteral = std::move(literal);
        } else {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "identifier or literal", get(), false);
            return nullptr;
        }

        auto expression = std::make_unique<DereferenceExpression>(std::move(operand), std::move(identifierOrLiteral), file, line);
        return parseUnaryPostfixExpression(std::move(expression));
    }

    // SubscriptExpression
    if (is(TokenType::LEFT_SQUARE_BRACKET)) {
        next();

        auto index = parseExpression();
        if (!index) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }

        if (is(TokenType::RIGHT_SQUARE_BRACKET)) {
            next();

            auto expression = std::make_unique<SubscriptExpression>(std::move(operand), std::move(index), file, line);
            return parseUnaryPostfixExpression(std::move(expression));
        }
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression or ']'", get(), false);
        return nullptr;
    }

    // TypeCastExpression
    if (is(TokenType::AS_KEYWORD)) {
        next();

        auto type = parseType();
        if (!type) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "type", get(), false);
            return nullptr;
        }

        auto expression = std::make_unique<TypeCastExpression>(std::move(operand), std::move(type), file, line);
        return parseUnaryPostfixExpression(std::move(expression));
    }

    return operand;
}

// UnaryPrefixExpression
auto Parser::parseUnaryPrefixExpression() -> ExpressionNode {
    // std::cout << "parseUnaryPrefixExpression" << std::endl;
    // Indirection
    auto file = get().file;
    auto line = get().line;
    if (is(TokenType::ASTERISK)) {
        next();
        auto operand = parseUnaryPrefixExpression();
        if (!operand) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }
        return std::make_unique<IndirectionExpression>(std::move(operand), file, line);
    }

    // AddressOf
    if (is(TokenType::AMPERSAND)) {
        next();
        auto operand = parseUnaryPrefixExpression();
        if (!operand) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }
        return std::make_unique<AddressOfExpression>(std::move(operand), file, line);
    }

    // SizeOf
    if (is(TokenType::SIZEOF_KEYWORD)) {
        next();
        auto operand = parseUnaryPrefixExpression();
        if (!operand) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }
        return std::make_unique<SizeOfExpression>(std::move(operand), file, line);
    }

    // UnaryPlus
    if (is(TokenType::PLUS_SIGN)) {
        next();
        auto operand = parseUnaryPrefixExpression();
        if (!operand) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }
        return std::make_unique<UnaryPlusExpression>(std::move(operand), file, line);
    }

    // UnaryMinus
    if (is(TokenType::HYPHEN_MINUS)) {
        next();
        auto operand = parseUnaryPrefixExpression();
        if (!operand) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }
        return std::make_unique<UnaryMinusExpression>(std::move(operand), file, line);
    }

    // BitwiseNot
    if (is(TokenType::TILDE)) {
        next();
        auto operand = parseUnaryPrefixExpression();
        if (!operand) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }
        return std::make_unique<BitwiseNotExpression>(std::move(operand), file, line);
    }

    // LogicalNot
    if (is(TokenType::EXCLAMATION_MARK)) {
        next();
        auto operand = parseUnaryPrefixExpression();
        if (!operand) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }
        return std::make_unique<LogicalNotExpression>(std::move(operand), file, line);
    }

    return parseUnaryPostfixExpression(nullptr);
}

// BinaryExpression
auto Parser::parseBinaryExpression(ExpressionNode leftOperand, int precedence) -> ExpressionNode {
    // std::cout << "parseBinaryExpression" << std::endl;
    auto file = get().file;
    auto line = get().line;
    while (isBinaryOperator(get().type) && getOperatorPrecedence(get().type) >= precedence) {
        auto operatorType = get().type;
        next();

        auto rightOperand = parseUnaryPrefixExpression();
        if (!rightOperand) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }

        while (isBinaryOperator(get().type) && getOperatorPrecedence(get().type) > getOperatorPrecedence(operatorType)) {
            rightOperand = parseBinaryExpression(std::move(rightOperand), getOperatorPrecedence(operatorType) + 1);
        }

        switch (operatorType) {
        case TokenType::EXCLAMATION_MARK_EQUALS_SIGN:
            leftOperand = std::make_unique<NotEqualExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::PERCENT_SIGN:
            leftOperand = std::make_unique<ModuloExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::PERCENT_SIGN_EQUALS_SIGN:
            leftOperand = std::make_unique<ModuloAssignmentExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::AMPERSAND:
            leftOperand = std::make_unique<BitwiseAndExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::AMPERSAND_EQUALS_SIGN:
            leftOperand = std::make_unique<BitwiseAndAssignmentExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::DOUBLE_AMPERSAND:
            leftOperand = std::make_unique<LogicalAndExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::ASTERISK:
            leftOperand = std::make_unique<MultiplicationExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::ASTERISK_EQUALS_SIGN:
            leftOperand = std::make_unique<MultiplicationAssignmentExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::PLUS_SIGN:
            leftOperand = std::make_unique<AdditionExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::PLUS_SIGN_EQUALS_SIGN:
            leftOperand = std::make_unique<AdditionAssignmentExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::HYPHEN_MINUS:
            leftOperand = std::make_unique<SubtractionExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::HYPHEN_MINUS_EQUALS_SIGN:
            leftOperand = std::make_unique<SubtractionAssignmentExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::SOLIDUS:
            leftOperand = std::make_unique<DivisionExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::SOLIDUS_EQUALS_SIGN:
            leftOperand = std::make_unique<DivisionAssignmentExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::LESS_THAN_SIGN:
            leftOperand = std::make_unique<LessThanExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::DOUBLE_LESS_THAN_SIGN:
            leftOperand = std::make_unique<LeftShiftExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::DOUBLE_LESS_THAN_SIGN_EQUALS_SIGN:
            leftOperand = std::make_unique<LeftShiftAssignmentExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::LESS_THAN_SIGN_EQUALS_SIGN:
            leftOperand = std::make_unique<LessThanOrEqualExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::EQUALS_SIGN:
            leftOperand = std::make_unique<AssignmentExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::DOUBLE_EQUALS_SIGN:
            leftOperand = std::make_unique<EqualExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::GREATER_THAN_SIGN:
            leftOperand = std::make_unique<GreaterThanExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::GREATER_THAN_SIGN_EQUALS_SIGN:
            leftOperand = std::make_unique<GreaterThanOrEqualExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::DOUBLE_GREATER_THAN_SIGN:
            leftOperand = std::make_unique<RightShiftExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::DOUBLE_GREATER_THAN_SIGN_EQUALS_SIGN:
            leftOperand = std::make_unique<RightShiftAssignmentExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::CIRCUMFLEX_ACCENT:
            leftOperand = std::make_unique<BitwiseXorExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::CIRCUMFLEX_ACCENT_EQUALS_SIGN:
            leftOperand = std::make_unique<BitwiseXorAssignmentExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::VERTICAL_LINE:
            leftOperand = std::make_unique<BitwiseOrExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::VERTICAL_LINE_EQUALS_SIGN:
            leftOperand = std::make_unique<BitwiseOrAssignmentExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        case TokenType::DOUBLE_VERTICAL_LINE:
            leftOperand = std::make_unique<LogicalOrExpression>(std::move(leftOperand), std::move(rightOperand), file, line);
            break;
        default:
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "binary operator", get(), false);
            return nullptr;
        }
    }

    return leftOperand;
}

// StatementList
auto Parser::parseStatementList() -> StatementListNode {
    // std::cout << "parseStatementList" << std::endl;
    auto file = get().file;
    auto line = get().line;
    std::vector<StatementNode> statements;
    while (!is(TokenType::RIGHT_CURLY_BRACKET)) {
        auto statement = parseStatement();
        if (!statement) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "statement", get(), false);
            return nullptr;
        }
        statements.push_back(std::move(statement));
    }
    return std::make_unique<StatementList>(std::move(statements), file, line);
}

// Statement
auto Parser::parseStatement() -> StatementNode {
    // std::cout << "parseStatement" << std::endl;
    if (is(TokenType::LEFT_CURLY_BRACKET)) {
        return parseBlockStatement();
    }
    if (is(TokenType::IF_KEYWORD)) {
        return parseIfStatement();
    }
    if (is(TokenType::WHILE_KEYWORD)) {
        return parseWhileStatement();
    }
    if (is(TokenType::FOR_KEYWORD)) {
        return parseForStatement();
    }
    if (is(TokenType::RETURN_KEYWORD)) {
        return parseReturnStatement();
    }
    if (is(TokenType::LET_KEYWORD)) {
        return parseLetStatement();
    }
    return parseExpressionStatement();
}

// BlockStatement
auto Parser::parseBlockStatement() -> StatementNode {
    // std::cout << "parseBlockStatement" << std::endl;
    auto file = get().file;
    auto line = get().line;
    if (is(TokenType::LEFT_CURLY_BRACKET)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'{'", get(), false);
        return nullptr;
    }

    auto statements = parseStatementList();
    if (!statements) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "statements", get(), false);
        return nullptr;
    }

    if (is(TokenType::RIGHT_CURLY_BRACKET)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'}'", get(), false);
        return nullptr;
    }

    return std::make_unique<BlockStatement>(std::move(statements), file, line);
}

// IfStatement
auto Parser::parseIfStatement() -> StatementNode {
    // std::cout << "parseIfStatement" << std::endl;
    auto file = get().file;
    auto line = get().line;
    if (is(TokenType::IF_KEYWORD)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'if'", get(), false);
        return nullptr;
    }

    if (is(TokenType::LEFT_PARENTHESIS)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'('", get(), false);
        return nullptr;
    }

    auto conditionExpression = parseExpression();
    if (!conditionExpression) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
        return nullptr;
    }

    if (is(TokenType::RIGHT_PARENTHESIS)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "')'", get(), false);
        return nullptr;
    }

    auto thenStatement = parseStatement();
    if (!thenStatement) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "statement", get(), false);
        return nullptr;
    }

    if (!is(TokenType::ELSE_KEYWORD)) {
        return std::make_unique<IfStatement>(std::move(conditionExpression), std::move(thenStatement), std::nullopt, file, line);
    }

    next();

    auto elseStatement = parseStatement();
    if (!elseStatement) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "statement", get(), false);
        return nullptr;
    }

    return std::make_unique<IfStatement>(std::move(conditionExpression), std::move(thenStatement), std::make_optional(std::move(elseStatement)), file, line);
}

// WhileStatement
auto Parser::parseWhileStatement() -> StatementNode {
    // std::cout << "parseWhileStatement" << std::endl;
    auto file = get().file;
    auto line = get().line;
    if (is(TokenType::WHILE_KEYWORD)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'while'", get(), false);
        return nullptr;
    }

    if (is(TokenType::LEFT_PARENTHESIS)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'('", get(), false);
        return nullptr;
    }

    auto conditionExpression = parseExpression();
    if (!conditionExpression) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
        return nullptr;
    }

    if (is(TokenType::RIGHT_PARENTHESIS)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "')'", get(), false);
        return nullptr;
    }

    auto bodyStatement = parseStatement();
    if (!bodyStatement) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "statement", get(), false);
        return nullptr;
    }

    return std::make_unique<WhileStatement>(std::move(conditionExpression), std::move(bodyStatement), file, line);
}

// ForStatement
auto Parser::parseForStatement() -> StatementNode {
    // std::cout << "parseForStatement" << std::endl;
    auto file = get().file;
    auto line = get().line;
    if (is(TokenType::FOR_KEYWORD)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'for'", get(), false);
        return nullptr;
    }

    if (is(TokenType::LEFT_PARENTHESIS)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'('", get(), false);
        return nullptr;
    }

    ExpressionNode initializationExpression = nullptr;
    if (!is(TokenType::SEMICOLON)) {
        initializationExpression = parseExpression();
        if (!initializationExpression) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }
    }

    if (is(TokenType::SEMICOLON)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "';'", get(), false);
        return nullptr;
    }

    ExpressionNode conditionExpression = nullptr;
    if (!is(TokenType::SEMICOLON)) {
        conditionExpression = parseExpression();
        if (!conditionExpression) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }
    }

    if (is(TokenType::SEMICOLON)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "';'", get(), false);
        return nullptr;
    }

    ExpressionNode updateExpression = nullptr;
    if (!is(TokenType::RIGHT_PARENTHESIS)) {
        updateExpression = parseExpression();
        if (!updateExpression) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }
    }

    if (is(TokenType::RIGHT_PARENTHESIS)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "')'", get(), false);
        return nullptr;
    }

    auto bodyStatement = parseStatement();
    if (!bodyStatement) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "statement", get(), false);
        return nullptr;
    }

    return std::make_unique<ForStatement>(initializationExpression ? std::make_optional(std::move(initializationExpression)) : std::nullopt, conditionExpression ? std::make_optional(std::move(conditionExpression)) : std::nullopt, updateExpression ? std::make_optional(std::move(updateExpression)) : std::nullopt, std::move(bodyStatement), file, line);
}

// ReturnStatement
auto Parser::parseReturnStatement() -> StatementNode {
    // std::cout << "parseReturnStatement" << std::endl;
    auto file = get().file;
    auto line = get().line;
    if (is(TokenType::RETURN_KEYWORD)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'return'", get(), false);
        return nullptr;
    }

    ExpressionNode resultExpression = nullptr;
    if (!is(TokenType::SEMICOLON)) {
        resultExpression = parseExpression();
    }

    if (is(TokenType::SEMICOLON)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "';'", get(), false);
        return nullptr;
    }

    return std::make_unique<ReturnStatement>(resultExpression ? std::make_optional(std::move(resultExpression)) : std::nullopt, file, line);
}

// LetStatement
auto Parser::parseLetStatement() -> StatementNode {
    // std::cout << "parseLetStatement" << std::endl;
    auto file = get().file;
    auto line = get().line;
    if (is(TokenType::LET_KEYWORD)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'let'", get(), false);
        return nullptr;
    }
    std::vector<IdentifierNode> identifiers;
    IdentifierNode identifier;
    if (is(TokenType::LEFT_PARENTHESIS)) {
        next();
        while (!is(TokenType::RIGHT_PARENTHESIS)) {
            auto identifier = parseIdentifier();
            if (!identifier) {
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "identifier", get(), false);
                return nullptr;
            }
            identifiers.emplace_back(std::move(identifier));
            if (is(TokenType::COMMA)) {
                next();
            } else if (!is(TokenType::RIGHT_PARENTHESIS)) {
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "',' or ')'", get(), false);
                return nullptr;
            }
        }
        if (is(TokenType::RIGHT_PARENTHESIS)) {
            next();
        } else {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "')'", get(), false);
            return nullptr;
        }
    } else {
        identifier = parseIdentifier();
        if (!identifier) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "identifier", get(), false);
            return nullptr;
        }
    }
    if (identifiers.empty() && identifier == nullptr) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "identifier", get(), false);
        return nullptr;
    }
    TypeNode type = nullptr;
    if (is(TokenType::COLON)) {
        next();
        type = parseType();
        if (!type) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "type", get(), false);
            return nullptr;
        }
    }
    ExpressionNode expression = nullptr;
    if (is(TokenType::EQUALS_SIGN)) {
        next();
        expression = parseExpression();
        if (!expression) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
            return nullptr;
        }
    }
    if (is(TokenType::SEMICOLON)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "';'", get(), false);
        return nullptr;
    }
    if (!identifiers.empty()) {
        return std::make_unique<LetStatement>(std::move(identifiers), std::move(type), std::move(expression), file, line);
    }
    return std::make_unique<LetStatement>(std::move(identifier), std::move(type), std::move(expression), file, line);
}

// ExpressionStatement
auto Parser::parseExpressionStatement() -> StatementNode {
    // std::cout << "parseExpressionStatement" << std::endl;
    auto file = get().file;
    auto line = get().line;
    auto expression = parseExpression();
    if (!expression) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "expression", get(), false);
        return nullptr;
    }

    if (is(TokenType::SEMICOLON)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "';'", get(), false);
        return nullptr;
    }

    return std::make_unique<ExpressionStatement>(std::move(expression), file, line);
}

// Declaration
auto Parser::parseDeclaration() -> DeclarationNode {
    // std::cout << "parseDeclaration" << std::endl;
    if (is(TokenType::TYPE_KEYWORD)) {
        return parseTypeDeclaration();
    }
    if (is(TokenType::FUNCTION_KEYWORD)) {
        return parseFunctionDeclaration();
    }
    Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'type' or 'function' keyword", get(), false);
    return nullptr;
}

// TypeDeclaration
auto Parser::parseTypeDeclaration() -> TypeDeclarationNode {
    // std::cout << "parseTypeDeclaration" << std::endl;
    auto file = get().file;
    auto line = get().line;

    if (is(TokenType::TYPE_KEYWORD)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(file, line, "'type' keyword", get(), false);
        return nullptr;
    }

    StructuralOrNominal structuralOrNominal;
    if (is(TokenType::STRUCTURAL_KEYWORD)) {
        structuralOrNominal = StructuralOrNominal::Structural;
        next();
    } else if (is(TokenType::NOMINAL_KEYWORD)) {
        structuralOrNominal = StructuralOrNominal::Nominal;
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(file, line, "'structural' or 'nominal' keyword", get(), false);
        return nullptr;
    }

    auto identifier = parseIdentifier();
    if (!identifier) {
        Logger::get().raiseUnexpectedTokenError(file, line, "identifier", get(), false);
        return nullptr;
    }

    if (is(TokenType::EQUALS_SIGN)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(file, line, "'='", get(), false);
        return nullptr;
    }

    auto type = parseType();
    if (!type) {
        Logger::get().raiseUnexpectedTokenError(file, line, "type", get(), false);
        return nullptr;
    }

    if (is(TokenType::SEMICOLON)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(file, line, "';'", get(), false);
        return nullptr;
    }

    return std::make_unique<TypeDeclaration>(std::move(identifier), std::move(type), structuralOrNominal, file, line);
}

// Parameter
auto Parser::parseParameter() -> ParameterNode {
    // std::cout << "parseParameter" << std::endl;
    auto file = get().file;
    auto line = get().line;

    auto identifier = parseIdentifier();
    if (!identifier) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "identifier", get(), false);
        return nullptr;
    }

    if (is(TokenType::COLON)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "':'", get(), false);
        return nullptr;
    }

    auto type = parseType();
    if (!type) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "type", get(), false);
        return nullptr;
    }

    return std::make_unique<Parameter>(std::move(identifier), std::move(type), file, line);
}

// ParameterList
auto Parser::parseParameterList() -> ParameterListNode {
    // std::cout << "parseParameterList" << std::endl;
    auto file = get().file;
    auto line = get().line;

    std::vector<ParameterNode> parameters;

    while (!is(TokenType::RIGHT_PARENTHESIS)) {
        auto parameter = parseParameter();
        if (!parameter) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "parameter", get(), false);
            return nullptr;
        }
        parameters.push_back(std::move(parameter));

        if (is(TokenType::COMMA)) {
            next();
            if (is(TokenType::RIGHT_PARENTHESIS)) {
                Logger::get().raiseUnexpectedTokenError(get().file, get().line, "parameter", get(), false);
                return nullptr;
            }
            continue;
        }

        if (is(TokenType::RIGHT_PARENTHESIS)) {
            break;
        }

        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "',' or ')'", get(), false);
        return nullptr;
    }

    return std::make_unique<ParameterList>(std::move(parameters), file, line);
}

// FunctionDeclaration
auto Parser::parseFunctionDeclaration() -> FunctionDeclarationNode {
    // std::cout << "parseFunctionDeclaration" << std::endl;
    auto file = get().file;
    auto line = get().line;
    if (is(TokenType::FUNCTION_KEYWORD)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'function' keyword", get(), false);
        return nullptr;
    }

    auto identifier = parseIdentifier();
    if (!identifier) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "identifier", get(), false);
        return nullptr;
    }

    if (is(TokenType::LEFT_PARENTHESIS)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'('", get(), false);
        return nullptr;
    }

    auto parameters = parseParameterList();
    if (!parameters) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "parameters", get(), false);
        return nullptr;
    }

    if (is(TokenType::RIGHT_PARENTHESIS)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "')'", get(), false);
        return nullptr;
    }

    TypeNode type;
    if (is(TokenType::HYPHEN_MINUS_GREATER_THAN_SIGN)) {
        next();
        type = parseType();
        if (!type) {
            Logger::get().raiseUnexpectedTokenError(get().file, get().line, "type", get(), false);
            return nullptr;
        }
    } else {
        type = std::make_unique<VoidType>(file, line);
    }

    if (is(TokenType::LEFT_CURLY_BRACKET)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'{'", get(), false);
        return nullptr;
    }

    auto statements = parseStatementList();
    if (!statements) {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "statements", get(), false);
        return nullptr;
    }

    if (is(TokenType::RIGHT_CURLY_BRACKET)) {
        next();
    } else {
        Logger::get().raiseUnexpectedTokenError(get().file, get().line, "'}'", get(), false);
        return nullptr;
    }

    return std::make_unique<FunctionDeclaration>(std::move(identifier), std::move(parameters), std::move(type), std::move(statements), file, line);
}

auto Parser::parse(std::map<std::string, TypeDeclarationNode> &types, std::map<std::string, FunctionDeclarationNode> &functions) -> bool {
    while (!is(TokenType::END_OF_FILE)) {
        auto file = get().file;
        auto line = get().line;
        if (is(TokenType::TYPE_KEYWORD)) {
            auto declaration = parseTypeDeclaration();
            if (!declaration) {
                Logger::get().raiseUnexpectedTokenError(file, line, "type declaration", get(), false);
                return false;
            }
            if (types.count(declaration->getName()) != 0 || functions.count(declaration->getName()) != 0) {
                Logger::get().raiseRedeclaredTypeNameError(file, line, declaration->getName(), false);
                return false;
            }
            types.emplace(declaration->getName(), std::move(declaration));
        } else if (is(TokenType::FUNCTION_KEYWORD)) {
            auto declaration = parseFunctionDeclaration();
            if (!declaration) {
                Logger::get().raiseUnexpectedTokenError(file, line, "function declaration", get(), false);
                return false;
            }
            if (types.count(declaration->getName()) != 0) {
                Logger::get().raiseRedeclaredFunctionNameError(file, line, declaration->getName(), false);
                return false;
            }
            if (functions.count(declaration->getName()) != 0) {
                Logger::get().raiseRedeclaredFunctionNameError(file, line, declaration->getName(), false);
                return false;
            }
            if (declaration->getName() == "read") {
                Logger::get().raiseRedeclaredFunctionNameError(file, line, declaration->getName(), false);
                return false;
            }
            if (declaration->getName() == "write") {
                Logger::get().raiseRedeclaredFunctionNameError(file, line, declaration->getName(), false);
                return false;
            }
            if (declaration->getName() == "open") {
                Logger::get().raiseRedeclaredFunctionNameError(file, line, declaration->getName(), false);
                return false;
            }
            if (declaration->getName() == "close") {
                Logger::get().raiseRedeclaredFunctionNameError(file, line, declaration->getName(), false);
                return false;
            }
            if (declaration->getName() == "alloc") {
                Logger::get().raiseRedeclaredFunctionNameError(file, line, declaration->getName(), false);
                return false;
            }
            if (declaration->getName() == "dealloc") {
                Logger::get().raiseRedeclaredFunctionNameError(file, line, declaration->getName(), false);
                return false;
            }
            functions.emplace(declaration->getName(), std::move(declaration));
        } else {
            Logger::get().raiseUnexpectedTokenError(file, line, "'type' or 'function' keyword", get(), false);
            return false;
        }
    }
    return true;
}
