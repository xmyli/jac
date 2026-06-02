#include "../include/logger.hpp"

#include <cwchar>
#include <iostream>

auto Identifier::getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> TypeNode {
    // std::cout << "Identifier::getType" << std::endl;
    if (scope.expired()) {
        scope = localSymbolTable;
    }
    auto functionType = globalSymbolTable.lock()->searchFunction(name);
    if (functionType) {
        return functionType;
    }
    auto variableType = scope.lock()->search(name, true);
    if (variableType) {
        return variableType;
    }
    if (scope.lock()->contains(name)) {
        Logger::get().raiseAmbiguousIdentifierTypeError(file, line, *this, shouldIgnoreErrors);
    } else {
        Logger::get().raiseUndeclaredIdentifierNameError(file, line, *this, false);
    }
    return nullptr;
}

auto Identifier::setType(TypeNode &type) -> bool {
    if (!type) {
        return false;
    }
    if (scope.expired()) {
        return false;
    }
    if (!scope.lock()->contains(name)) {
        return false;
    }
    if (scope.lock()->search(name, true)) {
        return false;
    }
    scope.lock()->update(name, type);
    return true;
}

auto Identifier::declare(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &type) -> bool {
    // std::cout << "Identifier::declare" << std::endl;
    if (!scope.expired() || globalSymbolTable.lock()->searchFunction(name) || localSymbolTable.lock()->search(name, false)) {
        Logger::get().raiseRedeclaredIdentifierNameError(file, line, *this, false);
        return false;
    }
    scope = localSymbolTable;
    localSymbolTable.lock()->insert(name, type, file, line);
    return true;
}

auto Identifier::getScopedName() -> std::string {
    if (scope.expired()) {
        // ERROR
        return "";
    }
    return scope.lock()->getUniqueName(name);
}

auto Identifier::getSize(GlobalSymbolTableReference &globalSymbolTable) -> int {
    auto type = this->getType(globalSymbolTable, scope, true);
    if (!type) {
        // ERROR
        return -1;
    }
    std::set<std::string> visited;
    auto size = type->getSize(globalSymbolTable, visited);
    if (!size.has_value()) {
        // ERROR
        return -1;
    }
    return size.value();
}

auto Identifier::getInferredType(GlobalSymbolTableReference &globalSymbolTable) -> TypeNode {
    return this->getType(globalSymbolTable, scope, true);
}
