#include "../include/statement.hpp"
#include "../include/logger.hpp"

auto StatementList::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool {
    // std::cout << "StatementList::getType" << std::endl;
    if (isTyped) {
        return true;
    }
    bool hasError = false;
    for (auto &statement : statements) {
        if (!statement->getType(globalSymbolTable, localSymbolTable, shouldDeclareVariables, shouldIgnoreErrors)) {
            hasError = true;
        }
    }
    if (hasError) {
        Logger::get().raiseTypeResolutionFailureError(file, line, shouldIgnoreErrors);
        return false;
    }
    isTyped = true;
    return true;
}

auto BlockStatement::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool {
    // std::cout << "BlockStatement::getType" << std::endl;
    if (isTyped) {
        return true;
    }
    if (scope.expired()) {
        scope = localSymbolTable.lock()->getChild();
    }
    if (!statements->getType(globalSymbolTable, scope, shouldDeclareVariables, shouldIgnoreErrors)) {
        return false;
    }
    isTyped = true;
    return true;
}

auto IfStatement::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool {
    // std::cout << "IfStatement::getType" << std::endl;
    if (isTyped) {
        return true;
    }
    bool hasError = false;
    if (!conditionExpression->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors).has_value()) {
        hasError = true;
    }
    if (!thenStatement->getType(globalSymbolTable, localSymbolTable, shouldDeclareVariables, shouldIgnoreErrors)) {
        hasError = true;
    }
    if (elseStatement.has_value() && !elseStatement.value()->getType(globalSymbolTable, localSymbolTable, shouldDeclareVariables, shouldIgnoreErrors)) {
        hasError = true;
    }
    if (hasError) {
        Logger::get().raiseTypeResolutionFailureError(file, line, shouldIgnoreErrors);
        return false;
    }
    isTyped = true;
    return true;
}

auto WhileStatement::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool {
    // std::cout << "WhileStatement::getType" << std::endl;
    if (isTyped) {
        return true;
    }
    bool hasError = false;
    if (!conditionExpression->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors).has_value()) {
        hasError = true;
    }
    if (!bodyStatement->getType(globalSymbolTable, localSymbolTable, shouldDeclareVariables, shouldIgnoreErrors)) {
        hasError = true;
    }
    if (hasError) {
        Logger::get().raiseTypeResolutionFailureError(file, line, shouldIgnoreErrors);
        return false;
    }
    isTyped = true;
    return true;
}

auto ForStatement::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool {
    // std::cout << "ForStatement::getType" << std::endl;
    if (isTyped) {
        return true;
    }
    bool hasError = false;
    if (initializationExpression.has_value() && !initializationExpression.value()->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors).has_value()) {
        hasError = true;
    }
    if (conditionExpression.has_value() && !conditionExpression.value()->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors).has_value()) {
        hasError = true;
    }
    if (updateExpression.has_value() && !updateExpression.value()->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors).has_value()) {
        hasError = true;
    }
    if (!bodyStatement->getType(globalSymbolTable, localSymbolTable, shouldDeclareVariables, shouldIgnoreErrors)) {
        hasError = true;
    }
    if (hasError) {
        Logger::get().raiseTypeResolutionFailureError(file, line, shouldIgnoreErrors);
        return false;
    }
    isTyped = true;
    return true;
}

auto ReturnStatement::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool /*shouldDeclareVariables*/, bool shouldIgnoreErrors) -> bool {
    // std::cout << "ReturnStatement::getType" << std::endl;
    if (isTyped) {
        return true;
    }
    if (resultExpression.has_value() && !resultExpression.value()->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors).has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, shouldIgnoreErrors);
        return false;
    }
    isTyped = true;
    return true;
}

