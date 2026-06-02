#ifndef EXPRESSION_HPP
#define EXPRESSION_HPP

#include "identifier.hpp"
#include "intermediate.hpp"
#include "literal.hpp"
#include "type.hpp"

#include <string>

/* ============================== EXPRESSION ============================== */

class Expression;
using ExpressionNode = std::unique_ptr<Expression>;

// ExpressionList
class ExpressionList {
private:
    std::vector<ExpressionNode> expressions;
    std::vector<TypeNode> inferredTypes;
    std::string file;
    int line;
    bool isTyped = false;

public:
    ExpressionList(std::vector<ExpressionNode> expressions, std::string file, int line) : expressions(std::move(expressions)), file(std::move(file)), line(line) {}
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::vector<std::pair<std::vector<Instruction>, Register>>;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string;
    auto generateSourceCode() -> std::string;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::vector<std::optional<TypeNode>>;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, std::vector<TypeNode> &impliedTypes) -> bool;
    auto getExpressions() -> std::vector<ExpressionNode> &;
};
using ExpressionListNode = std::unique_ptr<ExpressionList>;

// Expression
class Expression {
protected:
    TypeNode inferredType = nullptr;
    bool isTyped = false;

public:
    virtual ~Expression() = default;
    virtual auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> = 0;
    virtual auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string = 0;
    virtual auto generateSourceCode() -> std::string = 0;
    virtual auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> = 0;
    virtual auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool = 0;
    virtual auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool = 0;

    auto getInferredType() -> TypeNode &;
};
using ExpressionNode = std::unique_ptr<Expression>;

