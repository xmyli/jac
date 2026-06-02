#include "../include/type.hpp"
#include "../include/logger.hpp"
#include "../include/symbol.hpp"

/****************
 * get_____Type *
 ****************/

auto Type::toVoidType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> VoidTypeNode {
    return nullptr;
}

auto Type::toIntegerType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> IntegerTypeNode {
    return nullptr;
}

auto Type::toFloatType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> FloatTypeNode {
    return nullptr;
}

auto Type::toBooleanType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> BooleanTypeNode {
    return nullptr;
}

auto Type::toPointerType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> PointerTypeNode {
    return nullptr;
}

auto Type::toArrayType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> ArrayTypeNode {
    return nullptr;
}

auto Type::toTupleType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> TupleTypeNode {
    return nullptr;
}

auto Type::toFunctionType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> FunctionTypeNode {
    return nullptr;
}

auto Type::toTypeAlias(GlobalSymbolTableReference & /*globalSymbolTable*/) -> TypeAliasNode {
    return nullptr;
}

auto VoidType::toVoidType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> VoidTypeNode {
    return std::make_unique<VoidType>(file, line);
}

auto IntegerType::toIntegerType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> IntegerTypeNode {
    return std::make_unique<IntegerType>(integerSize, isSigned, file, line);
}

auto FloatType::toFloatType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> FloatTypeNode {
    return std::make_unique<FloatType>(floatSize, file, line);
}

auto BooleanType::toBooleanType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> BooleanTypeNode {
    return std::make_unique<BooleanType>(file, line);
}

auto PointerType::toPointerType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> PointerTypeNode {
    auto pointeeTypeCopy = pointeeType->getCopy();
    return std::make_unique<PointerType>(std::move(pointeeTypeCopy), file, line);
}

auto ArrayType::toArrayType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> ArrayTypeNode {
    auto elementTypeCopy = elementType->getCopy();
    return std::make_unique<ArrayType>(arraySize, std::move(elementTypeCopy), file, line);
}

auto TupleType::toTupleType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> TupleTypeNode {
    std::vector<TypeNode> fieldTypesCopy;
    fieldTypesCopy.reserve(fieldTypes.size());
    for (auto &fieldType : fieldTypes) {
        fieldTypesCopy.emplace_back(fieldType->getCopy());
    }
    return std::make_unique<TupleType>(fieldNames, std::move(fieldTypesCopy), file, line);
}

auto FunctionType::toFunctionType(GlobalSymbolTableReference & /*globalSymbolTable*/) -> FunctionTypeNode {
    auto parameterTypesCopy = parameterTypes->getCopy();
    auto returnTypeCopy = returnType != nullptr ? returnType->getCopy() : nullptr;
    return std::make_unique<FunctionType>(std::move(parameterTypesCopy), std::move(returnTypeCopy), file, line);
}

auto TypeAlias::toVoidType(GlobalSymbolTableReference &globalSymbolTable) -> VoidTypeNode {
    return globalSymbolTable.lock()->searchType(this->name)->toVoidType(globalSymbolTable);
}

auto TypeAlias::toIntegerType(GlobalSymbolTableReference &globalSymbolTable) -> IntegerTypeNode {
    return globalSymbolTable.lock()->searchType(this->name)->toIntegerType(globalSymbolTable);
}

auto TypeAlias::toFloatType(GlobalSymbolTableReference &globalSymbolTable) -> FloatTypeNode {
    return globalSymbolTable.lock()->searchType(this->name)->toFloatType(globalSymbolTable);
}

auto TypeAlias::toBooleanType(GlobalSymbolTableReference &globalSymbolTable) -> BooleanTypeNode {
    return globalSymbolTable.lock()->searchType(this->name)->toBooleanType(globalSymbolTable);
}

auto TypeAlias::toPointerType(GlobalSymbolTableReference &globalSymbolTable) -> PointerTypeNode {
    return globalSymbolTable.lock()->searchType(this->name)->toPointerType(globalSymbolTable);
}

auto TypeAlias::toArrayType(GlobalSymbolTableReference &globalSymbolTable) -> ArrayTypeNode {
    return globalSymbolTable.lock()->searchType(this->name)->toArrayType(globalSymbolTable);
}

auto TypeAlias::toTupleType(GlobalSymbolTableReference &globalSymbolTable) -> TupleTypeNode {
    return globalSymbolTable.lock()->searchType(this->name)->toTupleType(globalSymbolTable);
}

