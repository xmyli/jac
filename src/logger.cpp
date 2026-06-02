#include "../include/logger.hpp"

void Logger::setLines(const std::string &file, std::vector<std::string> &lines) {
    this->lines[file] = lines;
}

auto Logger::hasErrors() -> bool {
    return !messages.empty();
}

void Logger::dumpErrors() {
    while (!messages.empty()) {
        auto message = messages.top();
        std::cout << message;
        messages.pop();
    }
    std::cout << "Unable to compile, aborted." << std::endl;
}

auto Logger::generateErrorMessage(ErrorType type, const std::string &file, int line, const std::string &message) -> std::string {
    std::string result;
    result += "[";
    result += file;
    result += ":";
    result += std::to_string(line);
    result += "] ";
    switch (type) {
    case ErrorType::InternalError:
        result += "Internal Error: ";
        break;
    case ErrorType::LexicalError:
        result += "Lexical Error: ";
        break;
    case ErrorType::SyntaxError:
        result += "Syntax Error: ";
        break;
    case ErrorType::SemanticError:
        result += "Semantic Error: ";
        break;
    }
    result += message + "\n";
    auto size = static_cast<int>(lines.at(file).size());
    if (line > size) {
        line = size;
    }
    for (int i = line - 2; i < line + 1; i++) {
        if (i >= 0 && i < size) {
            if (i + 1 == line) {
                result += "-> ";
            } else {
                result += "   ";
            }
            result += std::to_string(i + 1);
            result += " | ";
            result += lines.at(file).at(i);
            result += "\n";
        }
    }

    return result;
}

void Logger::raiseInternalError(const std::string &file, int line, const std::string &cause) {
    messages.push(generateErrorMessage(ErrorType::InternalError, file, line, cause));
}

void Logger::raiseIllegalPrefixError(const std::string &file, int line, const std::string &buffer, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Illegal prefix for literal '" + buffer + "'.";
    messages.push(generateErrorMessage(ErrorType::LexicalError, file, line, message));
}

void Logger::raiseIllegalSuffixError(const std::string &file, int line, const std::string &buffer, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Illegal suffix for literal '" + buffer + "'.";
    messages.push(generateErrorMessage(ErrorType::LexicalError, file, line, message));
}

void Logger::raiseIllegalTokenError(const std::string &file, int line, const std::string &buffer, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "'" + buffer + "' is not a legal token.";
    messages.push(generateErrorMessage(ErrorType::LexicalError, file, line, message));
}

void Logger::raiseUnexpectedTokenError(const std::string &file, int line, const std::string &expected, const Token &unexpected, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Expected " + expected + ", but found '" + unexpected.value + unexpected.suffix + "'.";
    messages.push(generateErrorMessage(ErrorType::SyntaxError, file, line, message));
}

