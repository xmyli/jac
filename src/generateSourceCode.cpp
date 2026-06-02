#include "../include/declaration.hpp"
#include "../include/expression.hpp"
#include "../include/identifier.hpp"
#include "../include/literal.hpp"
#include "../include/statement.hpp"

auto Identifier::generateSourceCode() -> std::string {
    return name;
}

auto IntegerLiteral::generateSourceCode() -> std::string {
    return std::to_string(value) + suffix;
}

auto FloatLiteral::generateSourceCode() -> std::string {
    return std::to_string(value) + suffix;
}

auto BooleanLiteral::generateSourceCode() -> std::string {
    return value ? "true" : "false";
}

auto CharacterLiteral::generateSourceCode() -> std::string {
    return "\'" + std::to_string(value) + "\'";
}

auto StringLiteral::generateSourceCode() -> std::string {
    return "\"" + value + "\"";
}

auto TypeList::generateSourceCode() -> std::string {
    std::string result;
    for (size_t i = 0; i < types.size(); i++) {
        result += types[i]->generateSourceCode();
        if (i < types.size() - 1) {
            result += ", ";
        }
    }
    return result;
}

auto VoidType::generateSourceCode() -> std::string {
    return "void";
}

auto IntegerType::generateSourceCode() -> std::string {
    if (isSigned) {
        switch (integerSize) {
        case IntegerSize::ONE_BYTE:
            return "signed8";
        case IntegerSize::TWO_BYTE:
            return "signed16";
        case IntegerSize::FOUR_BYTE:
            return "signed32";
        case IntegerSize::EIGHT_BYTE:
            return "signed64";
        }
    } else {
        switch (integerSize) {
        case IntegerSize::ONE_BYTE:
            return "unsigned8";
        case IntegerSize::TWO_BYTE:
            return "unsigned16";
        case IntegerSize::FOUR_BYTE:
            return "unsigned32";
        case IntegerSize::EIGHT_BYTE:
            return "unsigned64";
        }
    }
}

auto FloatType::generateSourceCode() -> std::string {
    switch (floatSize) {
    case FloatSize::FOUR_BYTE:
        return "float32";
    case FloatSize::EIGHT_BYTE:
        return "float64";
    }
}

auto BooleanType::generateSourceCode() -> std::string {
    return "boolean";
}

auto PointerType::generateSourceCode() -> std::string {
    std::string result = "*";
    result += pointeeType->generateSourceCode();
    return result;
}

auto ArrayType::generateSourceCode() -> std::string {
    std::string result = "[";
    result += std::to_string(arraySize);
    result += "]";
    result += elementType->generateSourceCode();
    return result;
}

auto TupleType::generateSourceCode() -> std::string {
    std::string result = "(";

    std::map<size_t, std::string> reversedFieldNames;
    if (fieldNames.has_value()) {
        for (auto &[fieldName, fieldIndex] : *fieldNames) {
            reversedFieldNames.emplace(fieldIndex, fieldName);
        }
    }

    for (size_t i = 0; i < fieldTypes.size(); i++) {
        if (fieldNames.has_value()) {
            result += ".";
            result += reversedFieldNames[i];
            result += ": ";
        }
        if (fieldTypes[i]) {
            result += fieldTypes[i]->generateSourceCode();
        }
        if (i < fieldTypes.size() - 1) {
            result += ", ";
        }
    }
    result += ")";
    return result;
}

auto FunctionType::generateSourceCode() -> std::string {
    std::string result = "(";
    result += parameterTypes->generateSourceCode();
    result += ")";
    if (returnType) {
        result += " -> ";
        result += returnType->generateSourceCode();
    }
    return result;
}

auto TypeAlias::generateSourceCode() -> std::string {
    return name;
}

auto ExpressionList::generateSourceCode() -> std::string {
    std::string result;
    for (size_t i = 0; i < expressions.size(); i++) {
        result += expressions[i]->generateSourceCode();
        if (i < expressions.size() - 1) {
            result += ", ";
        }
    }
    return result;
}

auto IdentifierExpression::generateSourceCode() -> std::string {
    return identifier->generateSourceCode();
}

auto LiteralExpression::generateSourceCode() -> std::string {
    return literal->generateSourceCode();
}

auto ArrayExpression::generateSourceCode() -> std::string {
    std::string result;
    result += "[";
    result += expressions->generateSourceCode();
    result += "]";
    return result;
}

auto TupleExpression::generateSourceCode() -> std::string {
    std::string result;
    result += "(";
    result += expressions->generateSourceCode();
    result += ")";
    return result;
}

auto ReferenceExpression::generateSourceCode() -> std::string {
    std::string result = operand->generateSourceCode();
    result += ".";
    if (std::holds_alternative<IdentifierNode>(identifierOrLiteral)) {
        result += std::get<IdentifierNode>(identifierOrLiteral)->generateSourceCode();
    }
    if (std::holds_alternative<LiteralNode>(identifierOrLiteral)) {
        result += std::get<LiteralNode>(identifierOrLiteral)->generateSourceCode();
    }
    return result;
}

