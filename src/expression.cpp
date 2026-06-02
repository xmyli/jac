#include "../include/logger.hpp"

auto ExpressionList::getExpressions() -> std::vector<ExpressionNode> & {
    return expressions;
}

auto Expression::getInferredType() -> TypeNode & {
    return inferredType;
}

auto IdentifierExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "IdentifierExpression::isTemporary" << std::endl;
    return false;
}

auto LiteralExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "LiteralExpression::isTemporary" << std::endl;
    return true;
}

auto ArrayExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "TupleExpression::isTemporary" << std::endl;
    return true;
}

auto TupleExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "TupleExpression::isTemporary" << std::endl;
    return true;
}

auto ReferenceExpression::isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool {
    // std::cout << "ReferenceExpression::isTemporary" << std::endl;
    return operand->isTemporary(globalSymbolTable, localSymbolTable);
}

auto DereferenceExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "DereferenceExpression::isTemporary" << std::endl;
    return true;
}

auto SubscriptExpression::isTemporary(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool {
    // std::cout << "SubscriptExpression::isTemporary" << std::endl;
    return operand->isTemporary(globalSymbolTable, localSymbolTable);
}

auto FunctionCallExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "FunctionCallExpression::isTemporary" << std::endl;
    return true;
}

auto TypeCastExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "TypeCastExpression::isTemporary" << std::endl;
    return true;
}

auto IndirectionExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "IndirectionExpression::isTemporary" << std::endl;
    return false;
}

auto AddressOfExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "AddressOfExpression::isTemporary" << std::endl;
    return true;
}

auto SizeOfExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "SizeOfExpression::isTemporary" << std::endl;
    return true;
}

auto UnaryPlusExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "UnaryPlusExpression::isTemporary" << std::endl;
    return true;
}

auto UnaryMinusExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "UnaryMinusExpression::isTemporary" << std::endl;
    return true;
}

auto BitwiseNotExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "BitwiseNotExpression::isTemporary" << std::endl;
    return true;
}

auto LogicalNotExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "LogicalNotExpression::isTemporary" << std::endl;
    return true;
}

auto MultiplicationExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "MultiplicationExpression::isTemporary" << std::endl;
    return true;
}

auto DivisionExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "DivisionExpression::isTemporary" << std::endl;
    return true;
}

auto ModuloExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "ModuloExpression::isTemporary" << std::endl;
    return true;
}

auto AdditionExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "AdditionExpression::isTemporary" << std::endl;
    return true;
}

auto SubtractionExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "SubtractionExpression::isTemporary" << std::endl;
    return true;
}

auto LeftShiftExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "LeftShiftExpression::isTemporary" << std::endl;
    return true;
}

auto RightShiftExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "RightShiftExpression::isTemporary" << std::endl;
    return true;
}

auto LessThanExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "LessThanExpression::isTemporary" << std::endl;
    return true;
}

auto LessThanOrEqualExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "LessThanOrEqualExpression::isTemporary" << std::endl;
    return true;
}

auto GreaterThanExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "GreaterThanExpression::isTemporary" << std::endl;
    return true;
}

auto GreaterThanOrEqualExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "GreaterThanOrEqualExpression::isTemporary" << std::endl;
    return true;
}

auto EqualExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "EqualExpression::isTemporary" << std::endl;
    return true;
}

auto NotEqualExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "NotEqualExpression::isTemporary" << std::endl;
    return true;
}

auto BitwiseAndExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "BitwiseAndExpression::isTemporary" << std::endl;
    return true;
}

auto BitwiseXorExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "BitwiseXorExpression::isTemporary" << std::endl;
    return true;
}

auto BitwiseOrExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "BitwiseOrExpression::isTemporary" << std::endl;
    return true;
}

auto LogicalAndExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "LogicalAndExpression::isTemporary" << std::endl;
    return true;
}

auto LogicalOrExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "LogicalOrExpression::isTemporary" << std::endl;
    return true;
}

auto AssignmentExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "AssignmentExpression::isTemporary" << std::endl;
    return true;
}

auto MultiplicationAssignmentExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "MultiplicationAssignmentExpression::isTemporary" << std::endl;
    return true;
}

auto DivisionAssignmentExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "DivisionAssignmentExpression::isTemporary" << std::endl;
    return true;
}

auto ModuloAssignmentExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "ModuloAssignmentExpression::isTemporary" << std::endl;
    return true;
}

auto AdditionAssignmentExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "AdditionAssignmentExpression::isTemporary" << std::endl;
    return true;
}

auto SubtractionAssignmentExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "SubtractionAssignmentExpression::isTemporary" << std::endl;
    return true;
}

auto LeftShiftAssignmentExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "LeftShiftAssignmentExpression::isTemporary" << std::endl;
    return true;
}

auto RightShiftAssignmentExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "RightShiftAssignmentExpression::isTemporary" << std::endl;
    return true;
}

auto BitwiseAndAssignmentExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "BitwiseAndAssignmentExpression::isTemporary" << std::endl;
    return true;
}

auto BitwiseXorAssignmentExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "BitwiseXorAssignmentExpression::isTemporary" << std::endl;
    return true;
}

auto BitwiseOrAssignmentExpression::isTemporary(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    // std::cout << "BitwiseOrAssignmentExpression::isTemporary" << std::endl;
    return true;
}

auto ExpressionList::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::vector<std::optional<TypeNode>> {
    // std::cout << "ExpressionList::getType" << std::endl;
    std::vector<std::optional<TypeNode>> typeNodes;
    if (isTyped) {
        for (auto &inferredType : inferredTypes) {
            typeNodes.emplace_back(inferredType->getCopy());
        }
        return typeNodes;
    }
    std::vector<TypeNode> inferredTypeNodes;
    bool hasFailed = false;
    for (auto &expression : expressions) {
        auto type = expression->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
        if (type.has_value()) {
            typeNodes.emplace_back(type.value()->getCopy());
            inferredTypeNodes.emplace_back(type.value()->getCopy());
        } else {
            hasFailed = true;
            typeNodes.emplace_back(std::nullopt);
            inferredTypeNodes.emplace_back(nullptr);
        }
    }
    if (!hasFailed) {
        isTyped = true;
        inferredTypes = std::move(inferredTypeNodes);
    }
    return typeNodes;
}

