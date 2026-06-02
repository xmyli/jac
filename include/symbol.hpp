#ifndef SYMBOL_HPP
#define SYMBOL_HPP

#include "type.hpp"

#include <map>
#include <memory>
#include <vector>

class GlobalSymbolTable;
using GlobalSymbolTableNode = std::shared_ptr<GlobalSymbolTable>;
using GlobalSymbolTableReference = std::weak_ptr<GlobalSymbolTable>;

class GlobalSymbolTable {
private:
    std::map<std::string, TypeNode> structuralTypes;
    std::map<std::string, TypeNode> nominalTypes;
    std::map<std::string, TypeNode> functions;

public:
    void insertStructuralType(std::string &identifier, TypeNode &node);
    void insertNominalType(std::string &identifier, TypeNode &node);
    void insertFunction(std::string &identifier, TypeNode &node);
    auto searchType(std::string &identifier) -> TypeNode;
    auto searchFunction(std::string &identifier) -> TypeNode;
    auto isStructuralType(std::string &identifier) -> bool;
    auto isNominalType(std::string &identifier) -> bool;
    auto getStructuralTypes() -> std::map<std::string, TypeNode> &;
    auto getNominalTypes() -> std::map<std::string, TypeNode> &;
    auto getFunctions() -> std::map<std::string, TypeNode> &;
    void insertSystemFunctions();
};

class LocalSymbolTable;
using LocalSymbolTableNode = std::shared_ptr<LocalSymbolTable>;
using LocalSymbolTableReference = std::weak_ptr<LocalSymbolTable>;

class LocalSymbolTable {
private:
    std::map<std::string, TypeNode> variables;
    std::map<std::string, std::string> files;
    std::map<std::string, int> lines;
    LocalSymbolTableReference parent;
    LocalSymbolTableReference self;
    std::vector<LocalSymbolTableNode> children;
    std::string name;

    LocalSymbolTable() = default;

public:
    static auto createLocalSymbolTable(LocalSymbolTableNode &parent) -> LocalSymbolTableNode;
    void insert(std::string &identifier, TypeNode &node, std::string file, int line);
    void update(std::string &identifier, TypeNode &node);
    auto contains(std::string &identifier) -> bool;
    auto search(std::string &identifier, bool includeParents) -> TypeNode;
    auto getChild() -> LocalSymbolTableReference;
    auto getParent() -> LocalSymbolTableReference;
    auto getUniqueName(const std::string &identifierName) -> std::string;
    auto verifyTypes(GlobalSymbolTableReference globalSymbolTable) -> bool;
};

#endif
