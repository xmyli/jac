#ifndef LITERAL_HPP
#define LITERAL_HPP

#include "type.hpp"

#include <memory>

/* ============================== LITERAL ============================== */

class IntegerLiteral;
class FloatLiteral;
class BooleanLiteral;
class CharacterLiteral;
class StringLiteral;
using IntegerLiteralNode = std::unique_ptr<IntegerLiteral>;
using FloatLiteralNode = std::unique_ptr<FloatLiteral>;
using BooleanLiteralNode = std::unique_ptr<BooleanLiteral>;
using CharacterLiteralNode = std::unique_ptr<CharacterLiteral>;
using StringLiteralNode = std::unique_ptr<StringLiteral>;

// Literal
class Literal {
public:
    virtual ~Literal() = default;

    // PRINTING
    virtual auto generateSourceCode() -> std::string = 0;
    virtual auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string = 0;

    // GETTERS
    virtual auto getType(bool useDefault) -> TypeNode = 0;
    virtual auto setType(GlobalSymbolTableReference &globalSymbolTable, TypeNode &type) -> bool = 0;

    // TYPE CONVERTERS
    virtual auto toIntegerLiteral() -> IntegerLiteralNode;
    virtual auto toFloatLiteral() -> FloatLiteralNode;
    virtual auto toBooleanLiteral() -> BooleanLiteralNode;
    virtual auto toCharacterLiteral() -> CharacterLiteralNode;
    virtual auto toStringLiteral() -> StringLiteralNode;
};
using LiteralNode = std::unique_ptr<Literal>;

// IntegerLiteral
class IntegerLiteral : public Literal {
private:
    uint64_t value;
    std::string suffix;
    std::string file;
    int line;

public:
    IntegerLiteral(uint64_t value, std::string suffix, std::string file, int line) : value(value), suffix(std::move(suffix)), file(std::move(file)), line(line) {}
    ~IntegerLiteral() override = default;
    auto generateSourceCode() -> std::string override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto getType(bool useDefault) -> TypeNode override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, TypeNode &type) -> bool override;
    [[nodiscard]] auto getValue() const -> uint64_t;
    [[nodiscard]] auto getSize() const -> int;
    auto getSuffix() -> std::string;
    auto toIntegerLiteral() -> IntegerLiteralNode override;
};

// FloatLiteral
class FloatLiteral : public Literal {
private:
    double value;
    std::string suffix;
    std::string file;
    int line;

public:
    FloatLiteral(double value, std::string suffix, std::string file, int line) : value(value), suffix(std::move(suffix)), file(std::move(file)), line(line) {}
    ~FloatLiteral() override = default;
    auto generateSourceCode() -> std::string override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto getType(bool useDefault) -> TypeNode override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, TypeNode &type) -> bool override;
    [[nodiscard]] auto getValue() const -> double;
    [[nodiscard]] auto getSize() const -> int;
    auto getSuffix() -> std::string;
    auto toFloatLiteral() -> FloatLiteralNode override;
};

// BooleanLiteral
class BooleanLiteral : public Literal {
private:
    bool value;
    std::string file;
    int line;

public:
    BooleanLiteral(bool value, std::string file, int line) : value(value), file(std::move(file)), line(line) {}
    ~BooleanLiteral() override = default;
    auto generateSourceCode() -> std::string override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto getType(bool useDefault) -> TypeNode override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, TypeNode &type) -> bool override;
    [[nodiscard]] auto getValue() const -> bool;
    [[nodiscard]] auto getSize() const -> int;
    auto toBooleanLiteral() -> BooleanLiteralNode override;
};

// CharacterLiteral
class CharacterLiteral : public Literal {
private:
    char value;
    std::string file;
    int line;

public:
    CharacterLiteral(char value, std::string file, int line) : value(value), file(std::move(file)), line(line) {}
    ~CharacterLiteral() override = default;
    auto generateSourceCode() -> std::string override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto getType(bool useDefault) -> TypeNode override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, TypeNode &type) -> bool override;
    [[nodiscard]] auto getValue() const -> char;
    [[nodiscard]] auto getSize() const -> int;
    auto toCharacterLiteral() -> CharacterLiteralNode override;
};

// StringLiteral
class StringLiteral : public Literal {
private:
    std::string value;
    std::string file;
    int line;

public:
    StringLiteral(std::string value, std::string file, int line) : value(std::move(value)), file(std::move(file)), line(line) {}
    ~StringLiteral() override = default;
    auto generateSourceCode() -> std::string override;
    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto getType(bool useDefault) -> TypeNode override;
    auto setType(GlobalSymbolTableReference &globalSymbolTable, TypeNode &type) -> bool override;
    [[nodiscard]] auto getValue() const -> std::string;
    [[nodiscard]] auto getSize() const -> int;
    auto toStringLiteral() -> StringLiteralNode override;
};

#endif