auto IdentifierExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "IdentifierExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto type = identifier->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!type) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto LiteralExpression::getType(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "LiteralExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto type = literal->getType(!shouldIgnoreErrors);
    if (!type) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto ArrayExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "ExpressionListExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    TypeNode elementType = nullptr;
    auto expressionTypes = expressions->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    for (auto &expressionType : expressionTypes) {
        if (!expressionType.has_value()) {
            Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
            return std::nullopt;
        }
        if (!elementType) {
            elementType = expressionType.value()->getCopy();
        } else {
            if (!expressionType.value()->isEquivalent(elementType, globalSymbolTable)) {
                Logger::get().raiseMismatchedElementTypeError(file, line, expressions, shouldIgnoreErrors);
                return std::nullopt;
            }
        }
    }
    auto type = std::make_unique<ArrayType>(expressionTypes.size(), std::move(elementType), file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto TupleExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "ExpressionListExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    std::vector<TypeNode> types;
    auto expressionTypes = expressions->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    for (auto &expressionType : expressionTypes) {
        if (!expressionType.has_value()) {
            Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
            return std::nullopt;
        }
        types.emplace_back(expressionType.value()->getCopy());
    }
    auto type = std::make_unique<TupleType>(std::nullopt, std::move(types), file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto ReferenceExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "ReferenceExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto operandType = operand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!operandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto tupleType = operandType.value()->toTupleType(globalSymbolTable);
    if (!tupleType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, operand, "Reference", shouldIgnoreErrors);
        return std::nullopt;
    }
    TypeNode fieldType;
    if (std::holds_alternative<IdentifierNode>(identifierOrLiteral)) {
        auto fieldName = std::get<IdentifierNode>(identifierOrLiteral)->getName();
        fieldType = tupleType->getFieldType(fieldName);
        if (!fieldType) {
            Logger::get().raiseInvalidFieldNameError(file, line, tupleType, fieldName, shouldIgnoreErrors);
            return std::nullopt;
        }
    }
    if (std::holds_alternative<LiteralNode>(identifierOrLiteral)) {
        auto integerLiteral = std::get<LiteralNode>(identifierOrLiteral)->toIntegerLiteral();
        if (!integerLiteral) {
            Logger::get().raiseInternalError(file, line, "ReferenceExpression::getType");
            return std::nullopt;
        }
        auto fieldIndex = static_cast<int>(integerLiteral->getValue());
        fieldType = tupleType->getFieldType(fieldIndex);
        if (!fieldType) {
            Logger::get().raiseInvalidFieldIndexError(file, line, tupleType, fieldIndex, shouldIgnoreErrors);
            return std::nullopt;
        }
    }
    inferredType = fieldType->getCopy();
    isTyped = true;
    return fieldType;
}

auto DereferenceExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "DereferenceExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto operandType = operand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!operandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto pointerType = operandType.value()->toPointerType(globalSymbolTable);
    if (!pointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, operand, "Dereference", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto pointeeType = pointerType->getPointeeType();
    if (!pointeeType) {
        Logger::get().raiseInternalError(file, line, "DereferenceExpression::getType");
        return std::nullopt;
    }
    auto tupleType = pointeeType->toTupleType(globalSymbolTable);
    if (!tupleType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, operand, "Dereference", shouldIgnoreErrors);
        return std::nullopt;
    }
    TypeNode fieldType;
    if (std::holds_alternative<IdentifierNode>(identifierOrLiteral)) {
        auto fieldName = std::get<IdentifierNode>(identifierOrLiteral)->getName();
        fieldType = tupleType->getFieldType(fieldName);
        if (!fieldType) {
            Logger::get().raiseInvalidFieldNameError(file, line, tupleType, fieldName, shouldIgnoreErrors);
            return std::nullopt;
        }
    }
    if (std::holds_alternative<LiteralNode>(identifierOrLiteral)) {
        auto integerLiteral = std::get<LiteralNode>(identifierOrLiteral)->toIntegerLiteral();
        if (!integerLiteral) {
            Logger::get().raiseInternalError(file, line, "DereferenceExpression::getType");
            return std::nullopt;
        }
        auto fieldIndex = static_cast<int>(integerLiteral->getValue());
        fieldType = tupleType->getFieldType(fieldIndex);
        if (!fieldType) {
            Logger::get().raiseInvalidFieldIndexError(file, line, tupleType, fieldIndex, shouldIgnoreErrors);
            return std::nullopt;
        }
    }
    inferredType = fieldType->getCopy();
    isTyped = true;
    return fieldType;
}

auto SubscriptExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "SubscriptExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto operandType = operand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto indexType = index->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!operandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!indexType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto pointerType = operandType.value()->toPointerType(globalSymbolTable);
    auto arrayType = operandType.value()->toArrayType(globalSymbolTable);
    if (!pointerType && !arrayType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, operand, "Subscript", shouldIgnoreErrors);
        return std::nullopt;
    }
    TypeNode pointeeOrElementType;
    if (pointerType) {
        auto pointeeType = pointerType->getPointeeType();
        if (!pointeeType) {
            Logger::get().raiseInternalError(file, line, "SubscriptExpression::getType");
            return std::nullopt;
        }
        pointeeOrElementType = std::move(pointeeType);
    } else {
        auto elementType = arrayType->getElementType();
        if (!elementType) {
            Logger::get().raiseInternalError(file, line, "SubscriptExpression::getType");
            return std::nullopt;
        }
        pointeeOrElementType = std::move(elementType);
    }
    auto integerType = indexType.value()->toIntegerType(globalSymbolTable);
    if (!integerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, index, "Subscript", shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = pointeeOrElementType->getCopy();
    isTyped = true;
    return pointeeOrElementType;
}

