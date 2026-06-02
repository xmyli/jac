#ifndef TYPE_HPP
#define TYPE_HPP

#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

enum class IntegerSize {
    ONE_BYTE,
    TWO_BYTE,
    FOUR_BYTE,
    EIGHT_BYTE
};

enum class FloatSize {
    FOUR_BYTE,
    EIGHT_BYTE
};

/* ============================== TYPE ============================== */

class GlobalSymbolTable;
using GlobalSymbolTableNode = std::shared_ptr<GlobalSymbolTable>;
using GlobalSymbolTableReference = std::weak_ptr<GlobalSymbolTable>;

class LocalSymbolTable;
using LocalSymbolTableNode = std::shared_ptr<LocalSymbolTable>;
using LocalSymbolTableReference = std::weak_ptr<LocalSymbolTable>;

// Type
class TypeList;
class Type;
class VoidType;
class IntegerType;
class FloatType;
class BooleanType;
class PointerType;
class ArrayType;
class TupleType;
class FunctionType;
class TypeAlias;
using TypeNode = std::unique_ptr<Type>;
using TypeListNode = std::unique_ptr<TypeList>;
using VoidTypeNode = std::unique_ptr<VoidType>;
using IntegerTypeNode = std::unique_ptr<IntegerType>;
using FloatTypeNode = std::unique_ptr<FloatType>;
using BooleanTypeNode = std::unique_ptr<BooleanType>;
using PointerTypeNode = std::unique_ptr<PointerType>;
using ArrayTypeNode = std::unique_ptr<ArrayType>;
using TupleTypeNode = std::unique_ptr<TupleType>;
using FunctionTypeNode = std::unique_ptr<FunctionType>;
using TypeAliasNode = std::unique_ptr<TypeAlias>;

class TypeList {
private:
    std::vector<TypeNode> types;
    std::string file;
    int line;

public:
    TypeList(std::vector<TypeNode> types, std::string file, int line) : types(std::move(types)), file(std::move(file)), line(line) {}
    ~TypeList() = default;

    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string;
    auto generateSourceCode() -> std::string;
    auto getCopy() -> TypeListNode;
    auto isEquivalent(TypeListNode &typeListNode, GlobalSymbolTableReference &globalSymbolTable) -> bool;
    auto isEquivalent(TypeListNode &typeListNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool;

    auto getTypes() -> std::vector<TypeNode> &;
};

class Type {
protected:
    int dataSize = 0;

public:
    virtual ~Type() = default;

    virtual auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string = 0;
    virtual auto generateSourceCode() -> std::string = 0;

    virtual auto toVoidType(GlobalSymbolTableReference &globalSymbolTable) -> VoidTypeNode;
    virtual auto toIntegerType(GlobalSymbolTableReference &globalSymbolTable) -> IntegerTypeNode;
    virtual auto toFloatType(GlobalSymbolTableReference &globalSymbolTable) -> FloatTypeNode;
    virtual auto toBooleanType(GlobalSymbolTableReference &globalSymbolTable) -> BooleanTypeNode;
    virtual auto toPointerType(GlobalSymbolTableReference &globalSymbolTable) -> PointerTypeNode;
    virtual auto toArrayType(GlobalSymbolTableReference &globalSymbolTable) -> ArrayTypeNode;
    virtual auto toTupleType(GlobalSymbolTableReference &globalSymbolTable) -> TupleTypeNode;
    virtual auto toFunctionType(GlobalSymbolTableReference &globalSymbolTable) -> FunctionTypeNode;
    virtual auto toTypeAlias(GlobalSymbolTableReference &globalSymbolTable) -> TypeAliasNode;

    virtual auto getCopy() -> TypeNode = 0;

    virtual auto getSize(GlobalSymbolTableReference &globalSymbolTable, std::set<std::string> &visited) -> std::optional<int> = 0;

    auto isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable) -> bool;
    virtual auto isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool = 0;
};

// VoidType
class VoidType : public Type {
private:
    std::string file;
    int line;

public:
    VoidType(std::string file, int line) : file(std::move(file)), line(line) {}
    ~VoidType() override = default;

    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto toVoidType(GlobalSymbolTableReference &globalSymbolTable) -> VoidTypeNode override;
    auto getCopy() -> TypeNode override;
    auto getSize(GlobalSymbolTableReference &globalSymbolTable, std::set<std::string> &visited) -> std::optional<int> override;
    auto isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool override;
};

// IntegerType
class IntegerType : public Type {
private:
    IntegerSize integerSize;
    bool isSigned;
    std::string file;
    int line;

public:
    IntegerType(IntegerSize integerSize, bool isSigned, std::string file, int line) : integerSize(integerSize), isSigned(isSigned), file(std::move(file)), line(line) {}
    ~IntegerType() override = default;

    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto toIntegerType(GlobalSymbolTableReference &globalSymbolTable) -> IntegerTypeNode override;
    auto getCopy() -> TypeNode override;
    auto getSize(GlobalSymbolTableReference &globalSymbolTable, std::set<std::string> &visited) -> std::optional<int> override;
    auto isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool override;

    [[nodiscard]] auto getIntegerSize() const -> IntegerSize;
    [[nodiscard]] auto getSignedness() const -> bool;
};

// FloatType
class FloatType : public Type {
private:
    FloatSize floatSize;
    std::string file;
    int line;

public:
    FloatType(FloatSize floatSize, std::string file, int line) : floatSize(floatSize), file(std::move(file)), line(line) {}
    ~FloatType() override = default;

    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto toFloatType(GlobalSymbolTableReference &globalSymbolTable) -> FloatTypeNode override;
    auto getCopy() -> TypeNode override;
    auto getSize(GlobalSymbolTableReference &globalSymbolTable, std::set<std::string> &visited) -> std::optional<int> override;
    auto isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool override;

