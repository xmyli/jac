#include "../include/symbol.hpp"
#include "../include/logger.hpp"
#include "../include/unique.hpp"

#include <iostream>
#include <memory>
#include <string>

void GlobalSymbolTable::insertStructuralType(std::string &identifier, TypeNode &node) {
    structuralTypes.emplace(identifier, node->getCopy());
}

void GlobalSymbolTable::insertNominalType(std::string &identifier, TypeNode &node) {
    nominalTypes.emplace(identifier, node->getCopy());
}

void GlobalSymbolTable::insertFunction(std::string &identifier, TypeNode &node) {
    functions.emplace(identifier, node->getCopy());
}

auto GlobalSymbolTable::searchType(std::string &identifier) -> TypeNode {
    if (structuralTypes.count(identifier) != 0) {
        return structuralTypes.at(identifier)->getCopy();
    }
    if (nominalTypes.count(identifier) != 0) {
        return nominalTypes.at(identifier)->getCopy();
    }
    return nullptr;
}

auto GlobalSymbolTable::searchFunction(std::string &identifier) -> TypeNode {
    if (functions.count(identifier) != 0) {
        return functions.at(identifier)->getCopy();
    }
    return nullptr;
}

auto GlobalSymbolTable::isStructuralType(std::string &identifier) -> bool {
    return structuralTypes.count(identifier) != 0;
}

auto GlobalSymbolTable::isNominalType(std::string &identifier) -> bool {
    return nominalTypes.count(identifier) != 0;
}

auto GlobalSymbolTable::getStructuralTypes() -> std::map<std::string, TypeNode> & {
    return structuralTypes;
}

auto GlobalSymbolTable::getNominalTypes() -> std::map<std::string, TypeNode> & {
    return nominalTypes;
}

auto GlobalSymbolTable::getFunctions() -> std::map<std::string, TypeNode> & {
    return functions;
}

void GlobalSymbolTable::insertSystemFunctions() {
    std::string file = "SYSTEM";

    auto unsigned8Type = std::make_unique<IntegerType>(IntegerSize::ONE_BYTE, false, file, 0);
    auto unsigned32Type = std::make_unique<IntegerType>(IntegerSize::FOUR_BYTE, false, file, 0);
    auto unsigned64Type = std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, false, file, 0);
    auto unsigned8PointerType = std::make_unique<PointerType>(unsigned8Type->getCopy(), file, 0);

    // read(stream: unsigned32) -> unsigned8
    std::string readName = "read";
    std::vector<TypeNode> readParameterTypesVector;
    readParameterTypesVector.emplace_back(unsigned32Type->getCopy());
    auto readParameterTypes = std::make_unique<TypeList>(std::move(readParameterTypesVector), file, 0);
    auto readReturnType = unsigned8Type->getCopy();
    TypeNode readType = std::make_unique<FunctionType>(std::move(readParameterTypes), std::move(readReturnType), file, 0);
    this->insertFunction(readName, readType);

    // write(value: unsigned8, stream: unsigned32)
    std::string writeName = "write";
    std::vector<TypeNode> writeParameterTypesVector;
    writeParameterTypesVector.emplace_back(unsigned8Type->getCopy());
    writeParameterTypesVector.emplace_back(unsigned32Type->getCopy());
    auto writeParameterTypes = std::make_unique<TypeList>(std::move(writeParameterTypesVector), file, 0);
    auto writeReturnType = std::make_unique<VoidType>(file, 0);
    TypeNode writeType = std::make_unique<FunctionType>(std::move(writeParameterTypes), std::move(writeReturnType), file, 0);
    this->insertFunction(writeName, writeType);

    // open(name: *unsigned8) -> unsigned32
    std::string openName = "open";
    std::vector<TypeNode> openParameterTypesVector;
    openParameterTypesVector.emplace_back(unsigned8PointerType->getCopy());
    auto openParameterTypes = std::make_unique<TypeList>(std::move(openParameterTypesVector), file, 0);
    auto openReturnType = unsigned32Type->getCopy();
    TypeNode openType = std::make_unique<FunctionType>(std::move(openParameterTypes), std::move(openReturnType), file, 0);
    this->insertFunction(openName, openType);

    // close(stream: unsigned32)
    std::string closeName = "close";
    std::vector<TypeNode> closeParameterTypesVector;
    closeParameterTypesVector.emplace_back(unsigned32Type->getCopy());
    auto closeParameterTypes = std::make_unique<TypeList>(std::move(closeParameterTypesVector), file, 0);
    auto closeReturnType = std::make_unique<VoidType>(file, 0);
    TypeNode closeType = std::make_unique<FunctionType>(std::move(closeParameterTypes), std::move(closeReturnType), file, 0);
    this->insertFunction(closeName, closeType);

    // alloc(size: unsigned64) -> *unsigned8
    std::string allocName = "alloc";
    std::vector<TypeNode> allocParameterTypesVector;
    allocParameterTypesVector.emplace_back(unsigned64Type->getCopy());
    auto allocParameterTypes = std::make_unique<TypeList>(std::move(allocParameterTypesVector), file, 0);
    auto allocReturnType = unsigned8PointerType->getCopy();
    TypeNode allocType = std::make_unique<FunctionType>(std::move(allocParameterTypes), std::move(allocReturnType), file, 0);
    this->insertFunction(allocName, allocType);

    // dealloc(address: *unsigned8)
    std::string deallocName = "dealloc";
    std::vector<TypeNode> deallocParameterTypesVector;
    deallocParameterTypesVector.emplace_back(unsigned8PointerType->getCopy());
    auto deallocParameterTypes = std::make_unique<TypeList>(std::move(deallocParameterTypesVector), file, 0);
    auto deallocReturnType = std::make_unique<VoidType>(file, 0);
    TypeNode deallocType = std::make_unique<FunctionType>(std::move(deallocParameterTypes), std::move(deallocReturnType), file, 0);
    this->insertFunction(deallocName, deallocType);
}

