#ifndef DECLARATION_HPP
#define DECLARATION_HPP

#include "identifier.hpp"
#include "intermediate.hpp"
#include "literal.hpp"
#include "statement.hpp"
#include "type.hpp"

#include <memory>
#include <string>

/* ============================== DECLARATION ============================== */

enum class StructuralOrNominal {
    Structural,
    Nominal
};

// Declaration
class Declaration {
public:
    virtual ~Declaration() = default;
    virtual auto generateSourceCode() -> std::string = 0;
    virtual auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string = 0;
    virtual auto getName() -> std::string = 0;
};
using DeclarationNode = std::unique_ptr<Declaration>;

// TypeDeclaration
class TypeDeclaration : public Declaration {
private:
    IdentifierNode identifier;
    TypeNode type;
    StructuralOrNominal structuralOrNominal;
    std::string file;
    int line;

public:
    TypeDeclaration(IdentifierNode identifier, TypeNode type, StructuralOrNominal structuralOrNominal, std::string file, int line) : identifier(std::move(identifier)), type(std::move(type)), structuralOrNominal(structuralOrNominal), file(std::move(file)), line(line) {}
    ~TypeDeclaration() override = default;
    auto generateSourceCode() -> std::string override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto getName() -> std::string override;
    auto getType() -> TypeNode &;
    auto analyzeSemantics(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool;

    auto isStructuralOrNominal() -> StructuralOrNominal;
};
using TypeDeclarationNode = std::unique_ptr<TypeDeclaration>;

// Parameter
class Parameter {
private:
    IdentifierNode identifier;
    TypeNode type;
    std::string file;
    int line;

public:
    Parameter(IdentifierNode identifier, TypeNode type, std::string file, int line) : identifier(std::move(identifier)), type(std::move(type)), file(std::move(file)), line(line) {}
    auto generateSourceCode() -> std::string;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string;
    auto getIdentifier() -> IdentifierNode&;
    auto getName() -> std::string;
    auto getType() -> TypeNode;
    auto declare(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool;
};
using ParameterNode = std::unique_ptr<Parameter>;

// ParameterList
class ParameterList {
private:
    std::vector<ParameterNode> parameters;
    std::string file;
    int line;

public:
    ParameterList(std::vector<ParameterNode> parameters, std::string file, int line) : parameters(std::move(parameters)), file(std::move(file)), line(line) {}
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string;
    auto generateSourceCode() -> std::string;
    auto getParameters() -> std::vector<ParameterNode>&;
    auto getTypes() -> TypeListNode;
    auto declare(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool;
};
using ParameterListNode = std::unique_ptr<ParameterList>;

// FunctionDeclaration
class FunctionDeclaration : public Declaration {
private:
    IdentifierNode identifier;
    ParameterListNode parameters;
    TypeNode type;
    StatementListNode statements;
    std::string file;
    int line;

public:
    FunctionDeclaration(IdentifierNode identifier, ParameterListNode parameters, TypeNode type, StatementListNode statements, std::string file, int line) : identifier(std::move(identifier)), parameters(std::move(parameters)), type(std::move(type)), statements(std::move(statements)), file(std::move(file)), line(line) {}
    ~FunctionDeclaration() override = default;
    auto generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> Function;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto getName() -> std::string override;
    auto getType() -> TypeNode;
    auto analyzeSemantics(GlobalSymbolTableReference &globalSymbolTable, LocalSymbolTableReference &localSymbolTable) -> bool;
};
using FunctionDeclarationNode = std::unique_ptr<FunctionDeclaration>;

#endif