    auto getFloatSize() -> FloatSize;
};

// BooleanType
class BooleanType : public Type {
private:
    std::string file;
    int line;

public:
    BooleanType(std::string file, int line) : file(std::move(file)), line(line) {}
    ~BooleanType() override = default;

    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto toBooleanType(GlobalSymbolTableReference &globalSymbolTable) -> BooleanTypeNode override;
    auto getCopy() -> TypeNode override;
    auto getSize(GlobalSymbolTableReference &globalSymbolTable, std::set<std::string> &visited) -> std::optional<int> override;
    auto isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool override;
};

// PointerType
class PointerType : public Type {
private:
    TypeNode pointeeType;
    std::string file;
    int line;

public:
    PointerType(TypeNode pointeeType, std::string file, int line) : pointeeType(std::move(pointeeType)), file(std::move(file)), line(line) {}
    ~PointerType() override = default;

    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto toPointerType(GlobalSymbolTableReference &globalSymbolTable) -> PointerTypeNode override;
    auto getCopy() -> TypeNode override;
    auto getSize(GlobalSymbolTableReference &globalSymbolTable, std::set<std::string> &visited) -> std::optional<int> override;
    auto isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool override;

    auto getPointeeType() -> TypeNode;
};

// ArrayType
class ArrayType : public Type {
private:
    int arraySize;
    TypeNode elementType;
    std::string file;
    int line;

public:
    ArrayType(int arraySize, TypeNode elementType, std::string file, int line) : arraySize(arraySize), elementType(std::move(elementType)), file(std::move(file)), line(line) {}
    ~ArrayType() override = default;

    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto toArrayType(GlobalSymbolTableReference &globalSymbolTable) -> ArrayTypeNode override;
    auto getCopy() -> TypeNode override;
    auto getSize(GlobalSymbolTableReference &globalSymbolTable, std::set<std::string> &visited) -> std::optional<int> override;
    auto isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool override;

    auto getElementType() -> TypeNode;
};

// TupleType
class TupleType : public Type {
private:
    std::optional<std::map<std::string, int>> fieldNames;
    std::vector<TypeNode> fieldTypes;
    std::string file;
    int line;

public:
    TupleType(std::optional<std::map<std::string, int>> fieldNames, std::vector<TypeNode> fieldTypes, std::string file, int line) : fieldNames(std::move(fieldNames)), fieldTypes(std::move(fieldTypes)), file(std::move(file)), line(line) {}
    ~TupleType() override = default;

    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto toTupleType(GlobalSymbolTableReference &globalSymbolTable) -> TupleTypeNode override;
    auto getCopy() -> TypeNode override;
    auto getSize(GlobalSymbolTableReference &globalSymbolTable, std::set<std::string> &visited) -> std::optional<int> override;
    auto isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool override;

    auto getFieldsCount() -> size_t;
    auto getFieldType(std::string &fieldName) -> TypeNode;
    auto getFieldType(size_t fieldIndex) -> TypeNode;
    auto getFieldOffset(GlobalSymbolTableReference &globalSymbolTable, std::string &fieldName) -> std::optional<int>;
    auto getFieldOffset(GlobalSymbolTableReference &globalSymbolTable, size_t fieldIndex) -> std::optional<int>;
};

// FunctionType
class FunctionType : public Type {
private:
    TypeListNode parameterTypes;
    TypeNode returnType;
    std::string file;
    int line;

public:
    FunctionType(TypeListNode parameterTypes, TypeNode returnType, std::string file, int line) : parameterTypes(std::move(parameterTypes)), returnType(std::move(returnType)), file(std::move(file)), line(line) {}
    ~FunctionType() override = default;

    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto toFunctionType(GlobalSymbolTableReference &globalSymbolTable) -> FunctionTypeNode override;
    auto getCopy() -> TypeNode override;
    auto getSize(GlobalSymbolTableReference &globalSymbolTable, std::set<std::string> &visited) -> std::optional<int> override;
    auto isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool override;

    auto getParameterTypes() -> TypeListNode;
    auto getReturnType() -> TypeNode;
};

// TypeAlias
class TypeAlias : public Type {
private:
    std::string name;
    std::string file;
    int line;

public:
    TypeAlias(std::string name, std::string file, int line) : name(std::move(name)), file(std::move(file)), line(line) {}
    ~TypeAlias() override = default;

    auto generateTreeDiagram(std::string indentation, bool isLast) -> std::string override;
    auto generateSourceCode() -> std::string override;
    auto toVoidType(GlobalSymbolTableReference &globalSymbolTable) -> VoidTypeNode override;
    auto toIntegerType(GlobalSymbolTableReference &globalSymbolTable) -> IntegerTypeNode override;
    auto toFloatType(GlobalSymbolTableReference &globalSymbolTable) -> FloatTypeNode override;
    auto toBooleanType(GlobalSymbolTableReference &globalSymbolTable) -> BooleanTypeNode override;
    auto toPointerType(GlobalSymbolTableReference &globalSymbolTable) -> PointerTypeNode override;
    auto toArrayType(GlobalSymbolTableReference &globalSymbolTable) -> ArrayTypeNode override;
    auto toTupleType(GlobalSymbolTableReference &globalSymbolTable) -> TupleTypeNode override;
    auto toFunctionType(GlobalSymbolTableReference &globalSymbolTable) -> FunctionTypeNode override;
    auto toTypeAlias(GlobalSymbolTableReference &globalSymbolTable) -> TypeAliasNode override;
    auto getCopy() -> TypeNode override;
    auto getSize(GlobalSymbolTableReference &globalSymbolTable, std::set<std::string> &visited) -> std::optional<int> override;
    auto isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool override;

    auto getName() -> std::string &;
};

#endif