auto TypeAlias::toFunctionType(GlobalSymbolTableReference &globalSymbolTable) -> FunctionTypeNode {
    return globalSymbolTable.lock()->searchType(this->name)->toFunctionType(globalSymbolTable);
}

auto TypeAlias::toTypeAlias(GlobalSymbolTableReference & /*globalSymbolTable*/) -> TypeAliasNode {
    return std::make_unique<TypeAlias>(name, file, line);
}

/*************
 * getCopy *
 *************/

auto TypeList::getCopy() -> TypeListNode {
    // std::cout << "TypeList::getCopy" << std::endl;
    std::vector<TypeNode> typesCopy;
    typesCopy.reserve(types.size());
    for (auto &type : types) {
        typesCopy.emplace_back(type->getCopy());
    }
    return std::make_unique<TypeList>(std::move(typesCopy), file, line);
}

auto VoidType::getCopy() -> TypeNode {
    // std::cout << "VoidType::getCopy" << std::endl;
    std::weak_ptr<GlobalSymbolTable> _globalSymbolTable;
    return toVoidType(_globalSymbolTable);
}

auto IntegerType::getCopy() -> TypeNode {
    // std::cout << "IntegerType::getCopy" << std::endl;
    std::weak_ptr<GlobalSymbolTable> _globalSymbolTable;
    return toIntegerType(_globalSymbolTable);
}

auto FloatType::getCopy() -> TypeNode {
    // std::cout << "FloatType::getCopy" << std::endl;
    std::weak_ptr<GlobalSymbolTable> _globalSymbolTable;
    return toFloatType(_globalSymbolTable);
}

auto BooleanType::getCopy() -> TypeNode {
    // std::cout << "BooleanType::getCopy" << std::endl;
    std::weak_ptr<GlobalSymbolTable> _globalSymbolTable;
    return toBooleanType(_globalSymbolTable);
}

auto PointerType::getCopy() -> TypeNode {
    // std::cout << "PointerType::getCopy" << std::endl;
    std::weak_ptr<GlobalSymbolTable> _globalSymbolTable;
    return toPointerType(_globalSymbolTable);
}

auto ArrayType::getCopy() -> TypeNode {
    // std::cout << "ArrayType::getCopy" << std::endl;
    std::weak_ptr<GlobalSymbolTable> _globalSymbolTable;
    return toArrayType(_globalSymbolTable);
}

auto TupleType::getCopy() -> TypeNode {
    // std::cout << "TupleType::getCopy" << std::endl;
    std::weak_ptr<GlobalSymbolTable> _globalSymbolTable;
    return toTupleType(_globalSymbolTable);
}

auto FunctionType::getCopy() -> TypeNode {
    // std::cout << "FunctionType::getCopy" << std::endl;
    std::weak_ptr<GlobalSymbolTable> _globalSymbolTable;
    return toFunctionType(_globalSymbolTable);
}

auto TypeAlias::getCopy() -> TypeNode {
    // std::cout << "TypeAlias::getCopy" << std::endl;
    std::weak_ptr<GlobalSymbolTable> _globalSymbolTable;
    return toTypeAlias(_globalSymbolTable);
}

/***************
 * getSize *
 ***************/

auto VoidType::getSize(GlobalSymbolTableReference & /*globalSymbolTable*/, std::set<std::string> & /*visited*/) -> std::optional<int> {
    return std::nullopt;
}

auto IntegerType::getSize(GlobalSymbolTableReference & /*globalSymbolTable*/, std::set<std::string> & /*visited*/) -> std::optional<int> {
    // std::cout << "IntegerType::getSize" << std::endl;
    if (dataSize == 0) {
        switch (integerSize) {
        case IntegerSize::ONE_BYTE:
            dataSize = 1;
            break;
        case IntegerSize::TWO_BYTE:
            dataSize = 2;
            break;
        case IntegerSize::FOUR_BYTE:
            dataSize = 4;
            break;
        case IntegerSize::EIGHT_BYTE:
            dataSize = 8;
            break;
        }
    }
    return dataSize;
}

auto FloatType::getSize(GlobalSymbolTableReference & /*globalSymbolTable*/, std::set<std::string> & /*visited*/) -> std::optional<int> {
    // std::cout << "FloatType::getSize" << std::endl;
    if (dataSize == 0) {
        switch (floatSize) {
        case FloatSize::FOUR_BYTE:
            dataSize = 4;
            break;
        case FloatSize::EIGHT_BYTE:
            dataSize = 8;
            break;
        }
    }
    return dataSize;
}