auto FunctionCallExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "FunctionCallExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto functionName = operand->getName();
    auto operandType = globalSymbolTable.lock()->searchFunction(functionName);
    if (!operandType) {
        Logger::get().raiseIllegalFunctionCallError(file, line, functionName, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto functionType = operandType->toFunctionType(globalSymbolTable);
    if (!functionType) {
        Logger::get().raiseInternalError(file, line, "FunctionCallExpression::getType");
        return std::nullopt;
    }
    auto parameterTypes = functionType->getParameterTypes();
    auto returnType = functionType->getReturnType();
    inferredType = returnType->getCopy();

    arguments->setType(globalSymbolTable, localSymbolTable, parameterTypes->getTypes());

    std::vector<TypeNode> argumentTypesList;
    auto argumentTypesMaybe = arguments->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    for (auto &argumentTypeMaybe : argumentTypesMaybe) {
        if (!argumentTypeMaybe.has_value()) {
            Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
            return std::nullopt;
        }
        argumentTypesList.emplace_back(argumentTypeMaybe.value()->getCopy());
    }

    auto argumentTypes = std::make_unique<TypeList>(std::move(argumentTypesList), file, 0);
    if (!argumentTypes->isEquivalent(parameterTypes, globalSymbolTable)) {
        Logger::get().raiseMismatchedArgumentTypeError(file, line, functionName, parameterTypes, arguments, argumentTypes, shouldIgnoreErrors);
        return std::nullopt;
    }

    isTyped = true;
    return returnType;
}

auto TypeCastExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "TypeCastExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    if (!type) {
        Logger::get().raiseInternalError(file, line, "TypeCastExpression::getType");
        return std::nullopt;
    }

    auto targetType = type->getCopy();
    inferredType = targetType->getCopy();

    auto sourceType = operand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!sourceType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto sourceIntegerType = sourceType.value()->toIntegerType(globalSymbolTable);
    auto sourceFloatType = sourceType.value()->toFloatType(globalSymbolTable);
    auto sourceBooleanType = sourceType.value()->toBooleanType(globalSymbolTable);
    auto sourcePointerType = sourceType.value()->toPointerType(globalSymbolTable);
    if (!sourceIntegerType && !sourceFloatType && !sourceBooleanType && !sourcePointerType) {
        Logger::get().raiseIllegalTypeCastError(file, line, sourceType.value(), targetType, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto targetIntegerType = targetType->toIntegerType(globalSymbolTable);
    auto targetFloatType = targetType->toFloatType(globalSymbolTable);
    auto targetBooleanType = targetType->toBooleanType(globalSymbolTable);
    auto targetPointerType = targetType->toPointerType(globalSymbolTable);
    if (!targetIntegerType && !targetFloatType && !targetBooleanType && !targetPointerType) {
        Logger::get().raiseIllegalTypeCastError(file, line, sourceType.value(), targetType, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (sourceFloatType && targetPointerType) {
        Logger::get().raiseIllegalTypeCastError(file, line, sourceType.value(), targetType, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (sourceBooleanType && targetPointerType) {
        Logger::get().raiseIllegalTypeCastError(file, line, sourceType.value(), targetType, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (sourcePointerType && targetFloatType) {
        Logger::get().raiseIllegalTypeCastError(file, line, sourceType.value(), targetType, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (sourcePointerType && targetBooleanType) {
        Logger::get().raiseIllegalTypeCastError(file, line, sourceType.value(), targetType, shouldIgnoreErrors);
        return std::nullopt;
    }
    isTyped = true;
    return targetType;
}

auto IndirectionExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "IndirectionExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto operandType = operand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!operandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto pointerType = operandType.value()->toPointerType(globalSymbolTable);
    if (!pointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, operand, "Indirection", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto pointeeType = pointerType->getPointeeType();
    inferredType = pointeeType->getCopy();
    isTyped = true;
    return pointeeType;
}

auto AddressOfExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "AddressOfExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    if (operand->isTemporary(globalSymbolTable, localSymbolTable)) {
        Logger::get().raiseAddressOfTemporaryValueError(file, line, operand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto operandType = operand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!operandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<PointerType>(std::move(operandType.value()), file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto SizeOfExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "SizeOfExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto operandType = operand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!operandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, false, file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto UnaryPlusExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "UnaryPlusExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto operandType = operand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!operandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto integerType = operandType.value()->toIntegerType(globalSymbolTable);
    auto floatType = operandType.value()->toFloatType(globalSymbolTable);
    if (!integerType && !floatType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, operand, "UnaryPlus", shouldIgnoreErrors);
        return std::nullopt;
    }
    if (integerType) {
        auto integerSize = integerType->getIntegerSize();
        auto isSigned = integerType->getSignedness();
        switch (integerSize) {
        case IntegerSize::ONE_BYTE:
            integerSize = IntegerSize::TWO_BYTE;
            break;
        case IntegerSize::TWO_BYTE:
            integerSize = IntegerSize::FOUR_BYTE;
            break;
        case IntegerSize::FOUR_BYTE:
            integerSize = IntegerSize::EIGHT_BYTE;
            break;
        case IntegerSize::EIGHT_BYTE:
            break;
        }
        auto type = std::make_unique<IntegerType>(integerSize, isSigned, file, 0);
        inferredType = type->getCopy();
        isTyped = true;
        return type;
    }
    auto type = std::make_unique<FloatType>(FloatSize::EIGHT_BYTE, file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto UnaryMinusExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "UnaryMinusExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto operandType = operand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!operandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto integerType = operandType.value()->toIntegerType(globalSymbolTable);
    auto floatType = operandType.value()->toFloatType(globalSymbolTable);
    if (!integerType && !floatType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, operand, "UnaryMinus", shouldIgnoreErrors);
        return std::nullopt;
    }
    if (integerType && !integerType->getSignedness()) {
        Logger::get().raiseIllegalOperandTypeError(file, line, operand, "UnaryMinus", shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = operandType.value()->getCopy();
    isTyped = true;
    return operandType;
}

auto BitwiseNotExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "BitwiseNotExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto operandType = operand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!operandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!operandType.value()->toIntegerType(globalSymbolTable)) {
        Logger::get().raiseIllegalOperandTypeError(file, line, operand, "BitwiseNot", shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = operandType.value()->getCopy();
    isTyped = true;
    return operandType;
}

auto LogicalNotExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "LogicalNotExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto operandType = operand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!operandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!operandType.value()->toBooleanType(globalSymbolTable)) {
        Logger::get().raiseIllegalOperandTypeError(file, line, operand, "LogicalNot", shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = operandType.value()->getCopy();
    isTyped = true;
    return operandType;
}

auto MultiplicationExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "MultiplicationExpression::getType" << std::endl;
    // number, number -> number
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "Multiplication", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
    if (!leftIntegerType && !leftFloatType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "Multiplication", shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = leftOperandType.value()->getCopy();
    isTyped = true;
    return leftOperandType;
}

auto DivisionExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "DivisionExpression::getType" << std::endl;
    // number, number -> number
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "Division", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
    if (!leftIntegerType && !leftFloatType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "Division", shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = leftOperandType.value()->getCopy();
    isTyped = true;
    return leftOperandType;
}

auto ModuloExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "ModuloExpression::getType" << std::endl;
    // int, int -> int
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "Modulo", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    if (!leftIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "Modulo", shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = leftOperandType.value()->getCopy();
    isTyped = true;
    return leftOperandType;
}

auto AdditionExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "AdditionExpression::getType" << std::endl;
    // number(incl ptr), number(incl ptr) -> number(incl ptr)
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
        auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
        if (!leftIntegerType && !leftFloatType) {
            Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "Addition", shouldIgnoreErrors);
            return std::nullopt;
        }
        inferredType = leftOperandType.value()->getCopy();
        isTyped = true;
        return leftOperandType;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    auto leftPointerType = leftOperandType.value()->toPointerType(globalSymbolTable);
    if (!leftIntegerType && !leftPointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "Addition", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto rightIntegerType = rightOperandType.value()->toIntegerType(globalSymbolTable);
    auto rightPointerType = rightOperandType.value()->toPointerType(globalSymbolTable);
    if (!rightIntegerType && !rightPointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "Addition", shouldIgnoreErrors);
        return std::nullopt;
    }
    if (leftIntegerType && rightIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "Addition", shouldIgnoreErrors);
        return std::nullopt;
    }
    if (leftPointerType && rightPointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "Addition", shouldIgnoreErrors);
        return std::nullopt;
    }
    if (leftPointerType) {
        inferredType = leftOperandType.value()->getCopy();
        isTyped = true;
        return leftOperandType;
    }
    inferredType = rightOperandType.value()->getCopy();
    isTyped = true;
    return rightOperandType;
}

auto SubtractionExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "SubtractionExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
        auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
        auto leftPointerType = leftOperandType.value()->toPointerType(globalSymbolTable);
        if (!leftIntegerType && !leftFloatType && !leftPointerType) {
            Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "Subtraction", shouldIgnoreErrors);
            return std::nullopt;
        }
        if (leftIntegerType || leftFloatType) {
            inferredType = leftOperandType.value()->getCopy();
            isTyped = true;
            return leftOperandType;
        }
        auto type = std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, true, file, 0);
        inferredType = type->getCopy();
        isTyped = true;
        return type;
    }
    auto leftPointerType = leftOperandType.value()->toPointerType(globalSymbolTable);
    if (!leftPointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "Subtraction", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto rightIntegerType = rightOperandType.value()->toIntegerType(globalSymbolTable);
    if (!rightIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "Subtraction", shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = leftOperandType.value()->getCopy();
    isTyped = true;
    return leftOperandType;
}

auto LeftShiftExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "LeftShiftExpression::getType" << std::endl;
    // int, int -> int
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    if (!leftIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "LeftShift", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto rightIntegerType = rightOperandType.value()->toIntegerType(globalSymbolTable);
    if (!rightIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "LeftShift", shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = leftOperandType.value()->getCopy();
    isTyped = true;
    return leftOperandType;
}

auto RightShiftExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "RightShiftExpression::getType" << std::endl;
    // int, int -> int
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    if (!leftIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "RightShift", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto rightIntegerType = rightOperandType.value()->toIntegerType(globalSymbolTable);
    if (!rightIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "RightShift", shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = leftOperandType.value()->getCopy();
    isTyped = true;
    return leftOperandType;
}

auto LessThanExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "LessThanExpression::getType" << std::endl;
    // int/float/pointer, int/float/pointer -> bool
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "LessThan", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
    auto leftPointerType = leftOperandType.value()->toPointerType(globalSymbolTable);
    if (!leftIntegerType && !leftFloatType && !leftPointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "LessThan", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto LessThanOrEqualExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "LessThanOrEqualExpression::getType" << std::endl;
    // int/float/pointer, int/float/pointer -> bool
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "LessThanOrEqual", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
    auto leftPointerType = leftOperandType.value()->toPointerType(globalSymbolTable);
    if (!leftIntegerType && !leftFloatType && !leftPointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "LessThanOrEqual", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto GreaterThanExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "GreaterThanExpression::getType" << std::endl;
    // int/float/pointer, int/float/pointer -> bool
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "GreaterThan", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
    auto leftPointerType = leftOperandType.value()->toPointerType(globalSymbolTable);
    if (!leftIntegerType && !leftFloatType && !leftPointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "GreaterThan", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto GreaterThanOrEqualExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "GreaterThanOrEqualExpression::getType" << std::endl;
    // int/float/pointer, int/float/pointer -> bool
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "GreaterThanOrEqual", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
    auto leftPointerType = leftOperandType.value()->toPointerType(globalSymbolTable);
    if (!leftIntegerType && !leftFloatType && !leftPointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "GreaterThanOrEqual", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto EqualExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "EqualExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "Equal", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
    auto leftBooleanType = leftOperandType.value()->toBooleanType(globalSymbolTable);
    auto leftPointerType = leftOperandType.value()->toPointerType(globalSymbolTable);
    if (!leftIntegerType && !leftFloatType && !leftBooleanType && !leftPointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "Equal", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto NotEqualExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "NotEqualExpression::getType" << std::endl;
    // int/float/bool/pointer, int/float/bool/pointer -> bool
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "NotEqual", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
    auto leftBooleanType = leftOperandType.value()->toBooleanType(globalSymbolTable);
    auto leftPointerType = leftOperandType.value()->toPointerType(globalSymbolTable);
    if (!leftIntegerType && !leftFloatType && !leftBooleanType && !leftPointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "NotEqual", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto BitwiseAndExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "BitwiseAndExpression::getType" << std::endl;
    // int, int -> int
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "BitwiseAnd", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    if (!leftIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "BitwiseAnd", shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = leftOperandType.value()->getCopy();
    isTyped = true;
    return leftOperandType;
}

auto BitwiseXorExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "BitwiseXorExpression::getType" << std::endl;
    // int, int -> int
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "BitwiseXor", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    if (!leftIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "BitwiseXor", shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = leftOperandType.value()->getCopy();
    isTyped = true;
    return leftOperandType;
}

auto BitwiseOrExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "BitwiseOrExpression::getType" << std::endl;
    // int, int -> int
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "BitwiseOr", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    if (!leftIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "BitwiseOr", shouldIgnoreErrors);
        return std::nullopt;
    }
    inferredType = leftOperandType.value()->getCopy();
    isTyped = true;
    return leftOperandType;
}

auto LogicalAndExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "LogicalAndExpression::getType" << std::endl;
    // bool, bool -> bool
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftBooleanType = leftOperandType.value()->toBooleanType(globalSymbolTable);
    if (!leftBooleanType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "LogicalAnd", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto rightBooleanType = rightOperandType.value()->toBooleanType(globalSymbolTable);
    if (!rightBooleanType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "LogicalAnd", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto LogicalOrExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "LogicalOrExpression::getType" << std::endl;
    // bool, bool -> bool
    if (isTyped) {
        return inferredType->getCopy();
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftBooleanType = leftOperandType.value()->toBooleanType(globalSymbolTable);
    if (!leftBooleanType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "LogicalOr", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto rightBooleanType = rightOperandType.value()->toBooleanType(globalSymbolTable);
    if (!rightBooleanType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "LogicalOr", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto AssignmentExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "AssignmentExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    if (leftOperand->isTemporary(globalSymbolTable, localSymbolTable)) {
        Logger::get().raiseAssignmentToTemporaryValueError(file, line, leftOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.value()->isEquivalent(leftOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "Assignment", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto MultiplicationAssignmentExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "MultiplicationAssignmentExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    if (leftOperand->isTemporary(globalSymbolTable, localSymbolTable)) {
        Logger::get().raiseAssignmentToTemporaryValueError(file, line, leftOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "MultiplicationAssignment", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
    if (!leftIntegerType && !leftFloatType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "MultiplicationAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto DivisionAssignmentExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "DivisionAssignmentExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    if (leftOperand->isTemporary(globalSymbolTable, localSymbolTable)) {
        Logger::get().raiseAssignmentToTemporaryValueError(file, line, leftOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "DivisionAssignment", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
    if (!leftIntegerType && !leftFloatType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "DivisionAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto ModuloAssignmentExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "ModuloAssignmentExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    if (leftOperand->isTemporary(globalSymbolTable, localSymbolTable)) {
        Logger::get().raiseAssignmentToTemporaryValueError(file, line, leftOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "ModuloAssignment", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    if (!leftIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "ModuloAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto AdditionAssignmentExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "AdditionAssignmentExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    if (leftOperand->isTemporary(globalSymbolTable, localSymbolTable)) {
        Logger::get().raiseAssignmentToTemporaryValueError(file, line, leftOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
        auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
        if (!leftIntegerType && !leftFloatType) {
            Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "AdditionAssignment", shouldIgnoreErrors);
            return std::nullopt;
        }
        auto type = std::make_unique<BooleanType>(file, 0);
        inferredType = type->getCopy();
        isTyped = true;
        return type;
    }
    auto leftPointerType = leftOperandType.value()->toPointerType(globalSymbolTable);
    if (!leftPointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "AdditionAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto rightIntegerType = rightOperandType.value()->toIntegerType(globalSymbolTable);
    if (!rightIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "AdditionAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto SubtractionAssignmentExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "SubtractionAssignmentExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    if (leftOperand->isTemporary(globalSymbolTable, localSymbolTable)) {
        Logger::get().raiseAssignmentToTemporaryValueError(file, line, leftOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
        auto leftFloatType = leftOperandType.value()->toFloatType(globalSymbolTable);
        if (!leftIntegerType && !leftFloatType) {
            Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "SubtractionAssignment", shouldIgnoreErrors);
            return std::nullopt;
        }
        auto type = std::make_unique<BooleanType>(file, 0);
        inferredType = type->getCopy();
        isTyped = true;
        return type;
    }
    auto leftPointerType = leftOperandType.value()->toPointerType(globalSymbolTable);
    if (!leftPointerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "SubtractionAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto rightIntegerType = rightOperandType.value()->toIntegerType(globalSymbolTable);
    if (!rightIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "SubtractionAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto LeftShiftAssignmentExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "LeftShiftAssignmentExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    if (leftOperand->isTemporary(globalSymbolTable, localSymbolTable)) {
        Logger::get().raiseAssignmentToTemporaryValueError(file, line, leftOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    if (!leftIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "LeftShiftAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto rightIntegerType = rightOperandType.value()->toIntegerType(globalSymbolTable);
    if (!rightIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "LeftShiftAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto RightShiftAssignmentExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "RightShiftAssignmentExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    if (leftOperand->isTemporary(globalSymbolTable, localSymbolTable)) {
        Logger::get().raiseAssignmentToTemporaryValueError(file, line, leftOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    if (!leftIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "RightShiftAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto rightIntegerType = rightOperandType.value()->toIntegerType(globalSymbolTable);
    if (!rightIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "RightShiftAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto BitwiseAndAssignmentExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "BitwiseAndAssignmentExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    if (leftOperand->isTemporary(globalSymbolTable, localSymbolTable)) {
        Logger::get().raiseAssignmentToTemporaryValueError(file, line, leftOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "BitwiseAndAssignment", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    if (!leftIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "BitwiseAndAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto BitwiseXorAssignmentExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "BitwiseXorAssignmentExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    if (leftOperand->isTemporary(globalSymbolTable, localSymbolTable)) {
        Logger::get().raiseAssignmentToTemporaryValueError(file, line, leftOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "BitwiseXorAssignment", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    if (!leftIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, rightOperand, "BitwiseXorAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto BitwiseOrAssignmentExpression::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> std::optional<TypeNode> {
    // std::cout << "BitwiseOrAssignmentExpression::getType" << std::endl;
    if (isTyped) {
        return inferredType->getCopy();
    }
    if (leftOperand->isTemporary(globalSymbolTable, localSymbolTable)) {
        Logger::get().raiseAssignmentToTemporaryValueError(file, line, leftOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftOperandType = leftOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    auto rightOperandType = rightOperand->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
    if (!leftOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!rightOperandType.has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, *this, shouldIgnoreErrors);
        return std::nullopt;
    }
    if (!leftOperandType.value()->isEquivalent(rightOperandType.value(), globalSymbolTable)) {
        Logger::get().raiseMismatchedOperandTypeError(file, line, "BitwiseOrAssignment", leftOperand, rightOperand, shouldIgnoreErrors);
        return std::nullopt;
    }
    auto leftIntegerType = leftOperandType.value()->toIntegerType(globalSymbolTable);
    if (!leftIntegerType) {
        Logger::get().raiseIllegalOperandTypeError(file, line, leftOperand, "BitwiseOrAssignment", shouldIgnoreErrors);
        return std::nullopt;
    }
    auto type = std::make_unique<BooleanType>(file, 0);
    inferredType = type->getCopy();
    isTyped = true;
    return type;
}

auto ExpressionList::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "ExpressionList::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "ExpressionList::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    bool updated = false;
    for (auto &expression : expressions) {
        if (expression->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
    }
    return updated;
}

auto ExpressionList::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, std::vector<TypeNode> &impliedTypes) -> bool {
    // std::cout << "ExpressionList::setType" << std::endl;
    bool updated = false;
    if (expressions.size() == impliedTypes.size()) {
        for (size_t i = 0; i < expressions.size(); i++) {
            if (expressions[i]->setType(globalSymbolTable, localSymbolTable, impliedTypes[i])) {
                updated = true;
            }
        }
    }
    return updated;
}

auto IdentifierExpression::setType(GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "IdentifierExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "IdentifierExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (!impliedType) {
        return false;
    }
    return identifier->setType(impliedType);
}

auto LiteralExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference & /*localSymbolTable*/, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "LiteralExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "LiteralExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (!impliedType) {
        return false;
    }
    return literal->setType(globalSymbolTable, impliedType);
}

auto ArrayExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "ArrayExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "ArrayExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    TypeNode emptyType = nullptr;
    if (!impliedType) {
        expressions->setType(globalSymbolTable, localSymbolTable, emptyType);
    }
    auto arrayType = impliedType->toArrayType(globalSymbolTable);
    if (!arrayType) {
        expressions->setType(globalSymbolTable, localSymbolTable, emptyType);
    }
    auto elementType = arrayType->getElementType();
    return expressions->setType(globalSymbolTable, localSymbolTable, elementType);
}

auto TupleExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "TupleExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "TupleExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    TypeNode emptyType = nullptr;
    if (!impliedType) {
        expressions->setType(globalSymbolTable, localSymbolTable, emptyType);
    }
    auto tupleType = impliedType->toTupleType(globalSymbolTable);
    if (!tupleType) {
        expressions->setType(globalSymbolTable, localSymbolTable, emptyType);
    };
    std::vector<TypeNode> fieldTypes;
    for (size_t i = 0; i < tupleType->getFieldsCount(); i++) {
        fieldTypes.emplace_back(tupleType->getFieldType(i));
    }
    return expressions->setType(globalSymbolTable, localSymbolTable, fieldTypes);
}

auto ReferenceExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "ReferenceExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "ReferenceExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    TypeNode emptyType = nullptr;
    bool updated = false;
    if (operand->setType(globalSymbolTable, localSymbolTable, emptyType)) {
        updated = true;
    }
    if (std::holds_alternative<LiteralNode>(identifierOrLiteral)) {
        if (std::get<LiteralNode>(identifierOrLiteral)->toIntegerLiteral()) {
            TypeNode integerType = std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, false, file, 0);
            if (std::get<LiteralNode>(identifierOrLiteral)->setType(globalSymbolTable, integerType)) {
                updated = true;
            }
        }
    }
    return updated;
}

auto DereferenceExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "DereferenceExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "DereferenceExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    TypeNode emptyType = nullptr;
    bool updated = false;
    if (operand->setType(globalSymbolTable, localSymbolTable, emptyType)) {
        updated = true;
    }
    if (std::holds_alternative<LiteralNode>(identifierOrLiteral)) {
        TypeNode integerType = std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, false, file, 0);
        if (std::get<LiteralNode>(identifierOrLiteral)->setType(globalSymbolTable, integerType)) {
            updated = true;
        }
    }
    return updated;
}

auto SubscriptExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "SubscriptExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "SubscriptExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    bool updated = false;
    if (impliedType) {
        TypeNode pointerType = std::make_unique<PointerType>(impliedType->getCopy(), file, 0);
        if (operand->setType(globalSymbolTable, localSymbolTable, pointerType)) {
            updated = true;
        }
    } else {
        TypeNode emptyType = nullptr;
        if (operand->setType(globalSymbolTable, localSymbolTable, emptyType)) {
            updated = true;
        }
    }
    TypeNode integerType = std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, true, file, 0);
    if (index->setType(globalSymbolTable, localSymbolTable, integerType)) {
        updated = true;
    }
    return updated;
}

auto FunctionCallExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "FunctionCallExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "FunctionCallExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    auto functionName = operand->getName();
    auto operandType = globalSymbolTable.lock()->searchFunction(functionName);
    if (!operandType) {
        bool updated = false;
        for (const auto &expression : arguments->getExpressions()) {
            TypeNode emptyType = nullptr;
            if (expression->setType(globalSymbolTable, localSymbolTable, emptyType)) {
                updated = true;
            }
        }
        return updated;
    }
    auto functionType = operandType->toFunctionType(globalSymbolTable);
    if (!functionType) {
        bool updated = false;
        for (const auto &expression : arguments->getExpressions()) {
            TypeNode emptyType = nullptr;
            if (expression->setType(globalSymbolTable, localSymbolTable, emptyType)) {
                updated = true;
            }
        }
        return updated;
    }
    auto parameterTypes = functionType->getParameterTypes();
    if (parameterTypes->getTypes().size() != arguments->getExpressions().size()) {
        bool updated = false;
        for (const auto &expression : arguments->getExpressions()) {
            TypeNode emptyType = nullptr;
            if (expression->setType(globalSymbolTable, localSymbolTable, emptyType)) {
                updated = true;
            }
        }
        return updated;
    }
    bool updated = false;
    for (size_t i = 0; i < arguments->getExpressions().size(); i++) {
        if (arguments->getExpressions()[i]->setType(globalSymbolTable, localSymbolTable, parameterTypes->getTypes()[i])) {
            updated = true;
        }
    }
    return updated;
}

auto TypeCastExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "TypeCastExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "TypeCastExpression::setType (nullptr)" << std::endl;
    };
    TypeNode emptyType = nullptr;
    return operand->setType(globalSymbolTable, localSymbolTable, emptyType);
}

auto IndirectionExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "IndirectionExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "IndirectionExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    TypeNode emptyType = nullptr;
    if (!impliedType) {
        return operand->setType(globalSymbolTable, localSymbolTable, emptyType);
    }
    TypeNode pointerType = std::make_unique<PointerType>(impliedType->getCopy(), file, 0);
    return operand->setType(globalSymbolTable, localSymbolTable, pointerType);
}

auto AddressOfExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "AddressOfExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "AddressOfExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    TypeNode emptyType = nullptr;
    if (!impliedType) {
        return operand->setType(globalSymbolTable, localSymbolTable, emptyType);
    }
    auto pointerType = impliedType->toPointerType(globalSymbolTable);
    if (!pointerType) {
        return operand->setType(globalSymbolTable, localSymbolTable, emptyType);
    }
    TypeNode pointeeType = pointerType->getPointeeType();
    if (!pointeeType) {
        return operand->setType(globalSymbolTable, localSymbolTable, emptyType);
    }
    return operand->setType(globalSymbolTable, localSymbolTable, pointeeType);
}

auto SizeOfExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "SizeOfExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "SizeOfExpression::setType (nullptr)" << std::endl;
    };
    TypeNode emptyType = nullptr;
    return operand->setType(globalSymbolTable, localSymbolTable, emptyType);
}

auto UnaryPlusExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "UnaryPlusExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "UnaryPlusExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    TypeNode emptyType = nullptr;
    if (!impliedType) {
        return operand->setType(globalSymbolTable, localSymbolTable, emptyType);
    }
    auto integerType = impliedType->toIntegerType(globalSymbolTable);
    if (integerType) {
        TypeNode oneByteIntegerType = std::make_unique<IntegerType>(IntegerSize::ONE_BYTE, integerType->getSignedness(), file, 0);
        TypeNode twoByteIntegerType = std::make_unique<IntegerType>(IntegerSize::TWO_BYTE, integerType->getSignedness(), file, 0);
        TypeNode fourByteIntegerType = std::make_unique<IntegerType>(IntegerSize::FOUR_BYTE, integerType->getSignedness(), file, 0);
        switch (integerType->getIntegerSize()) {
        case IntegerSize::ONE_BYTE:
            return operand->setType(globalSymbolTable, localSymbolTable, emptyType);
        case IntegerSize::TWO_BYTE:
            return operand->setType(globalSymbolTable, localSymbolTable, oneByteIntegerType);
        case IntegerSize::FOUR_BYTE:
            return operand->setType(globalSymbolTable, localSymbolTable, twoByteIntegerType);
        case IntegerSize::EIGHT_BYTE:
            return operand->setType(globalSymbolTable, localSymbolTable, fourByteIntegerType);
        }
    }
    auto floatType = impliedType->toFloatType(globalSymbolTable);
    if (floatType) {
        switch (floatType->getFloatSize()) {
        case FloatSize::FOUR_BYTE:
            return operand->setType(globalSymbolTable, localSymbolTable, emptyType);
        case FloatSize::EIGHT_BYTE:
            TypeNode fourByteFloatType = std::make_unique<FloatType>(FloatSize::FOUR_BYTE, file, 0);
            return operand->setType(globalSymbolTable, localSymbolTable, fourByteFloatType);
        }
    }
    return operand->setType(globalSymbolTable, localSymbolTable, emptyType);
}

auto UnaryMinusExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "UnaryMinusExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "UnaryMinusExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (impliedType && (impliedType->toIntegerType(globalSymbolTable) || impliedType->toFloatType(globalSymbolTable))) {
        return operand->setType(globalSymbolTable, localSymbolTable, impliedType);
    }
    TypeNode emptyType = nullptr;
    return operand->setType(globalSymbolTable, localSymbolTable, emptyType);
}

auto BitwiseNotExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "BitwiseNotExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "BitwiseNotExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (impliedType && impliedType->toIntegerType(globalSymbolTable)) {
        return operand->setType(globalSymbolTable, localSymbolTable, impliedType);
    }
    TypeNode emptyType = nullptr;
    return operand->setType(globalSymbolTable, localSymbolTable, emptyType);
}

auto LogicalNotExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "LogicalNotExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "LogicalNotExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    TypeNode booleanType = std::make_unique<BooleanType>(file, 0);
    return operand->setType(globalSymbolTable, localSymbolTable, booleanType);
}

auto MultiplicationExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "MultiplicationExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "MultiplicationExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (impliedType) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        return updated;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto DivisionExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "DivisionExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "DivisionExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (impliedType) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        return updated;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto ModuloExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "ModuloExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "ModuloExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (impliedType) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        return updated;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto AdditionExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "AdditionExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "AdditionExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (impliedType) {
        if (impliedType->toPointerType(globalSymbolTable)) {
            if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
                if (leftOperand->getInferredType()->toIntegerType(globalSymbolTable)) {
                    bool updated = false;
                    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
                        updated = true;
                    }
                    if (rightOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
                        updated = true;
                    }
                    return updated;
                }
                if (leftOperand->getInferredType()->toPointerType(globalSymbolTable)) {
                    TypeNode integerType = std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, true, file, 0);
                    bool updated = false;
                    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
                        updated = true;
                    }
                    if (rightOperand->setType(globalSymbolTable, localSymbolTable, integerType)) {
                        updated = true;
                    }
                    return updated;
                }
            }
            if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
                if (rightOperand->getInferredType()->toIntegerType(globalSymbolTable)) {
                    bool updated = false;
                    if (leftOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
                        updated = true;
                    }
                    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
                        updated = true;
                    }
                    return updated;
                }
                if (rightOperand->getInferredType()->toPointerType(globalSymbolTable)) {
                    TypeNode integerType = std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, true, file, 0);
                    bool updated = false;
                    if (leftOperand->setType(globalSymbolTable, localSymbolTable, integerType)) {
                        updated = true;
                    }
                    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
                        updated = true;
                    }
                    return updated;
                }
            }
            bool updated = false;
            if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
                updated = true;
            }
            if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
                updated = true;
            }
            return updated;
        }
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        return updated;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (leftOperand->getInferredType()->toPointerType(globalSymbolTable)) {
            TypeNode integerType = std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, true, file, 0);
            if (rightOperand->setType(globalSymbolTable, localSymbolTable, integerType)) {
                updated = true;
            }
        } else {
            if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
                updated = true;
            }
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (rightOperand->getInferredType()->toPointerType(globalSymbolTable)) {
            TypeNode integerType = std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, true, file, 0);
            if (leftOperand->setType(globalSymbolTable, localSymbolTable, integerType)) {
                updated = true;
            }
        } else {
            if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
                updated = true;
            }
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto SubtractionExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "SubtractionExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "SubtractionExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (impliedType) {
        if (impliedType->toPointerType(globalSymbolTable)) {
            if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
                if (leftOperand->getInferredType()->toPointerType(globalSymbolTable)) {
                    TypeNode integerType = std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, true, file, 0);
                    bool updated = false;
                    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
                        updated = true;
                    }
                    if (rightOperand->setType(globalSymbolTable, localSymbolTable, integerType)) {
                        updated = true;
                    }
                    return updated;
                }
            }
            if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
                if (rightOperand->getInferredType()->toIntegerType(globalSymbolTable)) {
                    bool updated = false;
                    if (leftOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
                        updated = true;
                    }
                    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
                        updated = true;
                    }
                    return updated;
                }
            }
            bool updated = false;
            if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
                updated = true;
            }
            if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
                updated = true;
            }
            return updated;
        }
        if (impliedType->toIntegerType(globalSymbolTable)) {
            if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
                if (leftOperand->getInferredType()->toPointerType(globalSymbolTable)) {
                    bool updated = false;
                    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
                        updated = true;
                    }
                    if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
                        updated = true;
                    }
                    return updated;
                }
            }
            if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
                if (rightOperand->getInferredType()->toPointerType(globalSymbolTable)) {
                    bool updated = false;
                    if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
                        updated = true;
                    }
                    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
                        updated = true;
                    }
                    return updated;
                }
            }
        }
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        return updated;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