auto DereferenceExpression::generateSourceCode() -> std::string {
    std::string result = operand->generateSourceCode();
    result += "->";
    if (std::holds_alternative<IdentifierNode>(identifierOrLiteral)) {
        result += std::get<IdentifierNode>(identifierOrLiteral)->generateSourceCode();
    }
    if (std::holds_alternative<LiteralNode>(identifierOrLiteral)) {
        result += std::get<LiteralNode>(identifierOrLiteral)->generateSourceCode();
    }
    return result;
}

auto SubscriptExpression::generateSourceCode() -> std::string {
    std::string result = operand->generateSourceCode();
    result += "[";
    result += index->generateSourceCode();
    result += "]";
    return result;
}

auto FunctionCallExpression::generateSourceCode() -> std::string {
    std::string result = operand->generateSourceCode();
    result += "(";
    result += arguments->generateSourceCode();
    result += ")";
    return result;
}

auto TypeCastExpression::generateSourceCode() -> std::string {
    std::string result = operand->generateSourceCode();
    result += " as ";
    result += type->generateSourceCode();
    return result;
}

auto IndirectionExpression::generateSourceCode() -> std::string {
    std::string result = "*";
    result += operand->generateSourceCode();
    return result;
}

auto AddressOfExpression::generateSourceCode() -> std::string {
    std::string result = "&";
    result += operand->generateSourceCode();
    return result;
}

auto SizeOfExpression::generateSourceCode() -> std::string {
    std::string result = "sizeof ";
    result += operand->generateSourceCode();
    return result;
}

auto UnaryPlusExpression::generateSourceCode() -> std::string {
    std::string result = "+";
    result += operand->generateSourceCode();
    return result;
}

auto UnaryMinusExpression::generateSourceCode() -> std::string {
    std::string result = "-";
    result += operand->generateSourceCode();
    return result;
}

auto BitwiseNotExpression::generateSourceCode() -> std::string {
    std::string result = "~";
    result += operand->generateSourceCode();
    return result;
}

auto LogicalNotExpression::generateSourceCode() -> std::string {
    std::string result = "!";
    result += operand->generateSourceCode();
    return result;
}

auto MultiplicationExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " * ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto DivisionExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " / ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto ModuloExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " % ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto AdditionExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " + ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto SubtractionExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " - ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto LeftShiftExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " << ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto RightShiftExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " >> ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto LessThanExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " < ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto LessThanOrEqualExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " <= ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto GreaterThanExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " > ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto GreaterThanOrEqualExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " >= ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto EqualExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " == ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto NotEqualExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " != ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto BitwiseAndExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " & ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto BitwiseXorExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " ^ ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto BitwiseOrExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " | ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto LogicalAndExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " && ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto LogicalOrExpression::generateSourceCode() -> std::string {
    std::string result = "(";
    result += leftOperand->generateSourceCode();
    result += " || ";
    result += rightOperand->generateSourceCode();
    result += ")";
    return result;
}

auto AssignmentExpression::generateSourceCode() -> std::string {
    std::string result = leftOperand->generateSourceCode();
    result += " = ";
    result += rightOperand->generateSourceCode();
    return result;
}

auto MultiplicationAssignmentExpression::generateSourceCode() -> std::string {
    std::string result = leftOperand->generateSourceCode();
    result += " *= ";
    result += rightOperand->generateSourceCode();
    return result;
}

auto DivisionAssignmentExpression::generateSourceCode() -> std::string {
    std::string result = leftOperand->generateSourceCode();
    result += " /= ";
    result += rightOperand->generateSourceCode();
    return result;
}

auto ModuloAssignmentExpression::generateSourceCode() -> std::string {
    std::string result = leftOperand->generateSourceCode();
    result += " %= ";
    result += rightOperand->generateSourceCode();
    return result;
}

auto AdditionAssignmentExpression::generateSourceCode() -> std::string {
    std::string result = leftOperand->generateSourceCode();
    result += " += ";
    result += rightOperand->generateSourceCode();
    return result;
}

auto SubtractionAssignmentExpression::generateSourceCode() -> std::string {
    std::string result = leftOperand->generateSourceCode();
    result += " -= ";
    result += rightOperand->generateSourceCode();
    return result;
}

auto LeftShiftAssignmentExpression::generateSourceCode() -> std::string {
    std::string result = leftOperand->generateSourceCode();
    result += " <<= ";
    result += rightOperand->generateSourceCode();
    return result;
}

auto RightShiftAssignmentExpression::generateSourceCode() -> std::string {
    std::string result = leftOperand->generateSourceCode();
    result += " >>= ";
    result += rightOperand->generateSourceCode();
    return result;
}

auto BitwiseAndAssignmentExpression::generateSourceCode() -> std::string {
    std::string result = leftOperand->generateSourceCode();
    result += " &= ";
    result += rightOperand->generateSourceCode();
    return result;
}

auto BitwiseXorAssignmentExpression::generateSourceCode() -> std::string {
    std::string result = leftOperand->generateSourceCode();
    result += " ^= ";
    result += rightOperand->generateSourceCode();
    return result;
}

