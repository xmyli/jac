#include "../include/declaration.hpp"
#include "../include/logger.hpp"

#include <iostream>

auto TypeDeclaration::getName() -> std::string {
    return identifier->getName();
}

auto TypeDeclaration::getType() -> TypeNode & {
    return type;
}

auto TypeDeclaration::analyzeSemantics(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference & /*localSymbolTable*/) -> bool {
    std::set<std::string> visited;
    auto name = identifier->getName();
    visited.insert(name);
    GlobalSymbolTableReference _globalSymbolTable = globalSymbolTable;
    auto result = type->getSize(_globalSymbolTable, visited);
    if (!result) {
        Logger::get().raiseIllegalTypeDeclarationError(file, line, name, false);
        return false;
    }
    return true;
}

auto TypeDeclaration::isStructuralOrNominal() -> StructuralOrNominal {
    return structuralOrNominal;
}

auto Parameter::getIdentifier() -> IdentifierNode & {
    return identifier;
}

auto Parameter::getName() -> std::string {
    return identifier->getName();
}

auto Parameter::getType() -> TypeNode {
    return type->getCopy();
}

auto Parameter::declare(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool {
    return this->identifier->declare(globalSymbolTable, localSymbolTable, this->type);
}

auto ParameterList::getTypes() -> TypeListNode {
    std::vector<TypeNode> types;
    types.reserve(parameters.size());
    for (auto &parameter : parameters) {
        types.emplace_back(parameter->getType()->getCopy());
    }
    return std::make_unique<TypeList>(std::move(types), file, 0);
}

auto ParameterList::getParameters() -> std::vector<ParameterNode> & {
    return parameters;
}

auto ParameterList::declare(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool {
    for (auto &parameter : this->parameters) {
        if (!parameter->declare(globalSymbolTable, localSymbolTable)) {
            return false;
        }
    }
    return true;
}

auto FunctionDeclaration::getName() -> std::string {
    return identifier->getName();
}

auto FunctionDeclaration::getType() -> TypeNode {
    auto parameterTypes = parameters->getTypes()->getCopy();
    auto returnType = type->getCopy();
    return std::make_unique<FunctionType>(std::move(parameterTypes), std::move(returnType), file, 0);
}

auto FunctionDeclaration::analyzeSemantics(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool {
    auto name = identifier->getName();

    auto newSymbolTable = localSymbolTable.lock()->getChild();
    if (!this->parameters->declare(globalSymbolTable, newSymbolTable)) {
        Logger::get().raiseInternalError(file, line, "FunctionDeclaration::analyzeSemantics");
        return false;
    }

    if (!statements->getType(globalSymbolTable, newSymbolTable, true, true)) {
        if (Logger::get().hasErrors()) {
            Logger::get().raiseIllegalFunctionDeclarationError(file, line, name, false);
            return false;
        }
        while (true) {
            if (!statements->setType(globalSymbolTable, newSymbolTable, type)) {
                break;
            }
            if (statements->getType(globalSymbolTable, newSymbolTable, false, true)) {
                break;
            }
        }
        if (!statements->getType(globalSymbolTable, newSymbolTable, false, false)) {
            Logger::get().raiseIllegalFunctionDeclarationError(file, line, name, false);
            return false;
        }
    }

    switch (statements->verifyReturnType(type, globalSymbolTable, newSymbolTable)) {
    case ReturnTypeStatus::ReturnsIncorrectType:
        Logger::get().raiseIllegalFunctionDeclarationError(file, line, name, false);
        return false;
    case ReturnTypeStatus::DoesNotReturn:
        if (!type->toVoidType(globalSymbolTable)) {
            Logger::get().raiseMissingReturnStatementError(file, line, name, false);
            return false;
        }
        break;
    default:
        break;
    }
    return true;
}
