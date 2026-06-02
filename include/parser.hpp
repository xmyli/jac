#ifndef PARSER_HPP
#define PARSER_HPP

#include "declaration.hpp"
#include "expression.hpp"
#include "identifier.hpp"
#include "literal.hpp"
#include "statement.hpp"
#include "token.hpp"

#include <map>
#include <set>
#include <vector>

class Parser {
private:
    std::vector<Token> tokens;
    int currentIndex;
    std::map<TokenType, int> operatorPrecedence;
    bool hasError = false;

    auto getOperatorPrecedence(TokenType type) -> int;

    auto is(TokenType type) -> bool;
    auto is(TokenType type, int k) -> bool;
    auto get() -> Token;
    void next();

    auto parseIdentifier() -> IdentifierNode;

    auto parseLiteral() -> LiteralNode;
    auto parseIntegerLiteral() -> LiteralNode;
    auto parseFloatLiteral() -> LiteralNode;
    auto parseBooleanLiteral() -> LiteralNode;
    auto parseCharacterLiteral() -> LiteralNode;
    auto parseStringLiteral() -> LiteralNode;

    auto parseType() -> TypeNode;
    auto parseVoidType() -> TypeNode;
    auto parseIntegerType() -> TypeNode;
    auto parseFloatType() -> TypeNode;
    auto parseBooleanType() -> TypeNode;
    auto parsePointerType() -> TypeNode;
    auto parseArrayType() -> TypeNode;
    auto parseTupleType() -> TypeNode;
    auto parseTypeAlias() -> TypeNode;

    auto parseExpressionList() -> ExpressionListNode;
    auto parseExpression() -> ExpressionNode;
    auto parseIdentifierExpression() -> ExpressionNode;
    auto parseLiteralExpression() -> ExpressionNode;
    auto parsePrimaryExpression() -> ExpressionNode;
    auto parseUnaryPostfixExpression(ExpressionNode) -> ExpressionNode;
    auto parseUnaryPrefixExpression() -> ExpressionNode;
    auto parseBinaryExpression(ExpressionNode, int) -> ExpressionNode;

    auto parseStatementList() -> StatementListNode;
    auto parseStatement() -> StatementNode;
    auto parseBlockStatement() -> StatementNode;
    auto parseIfStatement() -> StatementNode;
    auto parseWhileStatement() -> StatementNode;
    auto parseForStatement() -> StatementNode;
    auto parseReturnStatement() -> StatementNode;
    auto parseLetStatement() -> StatementNode;
    auto parseExpressionStatement() -> StatementNode;

    auto parseDeclaration() -> DeclarationNode;
    auto parseTypeDeclaration() -> TypeDeclarationNode;
    auto parseParameter() -> ParameterNode;
    auto parseParameterList() -> ParameterListNode;
    auto parseFunctionDeclaration() -> FunctionDeclarationNode;

public:
    Parser(std::vector<Token> &tokens);
    auto parse(std::map<std::string, TypeDeclarationNode> &types, std::map<std::string, FunctionDeclarationNode> &functions) -> bool;
    [[nodiscard]] auto error() const -> bool { return hasError; }
};

#endif