/// ALL NON-ASSIGNMENT BINARY EXPRESSIONS FOLLOWING HERE SHOULD HAVE BOTH SIDES EQUIVALENT
/// IMPLIED TYPE MIGHT NOT MATCH (E.G. COMPARISON EXPRESSIONS ALWAYS RETURN BOOL)

auto LeftShiftExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "LeftShiftExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "LeftShiftExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (impliedType) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        return updated;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto RightShiftExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "RightShiftExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "RightShiftExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (impliedType) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        return updated;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto LessThanExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "LessThanExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "LessThanExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto LessThanOrEqualExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "LessThanOrEqualExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "LessThanOrEqualExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto GreaterThanExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "GreaterThanExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "GreaterThanExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto GreaterThanOrEqualExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "GreaterThanOrEqualExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "GreaterThanOrEqualExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto EqualExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "EqualExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "EqualExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto NotEqualExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "NotEqualExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "NotEqualExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto BitwiseAndExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "BitwiseAndExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "BitwiseAndExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (impliedType) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        return updated;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto BitwiseXorExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "BitwiseXorExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "BitwiseXorExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (impliedType) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        return updated;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto BitwiseOrExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "BitwiseOrExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "BitwiseOrExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (impliedType) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, impliedType)) {
            updated = true;
        }
        return updated;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto LogicalAndExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "LogicalAndExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "LogicalAndExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    TypeNode booleanType = std::make_unique<BooleanType>(file, 0);
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, booleanType)) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, booleanType)) {
        updated = true;
    }
    return updated;
}

