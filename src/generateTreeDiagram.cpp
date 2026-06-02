#include "../include/declaration.hpp"
#include "../include/expression.hpp"
#include "../include/identifier.hpp"
#include "../include/literal.hpp"
#include "../include/statement.hpp"

auto getPrefix(std::string &indentation, bool isLast) -> std::string {
    std::string result = indentation;
    if (isLast) {
        result += "└─";
        indentation += "  ";
    } else {
        result += "├─";
        indentation += "│ ";
    }
    return result;
}

auto Identifier::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "Identifier::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "Identifier (\"" + name + "\")\n";
    return result;
}

auto IntegerLiteral::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "IntegerLiteral::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "IntegerLiteral (" + std::to_string(value) + suffix + ")\n";
    return result;
}

auto FloatLiteral::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "FloatLiteral::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "FloatLiteral (" + std::to_string(value) + suffix + ")\n";
    return result;
}

auto BooleanLiteral::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "BooleanLiteral::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "BooleanLiteral (";
    if (value) {
        result += "true";
    } else {
        result += "false";
    }
    result += ")\n";
    return result;
}

auto CharacterLiteral::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "CharacterLiteral::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "CharacterLiteral (" + std::to_string(value) + ")\n";
    return result;
}

auto StringLiteral::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "StringLiteral::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "StringLiteral (" + value + ")\n";
    return result;
}

auto TypeList::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "TypeList::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "TypeList\n";
    for (size_t i = 0; i < types.size(); i++) {
        result += types[i]->generateTreeDiagram(indentation, i == types.size() - 1);
    }
    return result;
}

auto VoidType::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "VoidType::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "VoidType\n";
    return result;
}

auto IntegerType::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "IntegerType::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "IntegerType (";
    if (isSigned) {
        switch (integerSize) {
        case IntegerSize::ONE_BYTE:
            result += "signed8";
            break;
        case IntegerSize::TWO_BYTE:
            result += "signed16";
            break;
        case IntegerSize::FOUR_BYTE:
            result += "signed32";
            break;
        case IntegerSize::EIGHT_BYTE:
            result += "signed64";
            break;
        }
    } else {
        switch (integerSize) {
        case IntegerSize::ONE_BYTE:
            result += "unsigned8";
            break;
        case IntegerSize::TWO_BYTE:
            result += "unsigned16";
            break;
        case IntegerSize::FOUR_BYTE:
            result += "unsigned32";
            break;
        case IntegerSize::EIGHT_BYTE:
            result += "unsigned64";
            break;
        }
    }
    result += ")\n";
    return result;
}

auto FloatType::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "FloatType::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "FloatType (";
    switch (floatSize) {
    case FloatSize::FOUR_BYTE:
        result += "float32";
        break;
    case FloatSize::EIGHT_BYTE:
        result += "float64";
        break;
    }
    result += ")\n";
    return result;
}

auto BooleanType::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "BooleanType::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "BooleanType\n";
    return result;
}

auto PointerType::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "PointerType::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "PointerType\n";
    result += pointeeType->generateTreeDiagram(indentation, true);
    return result;
}

auto ArrayType::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "ArrayType::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "ArrayType [" + std::to_string(arraySize) + "]\n";
    result += elementType->generateTreeDiagram(indentation, true);
    return result;
}

auto TupleType::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "TupleType::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "TupleType\n";

    std::map<size_t, std::string> reversedFieldNames;
    if (fieldNames.has_value()) {
        for (auto &[fieldName, fieldIndex] : *fieldNames) {
            reversedFieldNames.emplace(fieldIndex, fieldName);
        }
    }

    for (size_t i = 0; i < fieldTypes.size(); i++) {
        if (fieldTypes[i]) {
            result += fieldTypes[i]->generateTreeDiagram(indentation, i == fieldTypes.size() - 1);
        }
    }
    return result;
}

auto FunctionType::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "FunctionType::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "FunctionType\n";
    result += parameterTypes->generateTreeDiagram(indentation, returnType == nullptr);
    if (returnType) {
        result += returnType->generateTreeDiagram(indentation, true);
    }
    return result;
}

auto TypeAlias::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "TypeAlias::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "TypeAlias (\"" + name + "\")\n";
    return result;
}

auto ExpressionList::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "ExpressionList::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "ExpressionList: ";
    for (size_t i = 0; i < inferredTypes.size(); i++) {
        auto &inferredType = inferredTypes[i];
        if (inferredType) {
            result += inferredType->generateSourceCode();
        } else {
            result += "UNDEFINED";
        }
        if (i < inferredTypes.size() - 1) {
            result += ", ";
        }
    }
    result += "\n";
    for (size_t i = 0; i < expressions.size(); i++) {
        result += expressions[i]->generateTreeDiagram(indentation, i == expressions.size() - 1);
    }
    return result;
}

auto IdentifierExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "IdentifierExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "IdentifierExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += identifier->generateTreeDiagram(indentation, true);
    return result;
}

