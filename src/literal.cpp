#include "../include/literal.hpp"
#include "../include/logger.hpp"

#include <cstddef>
#include <iostream>

auto Literal::toIntegerLiteral() -> IntegerLiteralNode {
    // std::cout << "Literal::getIntegerLiteral" << std::endl;
    return nullptr;
}

auto Literal::toFloatLiteral() -> FloatLiteralNode {
    // std::cout << "Literal::getFloatLiteral" << std::endl;
    return nullptr;
}

auto Literal::toBooleanLiteral() -> BooleanLiteralNode {
    // std::cout << "Literal::getBooleanLiteral" << std::endl;
    return nullptr;
}

auto Literal::toCharacterLiteral() -> CharacterLiteralNode {
    // std::cout << "Literal::getCharacterLiteral" << std::endl;
    return nullptr;
}

auto Literal::toStringLiteral() -> StringLiteralNode {
    // std::cout << "Literal::getStringLiteral" << std::endl;
    return nullptr;
}

auto IntegerLiteral::toIntegerLiteral() -> IntegerLiteralNode {
    // std::cout << "IntegerLiteral::getIntegerLiteral" << std::endl;
    return std::make_unique<IntegerLiteral>(value, suffix, file, line);
}

auto FloatLiteral::toFloatLiteral() -> FloatLiteralNode {
    // std::cout << "FloatLiteral::getFloatLiteral" << std::endl;
    return std::make_unique<FloatLiteral>(value, suffix, file, line);
}

auto BooleanLiteral::toBooleanLiteral() -> BooleanLiteralNode {
    // std::cout << "BooleanLiteral::getBooleanLiteral" << std::endl;
    return std::make_unique<BooleanLiteral>(value, file, line);
}

auto CharacterLiteral::toCharacterLiteral() -> CharacterLiteralNode {
    // std::cout << "CharacterLiteral::getCharacterLiteral" << std::endl;
    return std::make_unique<CharacterLiteral>(value, file, line);
}

auto StringLiteral::toStringLiteral() -> StringLiteralNode {
    // std::cout << "StringLiteral::getStringLiteral" << std::endl;
    return std::make_unique<StringLiteral>(value, file, line);
}

auto IntegerLiteral::getType(bool useDefault) -> TypeNode {
    // std::cout << "IntegerLiteral::getType" << std::endl;
    if (suffix == "u64") {
        return std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, false, file, 0);
    }
    if (suffix == "u32") {
        return std::make_unique<IntegerType>(IntegerSize::FOUR_BYTE, false, file, 0);
    }
    if (suffix == "u16") {
        return std::make_unique<IntegerType>(IntegerSize::TWO_BYTE, false, file, 0);
    }
    if (suffix == "u8") {
        return std::make_unique<IntegerType>(IntegerSize::ONE_BYTE, false, file, 0);
    }
    if (suffix == "s64") {
        return std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, true, file, 0);
    }
    if (suffix == "s32") {
        return std::make_unique<IntegerType>(IntegerSize::FOUR_BYTE, true, file, 0);
    }
    if (suffix == "s16") {
        return std::make_unique<IntegerType>(IntegerSize::TWO_BYTE, true, file, 0);
    }
    if (suffix == "s8") {
        return std::make_unique<IntegerType>(IntegerSize::ONE_BYTE, true, file, 0);
    }
    if (suffix == "f64") {
        return std::make_unique<FloatType>(FloatSize::EIGHT_BYTE, file, 0);
    }
    if (suffix == "f32") {
        return std::make_unique<FloatType>(FloatSize::FOUR_BYTE, file, 0);
    }
    if (useDefault) {
        return std::make_unique<IntegerType>(IntegerSize::FOUR_BYTE, true, file, 0);
    }
    return nullptr;
}