auto BooleanType::getSize(GlobalSymbolTableReference & /*globalSymbolTable*/, std::set<std::string> & /*visited*/) -> std::optional<int> {
    // std::cout << "BooleanType::getSize" << std::endl;
    if (dataSize == 0) {
        dataSize = 1;
    }
    return dataSize;
}

auto PointerType::getSize(GlobalSymbolTableReference & /*globalSymbolTable*/, std::set<std::string> & /*visited*/) -> std::optional<int> {
    // std::cout << "PointerType::getSize" << std::endl;
    if (dataSize == 0) {
        dataSize = 8;
    }
    return dataSize;
}

auto ArrayType::getSize(GlobalSymbolTableReference &globalSymbolTable, std::set<std::string> &visited) -> std::optional<int> {
    // std::cout << "ArrayType::getSize" << std::endl;
    if (dataSize == 0) {
        auto elementSize = elementType->getSize(globalSymbolTable, visited);
        if (!elementSize.has_value()) {
            dataSize = 0;
            Logger::get().raiseUndefinedTypeSizeError(file, line, *this, false, false);
            return std::nullopt;
        }
        dataSize = arraySize * elementSize.value();
    }
    return dataSize;
}

auto TupleType::getSize(GlobalSymbolTableReference &globalSymbolTable, std::set<std::string> &visited) -> std::optional<int> {
    // std::cout << "TupleType::getSize" << std::endl;
    if (dataSize == 0) {
        for (auto &fieldType : fieldTypes) {
            auto fieldSize = fieldType->getSize(globalSymbolTable, visited);
            if (!fieldSize.has_value()) {
                dataSize = 0;
                Logger::get().raiseUndefinedTypeSizeError(file, line, *this, false, false);
                return std::nullopt;
            }
            dataSize += fieldSize.value();
        }
    }
    return dataSize;
}

auto FunctionType::getSize(GlobalSymbolTableReference & /*globalSymbolTable*/, std::set<std::string> & /*visited*/) -> std::optional<int> {
    // std::cout << "FunctionType::getSize" << std::endl;
    if (dataSize == 0) {
        dataSize = 8;
    }
    return dataSize;
}

auto TypeAlias::getSize(GlobalSymbolTableReference &globalSymbolTable, std::set<std::string> &visited) -> std::optional<int> {
    // std::cout << "TypeAlias::getSize" << std::endl;
    if (visited.count(name) != 0) {
        dataSize = 0;
        Logger::get().raiseUndefinedTypeSizeError(file, line, *this, true, false);
        return std::nullopt;
    }
    if (dataSize == 0) {
        if (!globalSymbolTable.lock()->searchType(name)) {
            Logger::get().raiseUndeclaredTypeNameError(file, line, name, false);
            return std::nullopt;
        }
        visited.insert(name);
        auto aliasTypeSize = globalSymbolTable.lock()->searchType(name)->getSize(globalSymbolTable, visited);
        visited.erase(name);
        if (!aliasTypeSize) {
            dataSize = 0;
            Logger::get().raiseUndefinedTypeSizeError(file, line, *this, false, false);
            return std::nullopt;
        }
        dataSize = aliasTypeSize.value();
    }
    return dataSize;
}

/****************
 * isEquivalent *
 ****************/

auto TypeList::isEquivalent(TypeListNode &typeListNode, GlobalSymbolTableReference &globalSymbolTable) -> bool {
    std::vector<std::string> visited1;
    std::vector<std::string> visited2;
    return isEquivalent(typeListNode, globalSymbolTable, visited1, visited2);
}

auto TypeList::isEquivalent(TypeListNode &typeListNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool {
    if (types.size() != typeListNode->types.size()) {
        return false;
    }
    for (size_t i = 0; i < types.size(); i++) {
        if (!types[i]->isEquivalent(typeListNode->types[i], globalSymbolTable, visited1, visited2)) {
            return false;
        }
    }
    return true;
}

auto Type::isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable) -> bool {
    std::vector<std::string> visited1;
    std::vector<std::string> visited2;
    return isEquivalent(typeNode, globalSymbolTable, visited1, visited2);
}