// IdentifierExpression
class IdentifierExpression : public Expression {
private:
    IdentifierNode identifier;
    std::string file;
    int line;

public:
    IdentifierExpression(IdentifierNode identifier, std::string file, int line) : identifier(std::move(identifier)), file(std::move(file)), line(line) {}
    ~IdentifierExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// LiteralExpression
class LiteralExpression : public Expression {
private:
    LiteralNode literal;
    std::string file;
    int line;

public:
    LiteralExpression(LiteralNode literal, std::string file, int line) : literal(std::move(literal)), file(std::move(file)), line(line) {}
    ~LiteralExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// ArrayExpression
class ArrayExpression : public Expression {
private:
    ExpressionListNode expressions;
    std::string file;
    int line;

public:
    ArrayExpression(ExpressionListNode expressions, std::string file, int line) : expressions(std::move(expressions)), file(std::move(file)), line(line) {}
    ~ArrayExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// TupleExpression
class TupleExpression : public Expression {
private:
    ExpressionListNode expressions;
    std::string file;
    int line;

public:
    TupleExpression(ExpressionListNode expressions, std::string file, int line) : expressions(std::move(expressions)), file(std::move(file)), line(line) {}
    ~TupleExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// ReferenceExpression
class ReferenceExpression : public Expression {
private:
    ExpressionNode operand;
    std::variant<IdentifierNode, LiteralNode> identifierOrLiteral;
    std::string file;
    int line;

public:
    ReferenceExpression(ExpressionNode operand, std::variant<IdentifierNode, LiteralNode> identifierOrLiteral, std::string file, int line) : operand(std::move(operand)), identifierOrLiteral(std::move(identifierOrLiteral)), file(std::move(file)), line(line) {}
    ~ReferenceExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// DereferenceExpression
class DereferenceExpression : public Expression {
private:
    ExpressionNode operand;
    std::variant<IdentifierNode, LiteralNode> identifierOrLiteral;
    std::string file;
    int line;

public:
    DereferenceExpression(ExpressionNode operand, std::variant<IdentifierNode, LiteralNode> identifierOrLiteral, std::string file, int line) : operand(std::move(operand)), identifierOrLiteral(std::move(identifierOrLiteral)), file(std::move(file)), line(line) {}
    ~DereferenceExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// SubscriptExpression
class SubscriptExpression : public Expression {
private:
    ExpressionNode operand;
    ExpressionNode index;
    std::string file;
    int line;

public:
    SubscriptExpression(ExpressionNode operand, ExpressionNode index, std::string file, int line) : operand(std::move(operand)), index(std::move(index)), file(std::move(file)), line(line) {}
    ~SubscriptExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// FunctionCallExpression
class FunctionCallExpression : public Expression {
private:
    IdentifierNode operand;
    ExpressionListNode arguments;
    std::string file;
    int line;

public:
    FunctionCallExpression(IdentifierNode operand, ExpressionListNode arguments, std::string file, int line) : operand(std::move(operand)), arguments(std::move(arguments)), file(std::move(file)), line(line) {}
    ~FunctionCallExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// TypeCastExpression
class TypeCastExpression : public Expression {
private:
    ExpressionNode operand;
    TypeNode type;
    std::string file;
    int line;

public:
    TypeCastExpression(ExpressionNode operand, TypeNode type, std::string file, int line) : operand(std::move(operand)), type(std::move(type)), file(std::move(file)), line(line) {}
    ~TypeCastExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// IndirectionExpression
class IndirectionExpression : public Expression {
private:
    ExpressionNode operand;
    std::string file;
    int line;

public:
    IndirectionExpression(ExpressionNode operand, std::string file, int line) : operand(std::move(operand)), file(std::move(file)), line(line) {}
    ~IndirectionExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// AddressOfExpression
class AddressOfExpression : public Expression {
private:
    ExpressionNode operand;
    std::string file;
    int line;

public:
    AddressOfExpression(ExpressionNode operand, std::string file, int line) : operand(std::move(operand)), file(std::move(file)), line(line) {}
    ~AddressOfExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// SizeOfExpression
class SizeOfExpression : public Expression {
private:
    ExpressionNode operand;
    std::string file;
    int line;

public:
    SizeOfExpression(ExpressionNode operand, std::string file, int line) : operand(std::move(operand)), file(std::move(file)), line(line) {}
    ~SizeOfExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// UnaryPlusExpression
class UnaryPlusExpression : public Expression {
private:
    ExpressionNode operand;
    std::string file;
    int line;

public:
    UnaryPlusExpression(ExpressionNode operand, std::string file, int line) : operand(std::move(operand)), file(std::move(file)), line(line) {}
    ~UnaryPlusExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// UnaryMinusExpression
class UnaryMinusExpression : public Expression {
private:
    ExpressionNode operand;
    std::string file;
    int line;

public:
    UnaryMinusExpression(ExpressionNode operand, std::string file, int line) : operand(std::move(operand)), file(std::move(file)), line(line) {}
    ~UnaryMinusExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// BitwiseNotExpression
class BitwiseNotExpression : public Expression {
private:
    ExpressionNode operand;
    std::string file;
    int line;

public:
    BitwiseNotExpression(ExpressionNode operand, std::string file, int line) : operand(std::move(operand)), file(std::move(file)), line(line) {}
    ~BitwiseNotExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// LogicalNotExpression
class LogicalNotExpression : public Expression {
private:
    ExpressionNode operand;
    std::string file;
    int line;

public:
    LogicalNotExpression(ExpressionNode operand, std::string file, int line) : operand(std::move(operand)), file(std::move(file)), line(line) {}
    ~LogicalNotExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// MultiplicationExpression
class MultiplicationExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    MultiplicationExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~MultiplicationExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// DivisionExpression
class DivisionExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    DivisionExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~DivisionExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// ModuloExpression
class ModuloExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    ModuloExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~ModuloExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// AdditionExpression
class AdditionExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    AdditionExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~AdditionExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// SubtractionExpression
class SubtractionExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    SubtractionExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~SubtractionExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// LeftShiftExpression
class LeftShiftExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    LeftShiftExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~LeftShiftExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// RightShiftExpression
class RightShiftExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    RightShiftExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~RightShiftExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// LessThanExpression
class LessThanExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    LessThanExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~LessThanExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// LessThanOrEqualExpression
class LessThanOrEqualExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    LessThanOrEqualExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~LessThanOrEqualExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// GreaterThanExpression
class GreaterThanExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    GreaterThanExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~GreaterThanExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// GreaterThanOrEqualExpression
class GreaterThanOrEqualExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    GreaterThanOrEqualExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~GreaterThanOrEqualExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// EqualExpression
class EqualExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    EqualExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~EqualExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// NotEqualExpression
class NotEqualExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    NotEqualExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~NotEqualExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// BitwiseAndExpression
class BitwiseAndExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    BitwiseAndExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~BitwiseAndExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// BitwiseXorExpression
class BitwiseXorExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    BitwiseXorExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~BitwiseXorExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// BitwiseOrExpression
class BitwiseOrExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    BitwiseOrExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~BitwiseOrExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// LogicalAndExpression
class LogicalAndExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    LogicalAndExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~LogicalAndExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// LogicalOrExpression
class LogicalOrExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    LogicalOrExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~LogicalOrExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// AssignmentExpression
class AssignmentExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    AssignmentExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~AssignmentExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// MultiplicationAssignmentExpression
class MultiplicationAssignmentExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    MultiplicationAssignmentExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~MultiplicationAssignmentExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// DivisionAssignmentExpression
class DivisionAssignmentExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    DivisionAssignmentExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~DivisionAssignmentExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// ModuloAssignmentExpression
class ModuloAssignmentExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    ModuloAssignmentExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~ModuloAssignmentExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// AdditionAssignmentExpression
class AdditionAssignmentExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    AdditionAssignmentExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~AdditionAssignmentExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// SubtractionAssignmentExpression
class SubtractionAssignmentExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    SubtractionAssignmentExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~SubtractionAssignmentExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// LeftShiftAssignmentExpression
class LeftShiftAssignmentExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    LeftShiftAssignmentExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~LeftShiftAssignmentExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// RightShiftAssignmentExpression
class RightShiftAssignmentExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    RightShiftAssignmentExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~RightShiftAssignmentExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// BitwiseAndAssignmentExpression
class BitwiseAndAssignmentExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    BitwiseAndAssignmentExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~BitwiseAndAssignmentExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// BitwiseXorAssignmentExpression
class BitwiseXorAssignmentExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    BitwiseXorAssignmentExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~BitwiseXorAssignmentExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

// BitwiseOrAssignmentExpression
class BitwiseOrAssignmentExpression : public Expression {
private:
    ExpressionNode leftOperand;
    ExpressionNode rightOperand;
    std::string file;
    int line;

public:
    BitwiseOrAssignmentExpression(ExpressionNode leftOperand, ExpressionNode rightOperand, std::string file, int line) : leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), file(std::move(file)), line(line) {}
    ~BitwiseOrAssignmentExpression() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool override;
    auto isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool override;
};

#endif