auto FloatLiteral::getType(bool useDefault) -> TypeNode {
    // std::cout << "FloatLiteral::getType" << std::endl;
    if (suffix == "u64") {
        return std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, false, file, 0);
    }
    if (suffix == "u32") {
        return std::make_unique<IntegerType>(IntegerSize::FOUR_BYTE, false, file, 0);
    }
    if (suffix == "u16") {
        return std::make_unique<IntegerType>(IntegerSize::TWO_BYTE, false, file, 0);
    }
    if (suffix == "u8") {
        return std::make_unique<IntegerType>(IntegerSize::ONE_BYTE, false, file, 0);
    }
    if (suffix == "s64") {
        return std::make_unique<IntegerType>(IntegerSize::EIGHT_BYTE, true, file, 0);
    }
    if (suffix == "s32") {
        return std::make_unique<IntegerType>(IntegerSize::FOUR_BYTE, true, file, 0);
    }
    if (suffix == "s16") {
        return std::make_unique<IntegerType>(IntegerSize::TWO_BYTE, true, file, 0);
    }
    if (suffix == "s8") {
        return std::make_unique<IntegerType>(IntegerSize::ONE_BYTE, true, file, 0);
    }
    if (suffix == "f64") {
        return std::make_unique<FloatType>(FloatSize::EIGHT_BYTE, file, 0);
    }
    if (suffix == "f32") {
        return std::make_unique<FloatType>(FloatSize::FOUR_BYTE, file, 0);
    }
    if (useDefault) {
        return std::make_unique<FloatType>(FloatSize::EIGHT_BYTE, file, 0);
    }
    return nullptr;
}

auto BooleanLiteral::getType(bool /*useDefault*/) -> TypeNode {
    // std::cout << "BooleanLiteral::getType" << std::endl;
    return std::make_unique<BooleanType>(file, 0);
}

auto CharacterLiteral::getType(bool /*useDefault*/) -> TypeNode {
    // std::cout << "CharacterLiteral::getType" << std::endl;
    return std::make_unique<IntegerType>(IntegerSize::ONE_BYTE, false, file, 0);
}

auto StringLiteral::getType(bool /*useDefault*/) -> TypeNode {
    // std::cout << "StringLiteral::getType" << std::endl;
    auto length = value.size() + 1;
    auto elementType = std::make_unique<IntegerType>(IntegerSize::ONE_BYTE, false, file, 0);
    return std::make_unique<ArrayType>(length, std::move(elementType), file, 0);
}

auto IntegerLiteral::setType(GlobalSymbolTableReference &globalSymbolTable, TypeNode &type) -> bool {
    if (!type) {
        return false;
    }
    auto integerType = type->toIntegerType(globalSymbolTable);
    if (suffix.empty() && integerType) {
        switch (integerType->getIntegerSize()) {
        case IntegerSize::ONE_BYTE:
            if (integerType->getSignedness()) {
                suffix = "s8";
            } else {
                suffix = "u8";
            }
            std::cout << "Updated suffix of integer literal with value " + std::to_string(value) + " to " + suffix << std::endl;
            return true;
        case IntegerSize::TWO_BYTE:
            if (integerType->getSignedness()) {
                suffix = "s16";
            } else {
                suffix = "u16";
            }
            std::cout << "Updated suffix of integer literal with value " + std::to_string(value) + " to " + suffix << std::endl;
            return true;
        case IntegerSize::FOUR_BYTE:
            if (integerType->getSignedness()) {
                suffix = "s32";
            } else {
                suffix = "u32";
            }
            std::cout << "Updated suffix of integer literal with value " + std::to_string(value) + " to " + suffix << std::endl;
            return true;
        case IntegerSize::EIGHT_BYTE:
            if (integerType->getSignedness()) {
                suffix = "s64";
            } else {
                suffix = "u64";
            }
            std::cout << "Updated suffix of integer literal with value " + std::to_string(value) + " to " + suffix << std::endl;
            return true;
        }
    }
    auto floatLiteral = type->toFloatType(globalSymbolTable);
    if (suffix.empty() && floatLiteral) {
        switch (floatLiteral->getFloatSize()) {
        case FloatSize::FOUR_BYTE:
            suffix = "f32";
            std::cout << "Updated suffix of integer literal with value " + std::to_string(value) + " to " + suffix << std::endl;
            return true;
        case FloatSize::EIGHT_BYTE:
            suffix = "f64";
            std::cout << "Updated suffix of integer literal with value " + std::to_string(value) + " to " + suffix << std::endl;
            return true;
        }
    }
    return false;
}