auto VoidType::isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool {
    // std::cout << "VoidType::isEquivalent" << std::endl;
    auto aliasTypeNode = typeNode->toTypeAlias(globalSymbolTable);
    if (aliasTypeNode) {
        auto underlyingTypeNode = globalSymbolTable.lock()->searchType(aliasTypeNode->getName());
        if (!underlyingTypeNode) {
            return false;
        }
        visited2.emplace_back(aliasTypeNode->getName());
        auto result = isEquivalent(underlyingTypeNode, globalSymbolTable, visited1, visited2);
        visited2.pop_back();
        return result;
    }

    auto getCopy = typeNode->toVoidType(globalSymbolTable);
    return static_cast<bool>(getCopy);
}

auto IntegerType::isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool {
    // std::cout << "IntegerType::isEquivalent" << std::endl;
    auto aliasTypeNode = typeNode->toTypeAlias(globalSymbolTable);
    if (aliasTypeNode) {
        auto underlyingTypeNode = globalSymbolTable.lock()->searchType(aliasTypeNode->getName());
        if (!underlyingTypeNode) {
            return false;
        }
        visited2.emplace_back(aliasTypeNode->getName());
        auto result = isEquivalent(underlyingTypeNode, globalSymbolTable, visited1, visited2);
        visited2.pop_back();
        return result;
    }

    auto getCopy = typeNode->toIntegerType(globalSymbolTable);
    if (!getCopy) {
        return false;
    }
    if (integerSize != getCopy->integerSize) {
        return false;
    }
    if (isSigned != getCopy->isSigned) {
        return false;
    }
    return true;
}

auto FloatType::isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool {
    // std::cout << "FloatType::isEquivalent" << std::endl;
    auto aliasTypeNode = typeNode->toTypeAlias(globalSymbolTable);
    if (aliasTypeNode) {
        auto underlyingTypeNode = globalSymbolTable.lock()->searchType(aliasTypeNode->getName());
        if (!underlyingTypeNode) {
            return false;
        }
        visited2.emplace_back(aliasTypeNode->getName());
        auto result = isEquivalent(underlyingTypeNode, globalSymbolTable, visited1, visited2);
        visited2.pop_back();
        return result;
    }

    auto getCopy = typeNode->toFloatType(globalSymbolTable);
    if (!getCopy) {
        return false;
    }
    if (floatSize != getCopy->floatSize) {
        return false;
    }
    return true;
}

auto BooleanType::isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool {
    // std::cout << "BooleanType::isEquivalent" << std::endl;
    auto aliasTypeNode = typeNode->toTypeAlias(globalSymbolTable);
    if (aliasTypeNode) {
        auto underlyingTypeNode = globalSymbolTable.lock()->searchType(aliasTypeNode->getName());
        if (!underlyingTypeNode) {
            return false;
        }
        visited2.emplace_back(aliasTypeNode->getName());
        auto result = isEquivalent(underlyingTypeNode, globalSymbolTable, visited1, visited2);
        visited2.pop_back();
        return result;
    }

    auto getCopy = typeNode->toBooleanType(globalSymbolTable);
    return static_cast<bool>(getCopy);
}

auto PointerType::isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool {
    // std::cout << "PointerType::isEquivalent" << std::endl;
    auto aliasTypeNode = typeNode->toTypeAlias(globalSymbolTable);
    if (aliasTypeNode) {
        auto underlyingTypeNode = globalSymbolTable.lock()->searchType(aliasTypeNode->getName());
        if (!underlyingTypeNode) {
            return false;
        }
        visited2.emplace_back(aliasTypeNode->getName());
        auto result = isEquivalent(underlyingTypeNode, globalSymbolTable, visited1, visited2);
        visited2.pop_back();
        return result;
    }

    auto getCopy = typeNode->toPointerType(globalSymbolTable);
    if (!getCopy) {
        return false;
    }
    visited1.emplace_back("");
    visited2.emplace_back("");
    if (!pointeeType->isEquivalent(getCopy->pointeeType, globalSymbolTable, visited1, visited2)) {
        visited1.pop_back();
        visited2.pop_back();
        return false;
    }
    visited1.pop_back();
    visited2.pop_back();
    return true;
}

auto ArrayType::isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool {
    // std::cout << "ArrayType::isEquivalent" << std::endl;
    auto aliasTypeNode = typeNode->toTypeAlias(globalSymbolTable);
    if (aliasTypeNode) {
        auto underlyingTypeNode = globalSymbolTable.lock()->searchType(aliasTypeNode->getName());
        if (!underlyingTypeNode) {
            return false;
        }
        visited2.emplace_back(aliasTypeNode->getName());
        auto result = isEquivalent(underlyingTypeNode, globalSymbolTable, visited1, visited2);
        visited2.pop_back();
        return result;
    }

    auto getCopy = typeNode->toArrayType(globalSymbolTable);
    if (!getCopy) {
        return false;
    }
    if (arraySize != getCopy->arraySize) {
        return false;
    }
    visited1.emplace_back("");
    visited2.emplace_back("");
    if (!elementType->isEquivalent(getCopy->elementType, globalSymbolTable, visited1, visited2)) {
        visited1.pop_back();
        visited2.pop_back();
        return false;
    }
    visited1.pop_back();
    visited2.pop_back();
    return true;
}