auto LetStatement::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldDeclareVariables, bool shouldIgnoreErrors) -> bool {
    // std::cout << "LetStatement::getType" << std::endl;
    if (isTyped) {
        return true;
    }
    if (shouldDeclareVariables) {
        if (type && expression) {
            if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
                auto expressionType = expression->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
                if (expressionType.has_value()) {
                    if (!expressionType.value()->isEquivalent(type, globalSymbolTable)) {
                        return false; // RAISE ERROR
                    }
                    if (!type->toTupleType(globalSymbolTable)) {
                        return false; // RAISE ERROR
                    }
                    if (std::get<std::vector<IdentifierNode>>(identifiers).size() !=
                        type->toTupleType(globalSymbolTable)->getFieldsCount()) {
                        return false; // RAISE ERROR
                    }
                    for (size_t i = 0; i < std::get<std::vector<IdentifierNode>>(identifiers).size(); i++) {
                        auto &identifier = std::get<std::vector<IdentifierNode>>(identifiers)[i];
                        auto identifierType = type->toTupleType(globalSymbolTable)->getFieldType(i);
                        if (!identifier->declare(globalSymbolTable, localSymbolTable, identifierType)) {
                            return false;
                        }
                    }
                    return type != nullptr;
                }
                if (!type->toTupleType(globalSymbolTable)) {
                    return false; // RAISE ERROR
                }
                if (std::get<std::vector<IdentifierNode>>(identifiers).size() !=
                    type->toTupleType(globalSymbolTable)->getFieldsCount()) {
                    return false; // RAISE ERROR
                }
                for (size_t i = 0; i < std::get<std::vector<IdentifierNode>>(identifiers).size(); i++) {
                    auto &identifier = std::get<std::vector<IdentifierNode>>(identifiers)[i];
                    auto identifierType = type->toTupleType(globalSymbolTable)->getFieldType(i);
                    if (!identifier->declare(globalSymbolTable, localSymbolTable, identifierType)) {
                        return false;
                    }
                }
                return false;
            }
            if (std::holds_alternative<IdentifierNode>(identifiers)) {
                auto expressionType = expression->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
                if (expressionType.has_value()) {
                    if (!expressionType.value()->isEquivalent(type, globalSymbolTable)) {
                        return false; // RAISE ERROR
                    }
                    if (!std::get<IdentifierNode>(identifiers)->declare(globalSymbolTable, localSymbolTable, type)) {
                        return false;
                    }
                    return type != nullptr;
                }
                std::get<IdentifierNode>(identifiers)->declare(globalSymbolTable, localSymbolTable, type);
                return false;
            }
        }
        if (type && !expression) {
            if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
                if (!type->toTupleType(globalSymbolTable)) {
                    return false; // RAISE ERROR
                }
                if (std::get<std::vector<IdentifierNode>>(identifiers).size() !=
                    type->toTupleType(globalSymbolTable)->getFieldsCount()) {
                    return false; // RAISE ERROR
                }
                for (size_t i = 0; i < std::get<std::vector<IdentifierNode>>(identifiers).size(); i++) {
                    auto &identifier = std::get<std::vector<IdentifierNode>>(identifiers)[i];
                    auto identifierType = type->toTupleType(globalSymbolTable)->getFieldType(i);
                    if (!identifier->declare(globalSymbolTable, localSymbolTable, identifierType)) {
                        return false;
                    }
                }
                return type != nullptr;
            }
            if (std::holds_alternative<IdentifierNode>(identifiers)) {
                if (!std::get<IdentifierNode>(identifiers)->declare(globalSymbolTable, localSymbolTable, type)) {
                    return false;
                }
                return type != nullptr;
            }
        }
        if (!type && expression) {
            if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
                auto expressionType = expression->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
                if (expressionType.has_value()) {
                    if (!expressionType.value()->toTupleType(globalSymbolTable)) {
                        return false; // RAISE ERROR
                    }
                    if (std::get<std::vector<IdentifierNode>>(identifiers).size() !=
                        expressionType.value()->toTupleType(globalSymbolTable)->getFieldsCount()) {
                        return false; // RAISE ERROR
                    }
                    type = expressionType.value()->getCopy();
                    for (size_t i = 0; i < std::get<std::vector<IdentifierNode>>(identifiers).size(); i++) {
                        auto &identifier = std::get<std::vector<IdentifierNode>>(identifiers)[i];
                        auto identifierType = expressionType.value()->toTupleType(globalSymbolTable)->getFieldType(i);
                        if (!identifier->declare(globalSymbolTable, localSymbolTable, identifierType)) {
                            return false;
                        }
                    }
                    return type != nullptr;
                }
                TypeNode emptyType = nullptr;
                for (auto &identifier : std::get<std::vector<IdentifierNode>>(identifiers)) {
                    if (!identifier->declare(globalSymbolTable, localSymbolTable, emptyType)) {
                        return false;
                    }
                }
                return false;
            }
            if (std::holds_alternative<IdentifierNode>(identifiers)) {
                auto expressionType = expression->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
                if (expressionType.has_value()) {
                    type = expressionType.value()->getCopy();
                    if (!std::get<IdentifierNode>(identifiers)->declare(globalSymbolTable, localSymbolTable, expressionType.value())) {
                        return false;
                    }
                    return type != nullptr;
                }
                TypeNode emptyType = nullptr;
                std::get<IdentifierNode>(identifiers)->declare(globalSymbolTable, localSymbolTable, emptyType);
                return false;
            }
        }
        if (!type && !expression) {
            if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
                TypeNode emptyType = nullptr;
                for (auto &identifier : std::get<std::vector<IdentifierNode>>(identifiers)) {
                    if (!identifier->declare(globalSymbolTable, localSymbolTable, emptyType)) {
                        return false;
                    }
                }
                return type != nullptr;
            }
            if (std::holds_alternative<IdentifierNode>(identifiers)) {
                TypeNode emptyType = nullptr;
                if (!std::get<IdentifierNode>(identifiers)->declare(globalSymbolTable, localSymbolTable, emptyType)) {
                    return false;
                }
                return type != nullptr;
            }
        }
    } else {
        if (type && expression) {
            if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
                auto expressionType = expression->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
                if (!expressionType.has_value()) {
                    return false;
                }
                if (!expressionType.value()->isEquivalent(type, globalSymbolTable)) {
                    return false; // RAISE ERROR
                }
                if (!type->toTupleType(globalSymbolTable)) {
                    return false; // RAISE ERROR
                }
                if (std::get<std::vector<IdentifierNode>>(identifiers).size() !=
                    type->toTupleType(globalSymbolTable)->getFieldsCount()) {
                    return false; // RAISE ERROR
                }
                for (auto &identifier : std::get<std::vector<IdentifierNode>>(identifiers)) {
                    if (!identifier->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors)) {
                        return false;
                    }
                }
                return type != nullptr;
            }
            if (std::holds_alternative<IdentifierNode>(identifiers)) {
                auto expressionType = expression->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
                if (!expressionType.has_value()) {
                    return false;
                }
                if (!expressionType.value()->isEquivalent(type, globalSymbolTable)) {
                    return false; // RAISE ERROR
                }
                if (!std::get<IdentifierNode>(identifiers)->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors)) {
                    return false;
                }
                return type != nullptr;
            }
        }
        if (type && !expression) {
            if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
                if (!type->toTupleType(globalSymbolTable)) {
                    return false; // RAISE ERROR
                }
                if (std::get<std::vector<IdentifierNode>>(identifiers).size() !=
                    type->toTupleType(globalSymbolTable)->getFieldsCount()) {
                    return false; // RAISE ERROR
                }
                for (auto &identifier : std::get<std::vector<IdentifierNode>>(identifiers)) {
                    if (!identifier->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors)) {
                        return false;
                    }
                }
                return type != nullptr;
            }
            if (std::holds_alternative<IdentifierNode>(identifiers)) {
                return static_cast<bool>(std::get<IdentifierNode>(identifiers)->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors));
            }
        }
        if (!type && expression) {
            if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
                auto expressionType = expression->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
                if (!expressionType.has_value()) {
                    return false;
                }
                if (!expressionType.value()->toTupleType(globalSymbolTable)) {
                    return false; // RAISE ERROR
                }
                if (std::get<std::vector<IdentifierNode>>(identifiers).size() !=
                    expressionType.value()->toTupleType(globalSymbolTable)->getFieldsCount()) {
                    return false; // RAISE ERROR
                }
                std::vector<TypeNode> types;
                for (auto &identifier : std::get<std::vector<IdentifierNode>>(identifiers)) {
                    auto identifierType = identifier->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
                    if (identifierType) {
                        return false;
                    }
                    types.emplace_back(std::move(identifierType));
                }
                type = std::make_unique<TupleType>(std::nullopt, std::move(types), file, 0);
                return type != nullptr;
            }
            if (std::holds_alternative<IdentifierNode>(identifiers)) {
                auto expressionType = expression->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
                if (!expressionType.has_value()) {
                    return false;
                }
                auto identifierType = std::get<IdentifierNode>(identifiers)->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
                if (!identifierType) {
                    return false;
                }
                type = std::move(identifierType);
                return type != nullptr;
            }
        }
        if (!type && !expression) {
            if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
                std::vector<TypeNode> types;
                for (auto &identifier : std::get<std::vector<IdentifierNode>>(identifiers)) {
                    auto identifierType = identifier->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
                    if (!identifierType) {
                        return false;
                    }
                    types.emplace_back(std::move(identifierType));
                }
                type = std::make_unique<TupleType>(std::nullopt, std::move(types), file, 0);
                return type != nullptr;
            }
            if (std::holds_alternative<IdentifierNode>(identifiers)) {
                auto identifierType = std::get<IdentifierNode>(identifiers)->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors);
                if (!identifierType) {
                    return false;
                }
                type = std::move(identifierType);
                return type != nullptr;
            }
        }
    }
    return type != nullptr;
}

