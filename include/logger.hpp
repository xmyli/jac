#ifndef LOGGER_HPP
#define LOGGER_HPP

#include "expression.hpp"
#include "identifier.hpp"
#include "literal.hpp"
#include "token.hpp"
#include "type.hpp"

#include <iostream>
#include <stack>
#include <string>
#include <vector>

enum class ErrorType {
    InternalError,
    LexicalError,
    SyntaxError,
    SemanticError
};

class Logger {
private:
    std::map<std::string, std::vector<std::string>> lines;
    std::stack<std::string> messages;

public:
    static auto get() -> Logger & {
        static Logger instance;
        return instance;
    }

    void setLines(const std::string &file, std::vector<std::string> &lines);
    auto hasErrors() -> bool;
    void dumpErrors();

    auto generateErrorMessage(ErrorType type, const std::string &file, int line, const std::string &message) -> std::string;
    void raiseInternalError(const std::string &file, int line, const std::string &cause);
    void raiseIllegalPrefixError(const std::string &file, int line, const std::string &buffer, bool shouldIgnoreError);
    void raiseIllegalSuffixError(const std::string &file, int line, const std::string &buffer, bool shouldIgnoreError);
    void raiseIllegalTokenError(const std::string &file, int line, const std::string &buffer, bool shouldIgnoreError);
    void raiseUnexpectedTokenError(const std::string &file, int line, const std::string &expected, const Token &unexpected, bool shouldIgnoreError);
    void raiseUndeclaredIdentifierNameError(const std::string &file, int line, Identifier &identifier, bool shouldIgnoreError);
    void raiseUndeclaredTypeNameError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError);
    void raiseUndeclaredFunctionNameError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError);
    void raiseRedeclaredIdentifierNameError(const std::string &file, int line, Identifier &identifier, bool shouldIgnoreError);
    void raiseRedeclaredTypeNameError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError);
    void raiseRedeclaredFunctionNameError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError);
    void raiseAmbiguousIdentifierTypeError(const std::string &file, int line, Identifier &identifier, bool shouldIgnoreError);
    void raiseIncompleteIdentifierTypeError(const std::string &file, int line, const std::string &name, TypeNode &type, bool shouldIgnoreError);
    void raiseAmbiguousLiteralTypeError(const std::string &file, int line, Literal &literal, bool shouldIgnoreError);
    void raiseTypeResolutionFailureError(const std::string &file, int line, bool shouldIgnoreError);
    void raiseTypeResolutionFailureError(const std::string &file, int line, Expression &expression, bool shouldIgnoreError);
    void raiseInvalidFieldNameError(const std::string &file, int line, TupleTypeNode &tupleType, const std::string &fieldName, bool shouldIgnoreError);
    void raiseInvalidFieldIndexError(const std::string &file, int line, TupleTypeNode &tupleType, int fieldIndex, bool shouldIgnoreError);
    void raiseIllegalFunctionCallError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError);
    void raiseIllegalTypeCastError(const std::string &file, int line, TypeNode &fromType, TypeNode &toType, bool shouldIgnoreError);
    void raiseAddressOfTemporaryValueError(const std::string &file, int line, ExpressionNode &expression, bool shouldIgnoreError);
    void raiseAssignmentToTemporaryValueError(const std::string &file, int line, ExpressionNode &expression, bool shouldIgnoreError);
    void raiseIllegalOperandTypeError(const std::string &file, int line, ExpressionNode &operand, const std::string &operation, bool shouldIgnoreError);
    void raiseIllegalOperandTypeError(const std::string &file, int line, ExpressionNode &leftOperand, ExpressionNode &rightOperand, const std::string &operation, bool shouldIgnoreError);
    void raiseMismatchedElementTypeError(const std::string &file, int line, ExpressionListNode &expressions, bool shouldIgnoreError);
    void raiseMismatchedArgumentTypeError(const std::string &file, int line, const std::string &function, TypeListNode &parameterTypes, ExpressionListNode &arguments, TypeListNode &argumentTypes, bool shouldIgnoreError);
    void raiseMismatchedOperandTypeError(const std::string &file, int line, const std::string &operation, ExpressionNode &leftOperand, ExpressionNode &rightOperand, bool shouldIgnoreError);
    void raiseInitializationTypeMismatchError(const std::string &file, int line, TypeNode &declaredType, ExpressionNode &initialValue, bool shouldIgnoreError);
    void raiseMismatchedReturnTypeError(const std::string &file, int line, TypeNode &returnType, ExpressionNode &returnedValue, bool shouldIgnoreError);
    void raiseUnexpectedReturnValueError(const std::string &file, int line, ExpressionNode &returnedValue, bool shouldIgnoreError);
    void raiseMissingReturnValueError(const std::string &file, int line, bool shouldIgnoreError);
    void raiseMissingReturnStatementError(const std::string &file, int line, const std::string &function, bool shouldIgnoreError);
    void raiseIllegalDestructureTypeError(const std::string &file, int line, ExpressionNode &expression, bool shouldIgnoreError);
    void raiseDestructureLengthMismatchError(const std::string &file, int line, size_t identifierCount, size_t fieldCount, bool shouldIgnoreError);
    void raiseUndefinedTypeSizeError(const std::string &file, int line, Type &type, bool recursive, bool shouldIgnoreError);
    void raiseIllegalTypeDeclarationError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError);
    void raiseIllegalFunctionDeclarationError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError);
};

#endif