auto TupleType::isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool {
    // std::cout << "TupleType::isEquivalent" << std::endl;
    auto aliasTypeNode = typeNode->toTypeAlias(globalSymbolTable);
    if (aliasTypeNode) {
        auto underlyingTypeNode = globalSymbolTable.lock()->searchType(aliasTypeNode->getName());
        if (!underlyingTypeNode) {
            return false;
        }
        visited2.emplace_back(aliasTypeNode->getName());
        auto result = isEquivalent(underlyingTypeNode, globalSymbolTable, visited1, visited2);
        visited2.pop_back();
        return result;
    }

    auto copy = typeNode->toTupleType(globalSymbolTable);
    if (!copy) {
        return false;
    }
    auto fieldNamesCopy = copy->fieldNames;
    auto fieldTypesCopy = std::move(copy->fieldTypes);
    if (fieldNames.has_value()) {
        if (!fieldNamesCopy.has_value()) {
            return false;
        }
        if (fieldNames->size() != fieldNamesCopy->size()) {
            return false;
        }
        for (auto &[fieldName, _] : *fieldNames) {
            if (fieldNamesCopy->count(fieldName) == 0 || (*fieldNames)[fieldName] != (*fieldNamesCopy)[fieldName]) {
                return false;
            }
        }
    }
    if (fieldTypes.size() > fieldTypesCopy.size()) {
        return false;
    }
    visited1.emplace_back("");
    visited2.emplace_back("");
    for (size_t i = 0; i < fieldTypes.size(); i++) {
        if (!fieldTypes[i]->isEquivalent(fieldTypesCopy[i], globalSymbolTable, visited1, visited2)) {
            visited1.pop_back();
            visited2.pop_back();
            return false;
        }
    }
    visited1.pop_back();
    visited2.pop_back();
    return true;
}

auto FunctionType::isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool {
    // std::cout << "FunctionType::isEquivalent" << std::endl;
    auto aliasTypeNode = typeNode->toTypeAlias(globalSymbolTable);
    if (aliasTypeNode) {
        auto underlyingTypeNode = globalSymbolTable.lock()->searchType(aliasTypeNode->getName());
        if (!underlyingTypeNode) {
            return false;
        }
        visited2.emplace_back(aliasTypeNode->getName());
        auto result = isEquivalent(underlyingTypeNode, globalSymbolTable, visited1, visited2);
        visited2.pop_back();
        return result;
    }

    auto copy = typeNode->toFunctionType(globalSymbolTable);
    if (!copy) {
        return false;
    }
    if (!parameterTypes->isEquivalent(copy->parameterTypes, globalSymbolTable, visited1, visited2)) {
        return false;
    }
    if (!returnType->isEquivalent(copy->returnType, globalSymbolTable, visited1, visited2)) {
        return false;
    }
    return true;
}

auto TypeAlias::isEquivalent(TypeNode &typeNode, GlobalSymbolTableReference &globalSymbolTable, std::vector<std::string> &visited1, std::vector<std::string> &visited2) -> bool {
    // std::cout << "TypeAlias::isEquivalent" << std::endl;
    if (globalSymbolTable.lock()->isNominalType(name)) {
        auto aliasTypeNode = typeNode->toTypeAlias(globalSymbolTable);
        if (!aliasTypeNode) {
            return false;
        }
        if (!globalSymbolTable.lock()->isNominalType(aliasTypeNode->getName())) {
            return false;
        }
        if (name != aliasTypeNode->getName()) {
            return false;
        }
        return true;
    }

    // check if there is recursion
    size_t index1 = SIZE_MAX;
    for (int i = static_cast<int>(visited1.size()) - 1; i >= 0; i--) {
        if (name == visited1[i]) {
            index1 = i;
            break;
        }
    }
    // yes, there is a recursion
    if (index1 != SIZE_MAX) {
        auto aliasTypeNode = typeNode->toTypeAlias(globalSymbolTable);
        if (!aliasTypeNode) {
            return false;
        }
        if (name == aliasTypeNode->getName()) {
            return true;
        }
        size_t index2 = SIZE_MAX;
        for (int i = static_cast<int>(visited2.size()) - 1; i >= 0; i--) {
            if (aliasTypeNode->getName() == visited2[i]) {
                index2 = i;
                break;
            }
        }
        if (index2 == SIZE_MAX) {
            return false;
        }
        // yes, visited2 is also recursive
        std::vector<std::string> recursion1;
        for (size_t i = index1 + 1; i < visited1.size(); i++) {
            if (visited1[i].empty()) {
                recursion1.emplace_back(visited1[i]);
            }
        }
        std::vector<std::string> recursion2;
        for (size_t i = index2 + 1; i < visited2.size(); i++) {
            if (visited2[i].empty()) {
                recursion2.emplace_back(visited2[i]);
            }
        }
        return recursion1.size() == recursion2.size();
    }

    auto type = globalSymbolTable.lock()->searchType(name);
    visited1.emplace_back(name);
    auto result = type->isEquivalent(typeNode, globalSymbolTable, visited1, visited2);
    visited1.pop_back();
    return result;
}