auto ExpressionStatement::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool /*shouldDeclareVariables*/, bool shouldIgnoreErrors) -> bool {
    // std::cout << "ExpressionStatement::getType" << std::endl;
    if (isTyped) {
        return true;
    }
    if (!expression->getType(globalSymbolTable, localSymbolTable, shouldIgnoreErrors).has_value()) {
        Logger::get().raiseTypeResolutionFailureError(file, line, shouldIgnoreErrors);
        return false;
    }
    isTyped = true;
    return true;
}

auto StatementList::verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus {
    // std::cout << "StatementList::verifyReturnType" << std::endl;
    auto status = ReturnTypeStatus::DoesNotReturn;
    for (auto &statement : statements) {
        switch (statement->verifyReturnType(returnType, globalSymbolTable, localSymbolTable)) {
        case ReturnTypeStatus::ReturnsCorrectType:
            status = ReturnTypeStatus::ReturnsCorrectType;
            break;
        case ReturnTypeStatus::ReturnsIncorrectType:
            return ReturnTypeStatus::ReturnsIncorrectType;
        case ReturnTypeStatus::DoesNotReturn:
            break;
        }
    }
    return status;
}

auto BlockStatement::verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus {
    // std::cout << "BlockStatement::verifyReturnType" << std::endl;
    return statements->verifyReturnType(returnType, globalSymbolTable, localSymbolTable);
}