void Logger::raiseUndeclaredIdentifierNameError(const std::string &file, int line, Identifier &identifier, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Identifier '" + identifier.generateSourceCode() + "' is not declared yet.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseUndeclaredTypeNameError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Type '" + name + "' does not exist.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseUndeclaredFunctionNameError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Function '" + name + "' does not exist.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseRedeclaredIdentifierNameError(const std::string &file, int line, Identifier &identifier, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Identifier '" + identifier.generateSourceCode() + "' is declared multiple times.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseRedeclaredTypeNameError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Type '" + name + "' is declared multiple times.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseRedeclaredFunctionNameError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Function '" + name + "' is declared multiple times.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseAmbiguousIdentifierTypeError(const std::string &file, int line, Identifier &identifier, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Identifier '" + identifier.generateSourceCode() + "' does not have a defined type.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseIncompleteIdentifierTypeError(const std::string &file, int line, const std::string &name, TypeNode &type, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Variable '" + name + "' has incomplete type '" + type->generateSourceCode() + "'.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseAmbiguousLiteralTypeError(const std::string &file, int line, Literal &literal, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Literal '" + literal.generateSourceCode() + "' does not have a defined type.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseTypeResolutionFailureError(const std::string &file, int line, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    const auto *message = "Failed to resolve the types of expressions in statement.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}
void Logger::raiseTypeResolutionFailureError(const std::string &file, int line, Expression &expression, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Failed to resolve the type of '" + expression.generateSourceCode() + "'.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseInvalidFieldNameError(const std::string &file, int line, TupleTypeNode &tupleType, const std::string &fieldName, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Tuple of type '" + tupleType->generateSourceCode() + "' does not contain field with name '" + fieldName + "'.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseInvalidFieldIndexError(const std::string &file, int line, TupleTypeNode &tupleType, int fieldIndex, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Tuple of type '" + tupleType->generateSourceCode() + "' does not contain field with index '" + std::to_string(fieldIndex) + "'.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseIllegalFunctionCallError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "'" + name + "' is not a recognized function name.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseIllegalTypeCastError(const std::string &file, int line, TypeNode &fromType, TypeNode &toType, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Unable to cast type '" + fromType->generateSourceCode() + "' to type '" + toType->generateSourceCode() + "'.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseAddressOfTemporaryValueError(const std::string &file, int line, ExpressionNode &expression, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Unable to take the address of temporary value '" + expression->generateSourceCode() + "'.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseAssignmentToTemporaryValueError(const std::string &file, int line, ExpressionNode &expression, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Unable to assign to temporary value '" + expression->generateSourceCode() + "'.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseIllegalOperandTypeError(const std::string &file, int line, ExpressionNode &operand, const std::string &operation, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Expression '" + operand->generateSourceCode() + "' of type '" + operand->getInferredType()->generateSourceCode() + "' is not a valid operand for " + operation + " operations.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseIllegalOperandTypeError(const std::string &file, int line, ExpressionNode &leftOperand, ExpressionNode &rightOperand, const std::string &operation, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Expressions '" + leftOperand->generateSourceCode() + "' and '" + rightOperand->generateSourceCode() + "' of types '" + leftOperand->getInferredType()->generateSourceCode() + "' and '" + rightOperand->getInferredType()->generateSourceCode() + "' are not valid operands for " + operation + " operations.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseMismatchedElementTypeError(const std::string &file, int line, ExpressionListNode &expressions, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Array elements should have the same type, but expressions '" + expressions->generateSourceCode() + "' have types ''.";
    for (size_t i = 0; i < expressions->getExpressions().size(); i++) {
        auto &expression = expressions->getExpressions()[i];
        message += expression->getInferredType() ? expression->getInferredType()->generateSourceCode() : "UNDEFINED.";
        if (i < expressions->getExpressions().size() - 1) {
            message += ", .";
        }
    }
    message += "'.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseMismatchedArgumentTypeError(const std::string &file, int line, const std::string &function, TypeListNode &parameterTypes, ExpressionListNode &arguments, TypeListNode &argumentTypes, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Function call to '" + function + "' should have arguments of types '" + parameterTypes->generateSourceCode() + "', but expressions '" + arguments->generateSourceCode() + "' have types '" + argumentTypes->generateSourceCode() + "'.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseMismatchedOperandTypeError(const std::string &file, int line, const std::string &operation, ExpressionNode &leftOperand, ExpressionNode &rightOperand, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = operation + " operation should have operands of equivalent types, but expressions '" + leftOperand->generateSourceCode() + "' and '" + rightOperand->generateSourceCode() + "' have types '" + leftOperand->getInferredType()->generateSourceCode() + "' and '" + rightOperand->getInferredType()->generateSourceCode() + "'.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseInitializationTypeMismatchError(const std::string &file, int line, TypeNode &declaredType, ExpressionNode &initialValue, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Unable to initialize variable of type '" + declaredType->generateSourceCode() + "' with initial value '" + initialValue->generateSourceCode() + "' of type '" + initialValue->getInferredType()->generateSourceCode() + "'.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseMismatchedReturnTypeError(const std::string &file, int line, TypeNode &returnType, ExpressionNode &returnedValue, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Function should return a value of type '" + returnType->generateSourceCode() + "', but returned value '" + returnedValue->generateSourceCode() + "' is of type '" + returnedValue->getInferredType()->generateSourceCode() + "'.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseUnexpectedReturnValueError(const std::string &file, int line, ExpressionNode &returnedValue, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Function should not return a value, but '" + returnedValue->generateSourceCode() + "' is returned.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseMissingReturnValueError(const std::string &file, int line, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    const auto *message = "Function should return a value, but nothing is returned.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseMissingReturnStatementError(const std::string &file, int line, const std::string &function, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Function '" + function + "' should a return a value, but does not have a return statement.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseIllegalDestructureTypeError(const std::string &file, int line, ExpressionNode &expression, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Unable to destructure non-tuple typed expression '" + expression->generateSourceCode() + "'.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseDestructureLengthMismatchError(const std::string &file, int line, size_t identifierCount, size_t fieldCount, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Tuple destructuring expected tuple with " + std::to_string(identifierCount) + " fields, but found tuple with " + std::to_string(fieldCount) + " fields.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseUndefinedTypeSizeError(const std::string &file, int line, Type &type, bool recursive, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    if (recursive) {
        auto message = "'" + type.generateSourceCode() + "' forms part of a recursive type with undefined size.";
        messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
    } else {
        auto message = "Failed to compute the size of type '" + type.generateSourceCode() + "'.";
        messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
    }
}

void Logger::raiseIllegalTypeDeclarationError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Type declaration '" + name + "' contains errors.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}

void Logger::raiseIllegalFunctionDeclarationError(const std::string &file, int line, const std::string &name, bool shouldIgnoreError) {
    if (shouldIgnoreError) {
        return;
    }
    auto message = "Function declaration '" + name + "' contains errors.";
    messages.push(generateErrorMessage(ErrorType::SemanticError, file, line, message));
}