auto FloatLiteral::setType(GlobalSymbolTableReference &globalSymbolTable, TypeNode &type) -> bool {
    if (!type) {
        return false;
    }
    auto integerType = type->toIntegerType(globalSymbolTable);
    if (suffix.empty() && integerType) {
        switch (integerType->getIntegerSize()) {
        case IntegerSize::ONE_BYTE:
            if (integerType->getSignedness()) {
                suffix = "s8";
            } else {
                suffix = "u8";
            }
            std::cout << "Updated suffix of float literal with value " + std::to_string(value) + " to " + suffix << std::endl;
            return true;
        case IntegerSize::TWO_BYTE:
            if (integerType->getSignedness()) {
                suffix = "s16";
            } else {
                suffix = "u16";
            }
            std::cout << "Updated suffix of float literal with value " + std::to_string(value) + " to " + suffix << std::endl;
            return true;
        case IntegerSize::FOUR_BYTE:
            if (integerType->getSignedness()) {
                suffix = "s32";
            } else {
                suffix = "u32";
            }
            std::cout << "Updated suffix of float literal with value " + std::to_string(value) + " to " + suffix << std::endl;
            return true;
        case IntegerSize::EIGHT_BYTE:
            if (integerType->getSignedness()) {
                suffix = "s64";
            } else {
                suffix = "u64";
            }
            std::cout << "Updated suffix of float literal with value " + std::to_string(value) + " to " + suffix << std::endl;
            return true;
        }
    }
    auto floatLiteral = type->toFloatType(globalSymbolTable);
    if (suffix.empty() && floatLiteral) {
        switch (floatLiteral->getFloatSize()) {
        case FloatSize::FOUR_BYTE:
            suffix = "f32";
            std::cout << "Updated suffix of float literal with value " + std::to_string(value) + " to " + suffix << std::endl;
            return true;
        case FloatSize::EIGHT_BYTE:
            suffix = "f64";
            std::cout << "Updated suffix of float literal with value " + std::to_string(value) + " to " + suffix << std::endl;
            return true;
        }
    }
    return false;
}

auto BooleanLiteral::setType(GlobalSymbolTableReference & /*globalSymbolTable*/, TypeNode & /*type*/) -> bool {
    return false;
}

auto CharacterLiteral::setType(GlobalSymbolTableReference & /*globalSymbolTable*/, TypeNode & /*type*/) -> bool {
    return false;
}

auto StringLiteral::setType(GlobalSymbolTableReference & /*globalSymbolTable*/, TypeNode & /*type*/) -> bool {
    return false;
}

auto IntegerLiteral::getValue() const -> uint64_t {
    // std::cout << "IntegerLiteral::getValue" << std::endl;
    return value;
}

auto FloatLiteral::getValue() const -> double {
    return value;
}

auto BooleanLiteral::getValue() const -> bool {
    return value;
}

auto CharacterLiteral::getValue() const -> char {
    return value;
}

auto StringLiteral::getValue() const -> std::string {
    return value;
}

auto IntegerLiteral::getSize() const -> int {
    if (suffix == "u64") {
        return 8;
    }
    if (suffix == "u32") {
        return 4;
    }
    if (suffix == "u16") {
        return 2;
    }
    if (suffix == "u8") {
        return 1;
    }
    if (suffix == "s64") {
        return 8;
    }
    if (suffix == "s32") {
        return 4;
    }
    if (suffix == "s16") {
        return 2;
    }
    if (suffix == "s8") {
        return 1;
    }
    return -1;
}

auto FloatLiteral::getSize() const -> int {
    if (suffix == "f64") {
        return 8;
    }
    if (suffix == "f32") {
        return 4;
    }
    return -1;
}

auto BooleanLiteral::getSize() const -> int {
    return 1;
}

auto CharacterLiteral::getSize() const -> int {
    return 1;
}

auto StringLiteral::getSize() const -> int {
    return static_cast<int>(value.size() + 1);
}

auto IntegerLiteral::getSuffix() -> std::string {
    return suffix;
}

auto FloatLiteral::getSuffix() -> std::string {
    return suffix;
}