auto IfStatement::verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus {
    // std::cout << "IfStatement::verifyReturnType" << std::endl;
    auto thenStatementStatus = thenStatement->verifyReturnType(returnType, globalSymbolTable, localSymbolTable);
    if (thenStatementStatus == ReturnTypeStatus::ReturnsIncorrectType) {
        return ReturnTypeStatus::ReturnsIncorrectType;
    }
    if (!elseStatement.has_value()) {
        return ReturnTypeStatus::DoesNotReturn;
    }
    auto elseStatementStatus = elseStatement.value()->verifyReturnType(returnType, globalSymbolTable, localSymbolTable);
    if (elseStatementStatus == ReturnTypeStatus::ReturnsIncorrectType) {
        return ReturnTypeStatus::ReturnsIncorrectType;
    }
    if (thenStatementStatus == ReturnTypeStatus::ReturnsCorrectType && elseStatementStatus == ReturnTypeStatus::ReturnsCorrectType) {
        return ReturnTypeStatus::ReturnsCorrectType;
    }
    return ReturnTypeStatus::DoesNotReturn;
}

auto WhileStatement::verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus {
    // std::cout << "WhileStatement::verifyReturnType" << std::endl;
    auto status = bodyStatement->verifyReturnType(returnType, globalSymbolTable, localSymbolTable);
    if (status == ReturnTypeStatus::ReturnsIncorrectType) {
        return ReturnTypeStatus::ReturnsIncorrectType;
    }
    return ReturnTypeStatus::DoesNotReturn;
}

auto ForStatement::verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus {
    // std::cout << "ForStatement::verifyReturnType" << std::endl;
    auto status = bodyStatement->verifyReturnType(returnType, globalSymbolTable, localSymbolTable);
    if (status == ReturnTypeStatus::ReturnsIncorrectType) {
        return ReturnTypeStatus::ReturnsIncorrectType;
    }
    return ReturnTypeStatus::DoesNotReturn;
}