auto LogicalOrExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "LogicalOrExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "LogicalOrExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    TypeNode booleanType = std::make_unique<BooleanType>(file, 0);
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, booleanType)) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, booleanType)) {
        updated = true;
    }
    return updated;
}

auto AssignmentExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "AssignmentExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "AssignmentExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto MultiplicationAssignmentExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "MultiplicationAssignmentExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "MultiplicationAssignmentExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto DivisionAssignmentExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "DivisionAssignmentExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "DivisionAssignmentExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto ModuloAssignmentExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "ModuloAssignmentExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "ModuloAssignmentExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto AdditionAssignmentExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "AdditionAssignmentExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "AdditionAssignmentExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (leftOperand->getInferredType()->toPointerType(globalSymbolTable)) {
            TypeNode integerType = std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, false, file, 0);
            if (rightOperand->setType(globalSymbolTable, localSymbolTable, integerType)) {
                updated = true;
            }
        } else {
            if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
                updated = true;
            }
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto SubtractionAssignmentExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "SubtractionAssignmentExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "SubtractionAssignmentExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (leftOperand->getInferredType()->toPointerType(globalSymbolTable)) {
            TypeNode integerType = std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, false, file, 0);
            if (rightOperand->setType(globalSymbolTable, localSymbolTable, integerType)) {
                updated = true;
            }
        } else {
            if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
                updated = true;
            }
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto LeftShiftAssignmentExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "LeftShiftAssignmentExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "LeftShiftAssignmentExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto RightShiftAssignmentExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "RightShiftAssignmentExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "RightShiftAssignmentExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto BitwiseAndAssignmentExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "BitwiseAndAssignmentExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "BitwiseAndAssignmentExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto BitwiseXorAssignmentExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "BitwiseXorAssignmentExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "BitwiseXorAssignmentExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}

auto BitwiseOrAssignmentExpression::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &impliedType) -> bool {
    if (impliedType) {
        // std::cout << "BitwiseOrAssignmentExpression::setType (" << impliedType->generateSourceCode() << ")" << std::endl;
    } else {
        // std::cout << "BitwiseOrAssignmentExpression::setType (nullptr)" << std::endl;
    }
    if (isTyped) {
        return false;
    }
    if (leftOperand->getInferredType() && !rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    if (!leftOperand->getInferredType() && rightOperand->getInferredType()) {
        bool updated = false;
        if (leftOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
            updated = true;
        }
        return updated;
    }
    bool updated = false;
    if (leftOperand->setType(globalSymbolTable, localSymbolTable, leftOperand->getInferredType())) {
        updated = true;
    }
    if (rightOperand->setType(globalSymbolTable, localSymbolTable, rightOperand->getInferredType())) {
        updated = true;
    }
    return updated;
}