auto LocalSymbolTable::createLocalSymbolTable(LocalSymbolTableNode &parent) -> LocalSymbolTableNode {
    // std::cout << "SymbolTable::createSymbolTable" << std::endl;
    auto symbolTable = std::make_shared<LocalSymbolTable>(LocalSymbolTable());
    symbolTable->parent = parent;
    symbolTable->self = symbolTable;
    symbolTable->children = std::vector<LocalSymbolTableNode>();
    if (parent != nullptr) {
        symbolTable->name = parent->name + "_" + std::to_string(UniqueNumberGenerator::getInstance().getUniqueNumber(parent->name));
    } else {
        symbolTable->name = std::to_string(UniqueNumberGenerator::getInstance().getUniqueNumber("scope"));
    }
    return symbolTable;
}

void LocalSymbolTable::insert(std::string &identifier, TypeNode &node, std::string file, int line) {
    // std::cout << "SymbolTable::insertVariable" << std::endl;
    if (node) {
        variables.emplace(identifier, node->getCopy());
        files.emplace(identifier, file);
        lines.emplace(identifier, line);
        std::cout << "Inserted " << identifier << " into local symbol table with type " << node->generateSourceCode() << std::endl;
    } else {
        variables.emplace(identifier, nullptr);
        files.emplace(identifier, file);
        lines.emplace(identifier, line);
        std::cout << "Inserted " << identifier << " into local symbol table with type nullptr" << std::endl;
    }
}

void LocalSymbolTable::update(std::string &identifier, TypeNode &node) {
    if (variables.count(identifier) != 0) {
        variables[identifier] = node->getCopy();
        std::cout << "Updated " << identifier << " into local symbol table with type " << node->generateSourceCode() << std::endl;
    }
    if (!parent.expired()) {
        parent.lock()->update(identifier, node);
    }
}

auto LocalSymbolTable::contains(std::string &identifier) -> bool {
    if (variables.count(identifier) != 0) {
        return true;
    }
    if (!parent.expired()) {
        return parent.lock()->contains(identifier);
    }
    return false;
}

auto LocalSymbolTable::search(std::string &identifier, bool includeParents) -> TypeNode {
    // std::cout << "SymbolTable::searchVariable" << std::endl;
    if (variables.count(identifier) != 0) {
        if (variables.at(identifier)) {
            return variables.at(identifier)->getCopy();
        }
        return nullptr;
    }
    if (!parent.expired() && includeParents) {
        return parent.lock()->search(identifier, true);
    }
    return nullptr;
}

auto LocalSymbolTable::getChild() -> LocalSymbolTableReference {
    // std::cout << "SymbolTable::getChild" << std::endl;
    auto _self = self.lock();
    auto child = createLocalSymbolTable(_self);
    children.emplace_back(child);
    return child;
}

auto LocalSymbolTable::getParent() -> LocalSymbolTableReference {
    // std::cout << "SymbolTable::getParent" << std::endl;
    return parent;
}

auto LocalSymbolTable::getUniqueName(const std::string &identifierName) -> std::string {
    if (variables.count(identifierName) != 0) {
        if (variables.at(identifierName)) {
            return identifierName + "_" + name;
        }
        // ERROR: Identifier is declared but has no type.
        return "";
    }
    if (!parent.expired()) {
        return parent.lock()->getUniqueName(identifierName);
    }
    // ERROR: Identifier is not declared in symbol table.
    return "";
}

auto LocalSymbolTable::verifyTypes(GlobalSymbolTableReference globalSymbolTable) -> bool {
    for (auto &[variableName, variableType] : variables) {
        std::set<std::string> visited;
        if (variableType && !variableType->getSize(globalSymbolTable, visited).has_value()) {
            Logger::get().raiseIncompleteIdentifierTypeError(files.at(variableName), lines.at(variableName), variableName, variableType, false);
            return false;
        }
    }
    for (auto &child : children) {
        if (!child->verifyTypes(globalSymbolTable)) {
            return false;
        }
    }
    return true;
}
