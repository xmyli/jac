#ifndef STATEMENT_HPP
#define STATEMENT_HPP

#include "expression.hpp"
#include "type.hpp"

#include <memory>
#include <string>

/* ============================== STATEMENT ============================== */

enum class ReturnTypeStatus {
    ReturnsCorrectType,
    ReturnsIncorrectType,
    DoesNotReturn
};

class Statement;
using StatementNode = std::unique_ptr<Statement>;

// StatementList
class StatementList {
private:
    std::vector<StatementNode> statements;
    std::string file;
    int line;
    bool isTyped = false;

public:
    StatementList(std::vector<StatementNode> statements, std::string file, int line) : statements(std::move(statements)), file(std::move(file)), line(line) {}
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction>;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string;
    auto generateSourceCode(int indentation) -> std::string;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool;
    auto verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool;
};
using StatementListNode = std::unique_ptr<StatementList>;

// Statement
class Statement {
protected:
    bool isTyped = false;

public:
    virtual ~Statement() = default;
    virtual auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> = 0;
    virtual auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string = 0;
    virtual auto generateSourceCode(int indentation) -> std::string = 0;
    virtual auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool = 0;
    virtual auto verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus = 0;
    virtual auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool = 0;
};
using StatementNode = std::unique_ptr<Statement>;

// BlockStatement
class BlockStatement : public Statement {
private:
    StatementListNode statements;
    LocalSymbolTableReference scope;
    std::string file;
    int line;

public:
    BlockStatement(StatementListNode statements, std::string file, int line) : statements(std::move(statements)), file(std::move(file)), line(line) {}
    ~BlockStatement() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode(int indentation) -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool override;
    auto verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool override;
};

// IfStatement
class IfStatement : public Statement {
private:
    ExpressionNode conditionExpression;
    StatementNode thenStatement;
    std::optional<StatementNode> elseStatement;
    std::string file;
    int line;

public:
    IfStatement(ExpressionNode conditionExpression, StatementNode thenStatement, std::optional<StatementNode> elseStatement, std::string file, int line) : conditionExpression(std::move(conditionExpression)), thenStatement(std::move(thenStatement)), elseStatement(std::move(elseStatement)), file(std::move(file)), line(line) {}
    ~IfStatement() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode(int indentation) -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool override;
    auto verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool override;
};

// WhileStatement
class WhileStatement : public Statement {
private:
    ExpressionNode conditionExpression;
    StatementNode bodyStatement;
    std::string file;
    int line;

public:
    WhileStatement(ExpressionNode conditionExpression, StatementNode bodyStatement, std::string file, int line) : conditionExpression(std::move(conditionExpression)), bodyStatement(std::move(bodyStatement)), file(std::move(file)), line(line) {}
    ~WhileStatement() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode(int indentation) -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool override;
    auto verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool override;
};

// ForStatement
class ForStatement : public Statement {
private:
    std::optional<ExpressionNode> initializationExpression;
    std::optional<ExpressionNode> conditionExpression;
    std::optional<ExpressionNode> updateExpression;
    StatementNode bodyStatement;
    std::string file;
    int line;

public:
    ForStatement(std::optional<ExpressionNode> initializationExpression, std::optional<ExpressionNode> conditionExpression, std::optional<ExpressionNode> updateExpression, StatementNode bodyStatement, std::string file, int line) : initializationExpression(std::move(initializationExpression)), conditionExpression(std::move(conditionExpression)), updateExpression(std::move(updateExpression)), bodyStatement(std::move(bodyStatement)), file(std::move(file)), line(line) {}
    ~ForStatement() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode(int indentation) -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool override;
    auto verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool override;
};

// ReturnStatement
class ReturnStatement : public Statement {
private:
    std::optional<ExpressionNode> resultExpression;
    std::string file;
    int line;

public:
    ReturnStatement(std::optional<ExpressionNode> resultExpression, std::string file, int line) : resultExpression(std::move(resultExpression)), file(std::move(file)), line(line) {}
    ~ReturnStatement() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode(int indentation) -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool override;
    auto verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool override;
};

// LetStatement
class LetStatement : public Statement {
private:
    std::variant<std::vector<IdentifierNode>, IdentifierNode> identifiers;
    TypeNode type;
    ExpressionNode expression;
    std::string file;
    int line;

public:
    LetStatement(std::variant<std::vector<IdentifierNode>, IdentifierNode> identifiers, TypeNode type, ExpressionNode expression, std::string file, int line) : identifiers(std::move(identifiers)), type(std::move(type)), expression(std::move(expression)), file(std::move(file)), line(line) {}
    ~LetStatement() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode(int indentation) -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool override;
    auto verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool override;
};

// ExpressionStatement
class ExpressionStatement : public Statement {
private:
    ExpressionNode expression;
    std::string file;
    int line;

public:
    ExpressionStatement(ExpressionNode expression, std::string file, int line) : expression(std::move(expression)), file(std::move(file)), line(line) {}
    ~ExpressionStatement() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode(int indentation) -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool override;
    auto verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool override;
};

#endif