auto LiteralExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "LiteralExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "LiteralExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += literal->generateTreeDiagram(indentation, true);
    return result;
}

auto ArrayExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    std::string result = getPrefix(indentation, isLast);
    result += "ArrayExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += expressions->generateTreeDiagram(indentation, true);
    return result;
}

auto TupleExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    std::string result = getPrefix(indentation, isLast);
    result += "TupleExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += expressions->generateTreeDiagram(indentation, true);
    return result;
}

auto ReferenceExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "ReferenceExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "ReferenceExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += operand->generateTreeDiagram(indentation, false);
    if (std::holds_alternative<IdentifierNode>(identifierOrLiteral)) {
        result += std::get<IdentifierNode>(identifierOrLiteral)->generateTreeDiagram(indentation, true);
    }
    if (std::holds_alternative<LiteralNode>(identifierOrLiteral)) {
        result += std::get<LiteralNode>(identifierOrLiteral)->generateTreeDiagram(indentation, true);
    }
    return result;
}

auto DereferenceExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "DereferenceExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "DereferenceExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += operand->generateTreeDiagram(indentation, false);
    if (std::holds_alternative<IdentifierNode>(identifierOrLiteral)) {
        result += std::get<IdentifierNode>(identifierOrLiteral)->generateTreeDiagram(indentation, true);
    }
    if (std::holds_alternative<LiteralNode>(identifierOrLiteral)) {
        result += std::get<LiteralNode>(identifierOrLiteral)->generateTreeDiagram(indentation, true);
    }
    return result;
}

auto SubscriptExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "SubscriptExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "SubscriptExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += operand->generateTreeDiagram(indentation, false);
    result += index->generateTreeDiagram(indentation, true);
    return result;
}

auto FunctionCallExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "FunctionCallExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "FunctionCallExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += operand->generateTreeDiagram(indentation, false);
    result += arguments->generateTreeDiagram(indentation, true);
    return result;
}

auto TypeCastExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "TypeCastExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "TypeCastExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += operand->generateTreeDiagram(indentation, false);
    result += type->generateTreeDiagram(indentation, true);
    return result;
}

auto IndirectionExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "IndirectionExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "IndirectionExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += operand->generateTreeDiagram(indentation, true);
    return result;
}

auto AddressOfExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "AddressOfExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "AddressOfExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += operand->generateTreeDiagram(indentation, true);
    return result;
}

auto SizeOfExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "SizeOfExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "SizeOfExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += operand->generateTreeDiagram(indentation, true);
    return result;
}

auto UnaryPlusExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "UnaryPlusExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "UnaryPlusExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += operand->generateTreeDiagram(indentation, true);
    return result;
}

auto UnaryMinusExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "UnaryMinusExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "UnaryMinusExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += operand->generateTreeDiagram(indentation, true);
    return result;
}

auto BitwiseNotExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "BitwiseNotExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "BitwiseNotExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += operand->generateTreeDiagram(indentation, true);
    return result;
}

auto LogicalNotExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "LogicalNotExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "LogicalNotExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += operand->generateTreeDiagram(indentation, true);
    return result;
}

auto MultiplicationExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "MultiplicationExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "MultiplicationExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto DivisionExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "DivisionExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "DivisionExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto ModuloExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "ModuloExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "ModuloExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto AdditionExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "AdditionExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "AdditionExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto SubtractionExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "SubtractionExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "SubtractionExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto LeftShiftExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "LeftShiftExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "LeftShiftExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto RightShiftExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "RightShiftExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "RightShiftExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto LessThanExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "LessThanExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "LessThanExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto LessThanOrEqualExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "LessThanOrEqualExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "LessThanOrEqualExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto GreaterThanExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "GreaterThanExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "GreaterThanExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto GreaterThanOrEqualExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "GreaterThanOrEqualExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "GreaterThanOrEqualExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto EqualExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "EqualExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "EqualExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto NotEqualExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "NotEqualExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "NotEqualExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto BitwiseAndExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "BitwiseAndExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "BitwiseAndExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto BitwiseXorExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "BitwiseXorExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "BitwiseXorExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto BitwiseOrExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "BitwiseOrExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "BitwiseOrExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto LogicalAndExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "LogicalAndExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "LogicalAndExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto LogicalOrExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "LogicalOrExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "LogicalOrExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto AssignmentExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "AssignmentExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "AssignmentExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto MultiplicationAssignmentExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "MultiplicationAssignmentExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "MultiplicationAssignmentExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto DivisionAssignmentExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "DivisionAssignmentExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "DivisionAssignmentExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto ModuloAssignmentExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "ModuloAssignmentExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "ModuloAssignmentExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto AdditionAssignmentExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "AdditionAssignmentExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "AdditionAssignmentExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto SubtractionAssignmentExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "SubtractionAssignmentExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "SubtractionAssignmentExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto LeftShiftAssignmentExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "LeftShiftAssignmentExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "LeftShiftAssignmentExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto RightShiftAssignmentExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "RightShiftAssignmentExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "RightShiftAssignmentExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto BitwiseAndAssignmentExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "BitwiseAndAssignmentExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "BitwiseAndAssignmentExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto BitwiseXorAssignmentExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "BitwiseXorAssignmentExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "BitwiseXorAssignmentExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto BitwiseOrAssignmentExpression::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "BitwiseOrAssignmentExpression::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "BitwiseOrAssignmentExpression: ";
    if (inferredType) {
        result += inferredType->generateSourceCode() + "\n";
    } else {
        result += "UNDEFINED\n";
    }
    result += leftOperand->generateTreeDiagram(indentation, false);
    result += rightOperand->generateTreeDiagram(indentation, true);
    return result;
}

