#ifndef IDENTIFIER_HPP
#define IDENTIFIER_HPP

#include "intermediate.hpp"
#include "symbol.hpp"
#include "type.hpp"

#include <variant>

class Identifier {
private:
    LocalSymbolTableReference scope;
    std::string name;
    std::string file;
    int line;

public:
    Identifier(std::string name, std::string file, int line) : name(std::move(name)), file(std::move(file)), line(line) {}
    // debug logging
    auto generateSourceCode() -> std::string;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string;

    // getters
    auto getName() -> std::string { return name; }

    auto getType(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, bool shouldIgnoreErrors) -> TypeNode;
    auto setType(TypeNode &type) -> bool;

    auto declare(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable, TypeNode &type) -> bool;
    auto getSize(GlobalSymbolTableReference &globalSymbolTable) -> int;
    auto getInferredType(GlobalSymbolTableReference &globalSymbolTable) -> TypeNode;
    auto getScopedName() -> std::string;
};
using IdentifierNode = std::unique_ptr<Identifier>;

#endif