auto BitwiseOrAssignmentExpression::generateSourceCode() -> std::string {
    std::string result = leftOperand->generateSourceCode();
    result += " |= ";
    result += rightOperand->generateSourceCode();
    return result;
}

auto StatementList::generateSourceCode(int indentation) -> std::string {
    std::string result;
    for (size_t i = 0; i < statements.size(); i++) {
        result += statements[i]->generateSourceCode(indentation);
        if (i < statements.size() - 1) {
            result += "\n";
        }
    }
    return result;
}

auto BlockStatement::generateSourceCode(int indentation) -> std::string {
    std::string result;
    for (int i = 0; i < indentation; i++) {
        result += "    ";
    }
    result += "{\n";
    result += statements->generateSourceCode(indentation + 1);
    result += "\n";
    for (int i = 0; i < indentation; i++) {
        result += "    ";
    }
    result += "}";
    return result;
}

auto IfStatement::generateSourceCode(int indentation) -> std::string {
    std::string result;
    for (int i = 0; i < indentation; i++) {
        result += "    ";
    }
    result += "if (";
    result += conditionExpression->generateSourceCode();
    result += ") ";
    result += thenStatement->generateSourceCode(indentation).substr(4 * indentation);
    if (elseStatement.has_value()) {
        result += " else ";
        result += (*elseStatement)->generateSourceCode(indentation).substr(4 * indentation);
    }
    return result;
}

auto WhileStatement::generateSourceCode(int indentation) -> std::string {
    std::string result;
    for (int i = 0; i < indentation; i++) {
        result += "    ";
    }
    result += "while (";
    result += conditionExpression->generateSourceCode();
    result += ")";
    result += bodyStatement->generateSourceCode(indentation).substr(4 * indentation);
    return result;
}

auto ForStatement::generateSourceCode(int indentation) -> std::string {
    std::string result;
    for (int i = 0; i < indentation; i++) {
        result += "    ";
    }
    result += "for (";
    if (initializationExpression.has_value()) {
        result += (*initializationExpression)->generateSourceCode();
    }
    result += ";";
    if (conditionExpression.has_value()) {
        result += " " + (*conditionExpression)->generateSourceCode();
    }
    result += ";";
    if (updateExpression.has_value()) {
        result += " " + (*updateExpression)->generateSourceCode();
    }
    result += ")";
    result += bodyStatement->generateSourceCode(indentation).substr(4 * indentation);
    return result;
}

auto ReturnStatement::generateSourceCode(int indentation) -> std::string {
    std::string result;
    for (int i = 0; i < indentation; i++) {
        result += "    ";
    }
    result += "return";
    if (resultExpression.has_value()) {
        result += " " + (*resultExpression)->generateSourceCode();
    }
    result += ";";
    return result;
}

auto LetStatement::generateSourceCode(int indentation) -> std::string {
    std::string result;
    for (int i = 0; i < indentation; i++) {
        result += "    ";
    }
    result += "let ";
    if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
        result += "(";
        for (size_t i = 0; i < std::get<std::vector<IdentifierNode>>(identifiers).size(); i++) {
            result += std::get<std::vector<IdentifierNode>>(identifiers)[i]->generateSourceCode();
            if (i < std::get<std::vector<IdentifierNode>>(identifiers).size() - 1) {
                result += ", ";
            }
        }
        result += ")";
    }
    if (std::holds_alternative<IdentifierNode>(identifiers)) {
        result += std::get<IdentifierNode>(identifiers)->generateSourceCode();
    }
    if (type) {
        result += ": " + type->generateSourceCode();
    }
    if (expression) {
        result += " = " + expression->generateSourceCode();
    }
    result += ";";
    return result;
}

auto ExpressionStatement::generateSourceCode(int indentation) -> std::string {
    std::string result;
    for (int i = 0; i < indentation; i++) {
        result += "    ";
    }
    result += expression->generateSourceCode() + ";";
    return result;
}

auto TypeDeclaration::generateSourceCode() -> std::string {
    std::string result = "type ";
    result += identifier->generateSourceCode();
    result += " = ";
    result += (*type).generateSourceCode();
    result += ";";
    return result;
}

auto Parameter::generateSourceCode() -> std::string {
    std::string result = identifier->generateSourceCode();
    result += ": ";
    result += type->generateSourceCode();
    return result;
}

auto ParameterList::generateSourceCode() -> std::string {
    std::string result;
    for (size_t i = 0; i < parameters.size(); i++) {
        result += parameters[i]->generateSourceCode();
        if (i < parameters.size() - 1) {
            result += ", ";
        }
    }
    return result;
}

auto FunctionDeclaration::generateSourceCode() -> std::string {
    std::string result = "function ";
    result += identifier->generateSourceCode();
    result += "(";
    result += parameters->generateSourceCode();
    result += ")";
    result += " -> ";
    result += type->generateSourceCode();
    result += " {\n";
    result += (*statements).generateSourceCode(1);
    result += "\n}";
    return result;
}