auto StatementList::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "StatementList::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "StatementList\n";
    for (size_t i = 0; i < statements.size(); i++) {
        result += statements[i]->generateTreeDiagram(indentation, i == statements.size() - 1);
    }
    return result;
}

auto BlockStatement::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "BlockStatement::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "BlockStatement\n";
    result += statements->generateTreeDiagram(indentation, true);
    return result;
}

auto IfStatement::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "IfStatement::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "IfStatement\n";
    result += conditionExpression->generateTreeDiagram(indentation, false);
    result += thenStatement->generateTreeDiagram(indentation, !elseStatement.has_value());
    if (elseStatement.has_value()) {
        result += (*elseStatement)->generateTreeDiagram(indentation, true);
    }
    return result;
}

auto WhileStatement::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "WhileStatement::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "WhileStatement\n";
    result += conditionExpression->generateTreeDiagram(indentation, false);
    result += bodyStatement->generateTreeDiagram(indentation, true);
    return result;
}

auto ForStatement::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "ForStatement::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "ForStatement\n";
    if (initializationExpression.has_value()) {
        result += (*initializationExpression)->generateTreeDiagram(indentation, false);
    }
    if (conditionExpression.has_value()) {
        result += (*conditionExpression)->generateTreeDiagram(indentation, false);
    }
    if (updateExpression.has_value()) {
        result += (*updateExpression)->generateTreeDiagram(indentation, false);
    }
    result += bodyStatement->generateTreeDiagram(indentation, true);
    return result;
}

auto ReturnStatement::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "ReturnStatement::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "ReturnStatement\n";
    if (resultExpression.has_value()) {
        result += (*resultExpression)->generateTreeDiagram(indentation, true);
    }
    return result;
}

auto LetStatement::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "LetStatement::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "LetStatement\n";
    if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
        auto size = std::get<std::vector<IdentifierNode>>(identifiers).size();
        for (size_t i = 0; i < size; i++) {
            result += std::get<std::vector<IdentifierNode>>(identifiers)[i]->generateTreeDiagram(indentation, false);
        }
    }
    if (std::holds_alternative<IdentifierNode>(identifiers)) {
        result += std::get<IdentifierNode>(identifiers)->generateTreeDiagram(indentation, false);
    }
    if (type) {
        result += type->generateTreeDiagram(indentation, !expression);
    }
    if (expression) {
        result += expression->generateTreeDiagram(indentation, true);
    }
    return result;
}

auto ExpressionStatement::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "ExpressionStatement::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "ExpressionStatement\n";
    result += expression->generateTreeDiagram(indentation, true);
    return result;
}

auto TypeDeclaration::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "TypeDeclaration::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "TypeDeclaration\n";
    result += identifier->generateTreeDiagram(indentation, false);
    result += type->generateTreeDiagram(indentation, true);
    return result;
}

auto Parameter::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "Parameter::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "Parameter\n";
    result += identifier->generateTreeDiagram(indentation, false);
    result += type->generateTreeDiagram(indentation, true);
    return result;
}

auto ParameterList::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "ParameterList::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "ParameterList\n";
    for (size_t i = 0; i < parameters.size(); i++) {
        result += parameters[i]->generateTreeDiagram(indentation, i == parameters.size() - 1);
    }
    return result;
}

auto FunctionDeclaration::generateTreeDiagram(std::string indentation, bool isLast) -> std::string {
    // std::cout << "FunctionDeclaration::generateTreeDiagram" << std::endl;
    std::string result = getPrefix(indentation, isLast);
    result += "FunctionDeclaration\n";
    result += identifier->generateTreeDiagram(indentation, false);
    result += parameters->generateTreeDiagram(indentation, false);
    result += type->generateTreeDiagram(indentation, false);
    result += (*statements).generateTreeDiagram(indentation, true);
    return result;
}