auto ReturnStatement::verifyReturnType(TypeNode &returnType, GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> ReturnTypeStatus {
    // std::cout << "ReturnStatement::verifyReturnType" << std::endl;
    if (!resultExpression.has_value() && returnType->toVoidType(globalSymbolTable)) {
        return ReturnTypeStatus::ReturnsCorrectType;
    }
    if (resultExpression.has_value() && !returnType->toVoidType(globalSymbolTable)) {
        auto resultType = resultExpression.value()->getType(globalSymbolTable, localSymbolTable, true);
        if (!resultType.has_value()) {
            Logger::get().raiseTypeResolutionFailureError(file, line, false);
            return ReturnTypeStatus::ReturnsIncorrectType;
        }
        if (resultType.value()->isEquivalent(returnType, globalSymbolTable)) {
            return ReturnTypeStatus::ReturnsCorrectType;
        }
        Logger::get().raiseMismatchedReturnTypeError(file, line, resultType.value(), resultExpression.value(), false);
        return ReturnTypeStatus::ReturnsIncorrectType;
    }
    if (resultExpression.has_value() && returnType->toVoidType(globalSymbolTable)) {
        Logger::get().raiseUnexpectedReturnValueError(file, line, resultExpression.value(), false);
    }
    if (!resultExpression.has_value() && !returnType->toVoidType(globalSymbolTable)) {
        Logger::get().raiseMissingReturnValueError(file, line, false);
    }
    return ReturnTypeStatus::ReturnsIncorrectType;
}

auto LetStatement::verifyReturnType(TypeNode & /*returnType*/, GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> ReturnTypeStatus {
    // std::cout << "LetStatement::verifyReturnType" << std::endl;
    return ReturnTypeStatus::DoesNotReturn;
}

auto ExpressionStatement::verifyReturnType(TypeNode & /*returnType*/, GlobalSymbolTableReference & /*globalSymbolTable*/, LocalSymbolTableReference & /*localSymbolTable*/) -> ReturnTypeStatus {
    // std::cout << "ExpressionStatement::verifyReturnType" << std::endl;
    return ReturnTypeStatus::DoesNotReturn;
}

auto StatementList::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool {
    // std::cout << "StatementList::setType" << std::endl;
    if (isTyped) {
        return false;
    }
    bool updated = false;
    for (int i = static_cast<int>(statements.size()) - 1; i >= 0; i--) {
        if (statements[i]->setType(globalSymbolTable, localSymbolTable, returnType)) {
            updated = true;
        }
    }
    return updated;
}

auto BlockStatement::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool {
    // std::cout << "BlockStatement::setType" << std::endl;
    if (isTyped) {
        return false;
    }
    return statements->setType(globalSymbolTable, localSymbolTable, returnType);
}

auto IfStatement::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool {
    // std::cout << "IfStatement::setType" << std::endl;
    if (isTyped) {
        return false;
    }
    bool updated = false;
    TypeNode booleanType = std::make_unique<BooleanType>(file, 0);
    if (conditionExpression->setType(globalSymbolTable, localSymbolTable, booleanType)) {
        updated = true;
    }
    if (thenStatement->setType(globalSymbolTable, localSymbolTable, returnType)) {
        updated = true;
    }
    if (elseStatement.has_value()) {
        if (elseStatement.value()->setType(globalSymbolTable, localSymbolTable, returnType)) {
            updated = true;
        }
    }
    return updated;
}

auto WhileStatement::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool {
    // std::cout << "WhileStatement::setType" << std::endl;
    if (isTyped) {
        return false;
    }
    bool updated = false;
    TypeNode booleanType = std::make_unique<BooleanType>(file, 0);
    if (conditionExpression->setType(globalSymbolTable, localSymbolTable, booleanType)) {
        updated = true;
    }
    if (bodyStatement->setType(globalSymbolTable, localSymbolTable, returnType)) {
        updated = true;
    }
    return updated;
}

auto ForStatement::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool {
    // std::cout << "ForStatement::setType" << std::endl;
    if (isTyped) {
        return false;
    }
    bool updated = false;
    TypeNode booleanType = std::make_unique<BooleanType>(file, 0);
    TypeNode voidType = nullptr;
    if (initializationExpression.has_value()) {
        if (initializationExpression.value()->setType(globalSymbolTable, localSymbolTable, voidType)) {
            updated = true;
        }
    }
    if (conditionExpression.has_value()) {
        if (conditionExpression.value()->setType(globalSymbolTable, localSymbolTable, booleanType)) {
            updated = true;
        }
    }
    if (updateExpression.has_value()) {
        if (updateExpression.value()->setType(globalSymbolTable, localSymbolTable, voidType)) {
            updated = true;
        }
    }
    if (bodyStatement->setType(globalSymbolTable, localSymbolTable, returnType)) {
        updated = true;
    }
    return updated;
}

auto ReturnStatement::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &returnType) -> bool {
    // std::cout << "ReturnStatement::setType" << std::endl;
    if (isTyped) {
        return false;
    }
    if (resultExpression.has_value()) {
        return resultExpression.value()->setType(globalSymbolTable, localSymbolTable, returnType);
    }
    return false;
}

auto LetStatement::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode & /*returnType*/) -> bool {
    // std::cout << "LetStatement::setType" << std::endl;
    if (isTyped) {
        return false;
    }
    bool updated = false;
    if (type && expression) {
        if (expression->getInferredType()) {
            if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
                for (size_t i = 0; i < std::get<std::vector<IdentifierNode>>(identifiers).size(); i++) {
                    auto &identifier = std::get<std::vector<IdentifierNode>>(identifiers)[i];
                    auto identifierType = identifier->getType(globalSymbolTable, localSymbolTable, true);
                    if (!identifierType) {
                        auto tupleType = type->toTupleType(globalSymbolTable);
                        if (tupleType) {
                            auto fieldType = tupleType->getFieldType(i);
                            if (identifier->setType(fieldType)) {
                                updated = true;
                            }
                        }
                    }
                }
            }
            if (std::holds_alternative<IdentifierNode>(identifiers)) {
                auto identifierType = std::get<IdentifierNode>(identifiers)->getType(globalSymbolTable, localSymbolTable, true);
                if (!identifierType) {
                    if (std::get<IdentifierNode>(identifiers)->setType(type)) {
                        updated = true;
                    }
                }
            }
        } else {
            if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
                for (size_t i = 0; i < std::get<std::vector<IdentifierNode>>(identifiers).size(); i++) {
                    auto &identifier = std::get<std::vector<IdentifierNode>>(identifiers)[i];
                    auto identifierType = identifier->getType(globalSymbolTable, localSymbolTable, true);
                    auto tupleType = type->toTupleType(globalSymbolTable);
                    if (tupleType) {
                        auto fieldType = tupleType->getFieldType(i);
                        if (!identifierType) {
                            if (identifier->setType(fieldType)) {
                                updated = true;
                            }
                        }
                    }
                }
                // set expression type
                if (expression->setType(globalSymbolTable, localSymbolTable, type)) {
                    updated = true;
                }
            }
            if (std::holds_alternative<IdentifierNode>(identifiers)) {
                auto identifierType = std::get<IdentifierNode>(identifiers)->getType(globalSymbolTable, localSymbolTable, true);
                if (!identifierType) {
                    if (std::get<IdentifierNode>(identifiers)->setType(type)) {
                        updated = true;
                    }
                }
                if (expression->setType(globalSymbolTable, localSymbolTable, type)) {
                    updated = true;
                }
            }
        }
    }
    if (type && !expression) {
        if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
            for (size_t i = 0; i < std::get<std::vector<IdentifierNode>>(identifiers).size(); i++) {
                auto &identifier = std::get<std::vector<IdentifierNode>>(identifiers)[i];
                auto identifierType = identifier->getType(globalSymbolTable, localSymbolTable, true);
                if (!identifierType) {
                    auto tupleType = type->toTupleType(globalSymbolTable);
                    if (tupleType) {
                        auto fieldType = tupleType->getFieldType(i);
                        if (identifier->setType(fieldType)) {
                            updated = true;
                        }
                    }
                }
            }
        }
        if (std::holds_alternative<IdentifierNode>(identifiers)) {
            auto identifierType = std::get<IdentifierNode>(identifiers)->getType(globalSymbolTable, localSymbolTable, true);
            if (!identifierType) {
                if (std::get<IdentifierNode>(identifiers)->setType(type)) {
                    updated = true;
                }
            }
        }
    }
    if (!type && expression) {
        if (expression->getInferredType()) {
            if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
                std::vector<TypeNode> types;
                for (size_t i = 0; i < std::get<std::vector<IdentifierNode>>(identifiers).size(); i++) {
                    auto &identifier = std::get<std::vector<IdentifierNode>>(identifiers)[i];
                    auto identifierType = identifier->getType(globalSymbolTable, localSymbolTable, true);
                    if (identifierType) {
                        types.emplace_back(identifierType->getCopy());
                    } else {
                        auto tupleType = expression->getInferredType()->toTupleType(globalSymbolTable);
                        if (tupleType) {
                            auto fieldType = tupleType->getFieldType(i);
                            if (fieldType) {
                                types.emplace_back(fieldType->getCopy());
                            }
                            if (identifier->setType(fieldType)) {
                                updated = true;
                            }
                        }
                    }
                }
                if (std::get<std::vector<IdentifierNode>>(identifiers).size() == types.size()) {
                    type = std::make_unique<TupleType>(std::nullopt, std::move(types), file, 0);
                    updated = true;
                } else {
                    type = expression->getInferredType()->getCopy();
                    updated = true;
                }
            }
            if (std::holds_alternative<IdentifierNode>(identifiers)) {
                auto identifierType = std::get<IdentifierNode>(identifiers)->getType(globalSymbolTable, localSymbolTable, true);
                if (identifierType) {
                    type = identifierType->getCopy();
                    updated = true;
                } else {
                    if (std::get<IdentifierNode>(identifiers)->setType(expression->getInferredType())) {
                        updated = true;
                    }
                    type = expression->getInferredType()->getCopy();
                    updated = true;
                }
            }
        } else {
            if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
                std::vector<TypeNode> types;
                for (auto &identifier : std::get<std::vector<IdentifierNode>>(identifiers)) {
                    auto identifierType = identifier->getType(globalSymbolTable, localSymbolTable, true);
                    if (identifierType) {
                        types.emplace_back(identifierType->getCopy());
                    }
                }
                if (std::get<std::vector<IdentifierNode>>(identifiers).size() == types.size()) {
                    TypeNode tupleType = std::make_unique<TupleType>(std::nullopt, std::move(types), file, 0);
                    type = tupleType->getCopy();
                    updated = true;
                    if (expression->setType(globalSymbolTable, localSymbolTable, tupleType)) {
                        updated = true;
                    }
                }
            }
            if (std::holds_alternative<IdentifierNode>(identifiers)) {
                auto identifierType = std::get<IdentifierNode>(identifiers)->getType(globalSymbolTable, localSymbolTable, true);
                if (identifierType) {
                    type = identifierType->getCopy();
                    updated = true;
                    if (expression->setType(globalSymbolTable, localSymbolTable, identifierType)) {
                        updated = true;
                    }
                }
            }
        }
    }
    if (!type && !expression) {
        if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
            std::vector<TypeNode> types;
            for (auto &identifier : std::get<std::vector<IdentifierNode>>(identifiers)) {
                auto identifierType = identifier->getType(globalSymbolTable, localSymbolTable, true);
                if (identifierType) {
                    types.emplace_back(identifierType->getCopy());
                }
            }
            if (std::get<std::vector<IdentifierNode>>(identifiers).size() == types.size()) {
                type = std::make_unique<TupleType>(std::nullopt, std::move(types), file, 0);
                updated = true;
            }
        }
        if (std::holds_alternative<IdentifierNode>(identifiers)) {
            auto identifierType = std::get<IdentifierNode>(identifiers)->getType(globalSymbolTable, localSymbolTable, true);
            if (identifierType) {
                type = identifierType->getCopy();
                updated = true;
            }
        }
    }
    return updated;
}

auto ExpressionStatement::setType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode & /*returnType*/) -> bool {
    // std::cout << "ExpressionStatement::setType" << std::endl;
    if (isTyped) {
        return false;
    }
    TypeNode emptyType = nullptr;
    return expression->setType(globalSymbolTable, localSymbolTable, emptyType);
}