/**********************************
 * DERIVED CLASS SPECIFIC METHODS *
 **********************************/

auto TypeList::getTypes() -> std::vector<TypeNode> & {
    return types;
}

auto IntegerType::getIntegerSize() const -> IntegerSize {
    // std::cout << "IntegerType::getIntegerSize" << std::endl;
    return integerSize;
}

auto IntegerType::getSignedness() const -> bool {
    // std::cout << "IntegerType::getSignedness" << std::endl;
    return isSigned;
}

auto FloatType::getFloatSize() -> FloatSize {
    // std::cout << "FloatType::getFloatSize" << std::endl;
    return floatSize;
}

auto PointerType::getPointeeType() -> TypeNode {
    // std::cout << "PointerType::getPointeeType" << std::endl;
    return pointeeType->getCopy();
}

auto ArrayType::getElementType() -> TypeNode {
    // std::cout << "ArrayType::getElementType" << std::endl;
    return elementType->getCopy();
}

auto TupleType::getFieldsCount() -> size_t {
    return fieldTypes.size();
}

auto TupleType::getFieldType(std::string &fieldName) -> TypeNode {
    // std::cout << "TupleType::getFieldType" << std::endl;
    if (fieldNames.has_value() && fieldNames.value().count(fieldName) != 0) {
        return fieldTypes[fieldNames.value()[fieldName]]->getCopy();
    }
    return nullptr;
}

auto TupleType::getFieldType(size_t fieldIndex) -> TypeNode {
    // std::cout << "TupleType::getFieldType" << std::endl;
    if (fieldIndex >= 0 && fieldIndex < fieldTypes.size()) {
        return fieldTypes[fieldIndex]->getCopy();
    }
    return nullptr;
}

auto TupleType::getFieldOffset(GlobalSymbolTableReference &globalSymbolTable, std::string &fieldName) -> std::optional<int> {
    // std::cout << "TupleType::getFieldOffset" << std::endl;
    if (fieldNames.has_value() && fieldNames.value().count(fieldName) != 0) {
        auto fieldIndex = fieldNames.value()[fieldName];
        return getFieldOffset(globalSymbolTable, fieldIndex);
    }
    return std::nullopt;
}

auto TupleType::getFieldOffset(GlobalSymbolTableReference &globalSymbolTable, size_t fieldIndex) -> std::optional<int> {
    // std::cout << "TupleType::getFieldOffset" << std::endl;
    if (fieldIndex >= 0 && fieldIndex < fieldTypes.size()) {
        int size = 0;
        for (size_t i = 0; i < fieldIndex; i++) {
            std::set<std::string> visited;
            auto fieldSize = fieldTypes[i]->getSize(globalSymbolTable, visited);
            if (!fieldSize.has_value()) {
                return std::nullopt;
            }
            size += fieldSize.value();
        }
        return size;
    }
    return std::nullopt;
}

auto FunctionType::getParameterTypes() -> TypeListNode {
    // std::cout << "FunctionType::getParameterTypes" << std::endl;
    return parameterTypes->getCopy();
}

auto FunctionType::getReturnType() -> TypeNode {
    // std::cout << "FunctionType::getReturnType" << std::endl;
    if (!returnType) {
        return nullptr;
    }
    return returnType->getCopy();
}

auto TypeAlias::getName() -> std::string & {
    return name;
}
