#include "../include/declaration.hpp"
#include "../include/expression.hpp"
#include "../include/statement.hpp"
#include "../include/unique.hpp"

auto getNewUniqueLabelName(const std::string &prefix) -> std::string {
    return prefix + "_" + std::to_string(UniqueNumberGenerator::getInstance().getUniqueNumber(prefix));
}

auto getRegisterType(GlobalSymbolTableReference &globalSymbolTable, TypeNode &type) -> RegisterType {
    if (!type) {
        exit(EXIT_FAILURE); // NOLINT
    }
    if (type->toIntegerType(globalSymbolTable)) {
        switch (type->toIntegerType(globalSymbolTable)->getIntegerSize()) {
        case IntegerSize::ONE_BYTE:
            return RegisterType::Integer8;
        case IntegerSize::TWO_BYTE:
            return RegisterType::Integer16;
        case IntegerSize::FOUR_BYTE:
            return RegisterType::Integer32;
        case IntegerSize::EIGHT_BYTE:
            return RegisterType::Integer64;
        }
    } else if (type->toFloatType(globalSymbolTable)) {
        switch (type->toFloatType(globalSymbolTable)->getFloatSize()) {
        case FloatSize::FOUR_BYTE:
            return RegisterType::Float32;
        case FloatSize::EIGHT_BYTE:
            return RegisterType::Float64;
        }
    } else if (type->toBooleanType(globalSymbolTable)) {
        return RegisterType::Integer8;
    } else if (type->toPointerType(globalSymbolTable)) {
        return RegisterType::Integer64;
    } else if (
        type->toArrayType(globalSymbolTable) ||
        type->toTupleType(globalSymbolTable) ||
        type->toFunctionType(globalSymbolTable)) {
        return RegisterType::Reference;
    } else {
        exit(EXIT_FAILURE); // NOLINT
    }
}

auto getIdentifierReferenceRegister(IdentifierNode &identifier) -> Register {
    return Register{"%" + identifier->getScopedName(), RegisterType::Reference};
}

auto getNewRegister(GlobalSymbolTableReference &globalSymbolTable, TypeNode &type) -> Register {
    return Register{"%" + std::to_string(UniqueNumberGenerator::getInstance().getUniqueNumber("temporary")), getRegisterType(globalSymbolTable, type)};
}

auto getNewRegister(RegisterType type) -> Register {
    return Register{"%" + std::to_string(UniqueNumberGenerator::getInstance().getUniqueNumber("temporary")), type};
}

void copyData(std::vector<Instruction> &instructions, Register sourcePointer, int size, Register targetPointer) {
    int offset = 0;
    while (offset < size) {
        auto fromPointer = getNewRegister(RegisterType::Reference);
        auto toPointer = getNewRegister(RegisterType::Reference);
        instructions.emplace_back(AdditionInstruction{sourcePointer, static_cast<uint64_t>(offset), fromPointer});
        instructions.emplace_back(AdditionInstruction{targetPointer, static_cast<uint64_t>(offset), toPointer});
        if (size - offset >= 8) { // NOLINT
            auto temporaryRegister = getNewRegister(RegisterType::Integer64);
            instructions.emplace_back(LoadInstruction{fromPointer, temporaryRegister});
            instructions.emplace_back(StoreInstruction{temporaryRegister, toPointer});
            offset += 8; // NOLINT
        } else if (size - offset >= 4) {
            auto temporaryRegister = getNewRegister(RegisterType::Integer32);
            instructions.emplace_back(LoadInstruction{fromPointer, temporaryRegister});
            instructions.emplace_back(StoreInstruction{temporaryRegister, toPointer});
            offset += 4;
        } else if (size - offset >= 2) {
            auto temporaryRegister = getNewRegister(RegisterType::Integer16);
            instructions.emplace_back(LoadInstruction{fromPointer, temporaryRegister});
            instructions.emplace_back(StoreInstruction{temporaryRegister, toPointer});
            offset += 2;
        } else if (size - offset >= 1) {
            auto temporaryRegister = getNewRegister(RegisterType::Integer8);
            instructions.emplace_back(LoadInstruction{fromPointer, temporaryRegister});
            instructions.emplace_back(StoreInstruction{temporaryRegister, toPointer});
            offset += 1;
        } else {
            exit(EXIT_FAILURE); // NOLINT
        }
    }
}

void removeUnreachableCode(std::vector<Instruction> &instructions) {
    bool terminated = false;
    std::vector<Instruction> instructions_;
    for (auto &instruction : instructions) {
        if (std::holds_alternative<Label>(instruction)) {
            terminated = false;
            instructions_.emplace_back(std::move(instruction));
        } else if (std::holds_alternative<UnconditionalBranch>(instruction) ||
                   std::holds_alternative<ConditionalBranch>(instruction) ||
                   std::holds_alternative<ReturnTerminator>(instruction)) {
            if (!terminated) {
                terminated = true;
                instructions_.emplace_back(std::move(instruction));
            }
        } else {
            if (!terminated) {
                instructions_.emplace_back(std::move(instruction));
            }
        }
    }
    instructions = std::move(instructions_);
}

void removeDuplicatedLabels(std::vector<Instruction> &instructions) {
    if (instructions.size() < 2) {
        exit(EXIT_FAILURE); // NOLINT
    }
    std::vector<Instruction> instructions_;
    std::vector<std::pair<std::string, std::string>> mergedLabels;
    size_t first = 0;
    size_t second = 1;
    while (second < instructions.size()) {
        if (std::holds_alternative<Label>(instructions[first]) && std::holds_alternative<Label>(instructions[second])) {
            mergedLabels.emplace_back(std::get<Label>(instructions[first]).name, std::get<Label>(instructions[second]).name);
        } else {
            instructions_.emplace_back(std::move(instructions[first]));
        }
        first += 1;
        second += 1;
    }
    instructions_.emplace_back(std::move(instructions[first]));
    instructions = std::move(instructions_);
    for (auto &[oldLabel, newLabel] : mergedLabels) {
        for (auto &instruction : instructions) {
            if (std::holds_alternative<UnconditionalBranch>(instruction)) {
                if (std::get<UnconditionalBranch>(instruction).label == oldLabel) {
                    std::get<UnconditionalBranch>(instruction).label = newLabel;
                }
            }
            if (std::holds_alternative<ConditionalBranch>(instruction)) {
                if (std::get<ConditionalBranch>(instruction).isNotZeroLabel == oldLabel) {
                    std::get<ConditionalBranch>(instruction).isNotZeroLabel = newLabel;
                }
                if (std::get<ConditionalBranch>(instruction).isZeroLabel == oldLabel) {
                    std::get<ConditionalBranch>(instruction).isZeroLabel = newLabel;
                }
            }
        }
    }
}

void removeTrailingLabels(std::vector<Instruction> &instructions) {
    if (std::holds_alternative<Label>(instructions.back())) {
        auto name = std::get<Label>(instructions.back()).name;
        for (auto &instruction : instructions) {
            if (std::holds_alternative<UnconditionalBranch>(instruction)) {
                if (std::get<UnconditionalBranch>(instruction).label == name) {
                    exit(EXIT_FAILURE); // NOLINT
                }
            }
            if (std::holds_alternative<ConditionalBranch>(instruction)) {
                if (std::get<ConditionalBranch>(instruction).isNotZeroLabel == name) {
                    exit(EXIT_FAILURE); // NOLINT
                }
                if (std::get<ConditionalBranch>(instruction).isZeroLabel == name) {
                    exit(EXIT_FAILURE); // NOLINT
                }
            }
        }
        instructions.pop_back();
    }
}

auto buildBasicBlocks(std::vector<Instruction> &instructions) -> std::pair<std::vector<std::string>, std::map<std::string, BasicBlock>> {
    std::vector<std::string> labels;
    std::map<std::string, BasicBlock> basicBlocks;
    std::string label;
    std::vector<Instruction> commands;
    for (auto &instruction : instructions) {
        if (std::holds_alternative<Label>(instruction)) {
            if (!label.empty()) {
                auto newBasicBlock = BasicBlock{
                    label,
                    std::move(commands),
                    UnconditionalBranch{std::get<Label>(instruction).name}};
                if (basicBlocks.count(label) != 0) {
                    exit(EXIT_FAILURE); // NOLINT
                }
                labels.emplace_back(label);
                basicBlocks.emplace(label, std::move(newBasicBlock));
                commands = std::vector<Instruction>{};
            }
            label = std::get<Label>(instruction).name;
        } else if (
            std::holds_alternative<UnconditionalBranch>(instruction) ||
            std::holds_alternative<ConditionalBranch>(instruction) ||
            std::holds_alternative<ReturnTerminator>(instruction)) {
            if (!label.empty()) {
                auto newBasicBlock = BasicBlock{
                    label,
                    std::move(commands),
                    std::move(instruction)};
                if (basicBlocks.count(label) != 0) {
                    exit(EXIT_FAILURE); // NOLINT
                }
                labels.emplace_back(label);
                basicBlocks.emplace(label, std::move(newBasicBlock));
                commands = std::vector<Instruction>{};
                label = "";
            } else {
                exit(EXIT_FAILURE); // NOLINT
            }
        } else {
            if (label.empty()) {
                exit(EXIT_FAILURE); // NOLINT
            } else {
                commands.emplace_back(std::move(instruction));
            }
        }
    }
    if (!label.empty() || !commands.empty()) {
        exit(EXIT_FAILURE); // NOLINT
    }
    return {labels, basicBlocks};
}

auto FunctionDeclaration::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> Function {
    // std::cout << "FunctionDeclaration::generateIntermediateRepresentation" << std::endl;
    std::vector<int> parameterSizes;
    auto parameterTypes = std::move(parameters->getTypes()->getTypes());
    for (auto &type : parameterTypes) {
        std::set<std::string> visited;
        parameterSizes.emplace_back(type->getSize(globalSymbolTable, visited).value());
    }
    std::vector<Instruction> instructions;
    instructions.emplace_back(Label{"_entry"});
    auto bodyStatementInstructions = statements->generateIntermediateRepresentation(globalSymbolTable);
    for (auto &instruction : bodyStatementInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    if (type->toVoidType(globalSymbolTable) && !std::holds_alternative<ReturnTerminator>(instructions.back())) {
        instructions.emplace_back(ReturnTerminator{std::nullopt});
    }
    removeUnreachableCode(instructions);
    removeDuplicatedLabels(instructions);
    removeTrailingLabels(instructions);
    std::vector<Register> parameterRegisters;
    for (auto &parameter : parameters->getParameters()) {
        parameterRegisters.emplace_back(getIdentifierReferenceRegister(parameter->getIdentifier()));
    }
    auto [labels, basicBlocks] = buildBasicBlocks(instructions);
    if (type->toVoidType(globalSymbolTable)) {
        return {identifier->getName(), std::move(parameterRegisters), RegisterType::Void, std::move(labels), std::move(basicBlocks)};
    }
    auto returnType = getNewRegister(globalSymbolTable, type).type;
    return {identifier->getName(), std::move(parameterRegisters), returnType, std::move(labels), std::move(basicBlocks)};
}

auto StatementList::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> {
    // std::cout << "StatementList::generateIntermediateRepresentation" << std::endl;
    std::vector<Instruction> instructions;
    instructions.reserve(statements.size());
    for (auto &statement : statements) {
        auto statementInstructions = statement->generateIntermediateRepresentation(globalSymbolTable);
        for (auto &instruction : statementInstructions) {
            instructions.emplace_back(std::move(instruction));
        }
    }
    return instructions;
}

auto BlockStatement::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> {
    // std::cout << "BlockStatement::generateIntermediateRepresentation" << std::endl;
    return statements->generateIntermediateRepresentation(globalSymbolTable);
}

auto IfStatement::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> {
    // std::cout << "IfStatement::generateIntermediateRepresentation" << std::endl;
    auto [conditionExpressionInstructions, conditionExpressionResult] = conditionExpression->generateIntermediateRepresentation(globalSymbolTable, false);
    std::vector<Instruction> instructions;
    for (auto &instruction : conditionExpressionInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    auto thenLabelName = getNewUniqueLabelName("conditional_then");
    auto endLabelName = getNewUniqueLabelName("conditional_end");
    if (elseStatement.has_value()) {
        auto elseLabelName = getNewUniqueLabelName("conditional_else");
        instructions.emplace_back(ConditionalBranch{conditionExpressionResult, thenLabelName, elseLabelName});
        instructions.emplace_back(Label{thenLabelName});
        auto thenStatementInstructions = thenStatement->generateIntermediateRepresentation(globalSymbolTable);
        for (auto &instruction : thenStatementInstructions) {
            instructions.emplace_back(std::move(instruction));
        }
        instructions.emplace_back(UnconditionalBranch{endLabelName});
        instructions.emplace_back(Label{elseLabelName});
        auto elseStatementInstructions = elseStatement.value()->generateIntermediateRepresentation(globalSymbolTable);
        for (auto &instruction : elseStatementInstructions) {
            instructions.emplace_back(std::move(instruction));
        }
    } else {
        instructions.emplace_back(ConditionalBranch{conditionExpressionResult, thenLabelName, endLabelName});
        instructions.emplace_back(Label{thenLabelName});
        auto thenStatementInstructions = thenStatement->generateIntermediateRepresentation(globalSymbolTable);
        for (auto &instruction : thenStatementInstructions) {
            instructions.emplace_back(std::move(instruction));
        }
    }
    instructions.emplace_back(Label{endLabelName});
    return instructions;
}

auto WhileStatement::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> {
    // std::cout << "WhileStatement::generateIntermediateRepresentation" << std::endl;
    auto [conditionExpressionInstructions, conditionExpressionResult] = conditionExpression->generateIntermediateRepresentation(globalSymbolTable, false);
    auto bodyStatementInstructions = bodyStatement->generateIntermediateRepresentation(globalSymbolTable);
    auto loopLabelName = getNewUniqueLabelName("loop_start");
    auto bodyLabelName = getNewUniqueLabelName("loop_body");
    auto endLabelName = getNewUniqueLabelName("loop_end");
    std::vector<Instruction> instructions;
    instructions.emplace_back(Label{loopLabelName});
    for (auto &instruction : conditionExpressionInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(ConditionalBranch{conditionExpressionResult, bodyLabelName, endLabelName});
    instructions.emplace_back(Label{bodyLabelName});
    for (auto &instruction : bodyStatementInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(UnconditionalBranch{loopLabelName});
    instructions.emplace_back(Label{endLabelName});
    return instructions;
}

auto ForStatement::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> {
    // std::cout << "ForStatement::generateIntermediateRepresentation" << std::endl;
    auto bodyStatementInstructions = bodyStatement->generateIntermediateRepresentation(globalSymbolTable);
    auto loopLabelName = getNewUniqueLabelName("loop_start");
    auto bodyLabelName = getNewUniqueLabelName("loop_body");
    auto endLabelName = getNewUniqueLabelName("loop_end");
    std::vector<Instruction> instructions;
    if (initializationExpression.has_value()) {
        auto [initializationExpressionInstructions, initializationExpressionResult] = initializationExpression.value()->generateIntermediateRepresentation(globalSymbolTable, false);
        for (auto &instruction : initializationExpressionInstructions) {
            instructions.emplace_back(std::move(instruction));
        }
    }
    instructions.emplace_back(Label{loopLabelName});
    if (conditionExpression.has_value()) {
        auto [conditionExpressionInstructions, conditionExpressionResult] = conditionExpression.value()->generateIntermediateRepresentation(globalSymbolTable, false);
        for (auto &instruction : conditionExpressionInstructions) {
            instructions.emplace_back(std::move(instruction));
        }
        instructions.emplace_back(ConditionalBranch{conditionExpressionResult, bodyLabelName, endLabelName});
    }
    instructions.emplace_back(Label{bodyLabelName});
    for (auto &instruction : bodyStatementInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    if (updateExpression.has_value()) {
        auto [updateExpressionInstructions, updateExpressionResult] = updateExpression.value()->generateIntermediateRepresentation(globalSymbolTable, false);
        for (auto &instruction : updateExpressionInstructions) {
            instructions.emplace_back(std::move(instruction));
        }
    }
    instructions.emplace_back(UnconditionalBranch{loopLabelName});
    instructions.emplace_back(Label{endLabelName});
    return instructions;
}

auto ReturnStatement::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> {
    // std::cout << "ReturnStatement::generateIntermediateRepresentation" << std::endl;
    std::vector<Instruction> instructions;
    if (resultExpression.has_value()) {
        auto [expressionInstructions, expressionResult] = resultExpression.value()->generateIntermediateRepresentation(globalSymbolTable, false);
        for (auto &instruction : expressionInstructions) {
            instructions.emplace_back(std::move(instruction));
        }
        instructions.emplace_back(ReturnTerminator{expressionResult});
    } else {
        instructions.emplace_back(ReturnTerminator{std::nullopt});
    }
    return instructions;
}

auto LetStatement::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> {
    // std::cout << "LetStatement::generateIntermediateRepresentation" << std::endl;
    if (std::holds_alternative<std::vector<IdentifierNode>>(identifiers)) {
        auto &names = std::get<std::vector<IdentifierNode>>(identifiers);
        auto tupleType = type->toTupleType(globalSymbolTable);
        if (names.size() != tupleType->getFieldsCount()) {
            // std::cout << "generateIntermediateRepresentation error 5" << std::endl;
            exit(EXIT_FAILURE); // NOLINT
        }
        std::vector<Instruction> instructions;
        for (size_t i = 0; i < names.size(); i++) {
            std::set<std::string> visited;
            auto size = tupleType->getFieldType(i)->getSize(globalSymbolTable, visited).value();
            auto variablePointer = getIdentifierReferenceRegister(names[i]);
            instructions.emplace_back(AllocationInstruction{static_cast<size_t>(size), variablePointer});
        }
        if (expression != nullptr) {
            auto [expressionInstructions, expressionResult] = expression->generateIntermediateRepresentation(globalSymbolTable, true);
            for (auto &instruction : expressionInstructions) {
                instructions.emplace_back(std::move(instruction));
            }
            for (size_t i = 0; i < names.size(); i++) {
                std::set<std::string> visited;
                auto sourcePointer = getNewRegister(RegisterType::Reference);
                auto targetPointer = getIdentifierReferenceRegister(names[i]);
                auto fieldOffset = tupleType->getFieldOffset(globalSymbolTable, i).value();
                auto fieldSize = tupleType->getFieldType(i)->getSize(globalSymbolTable, visited).value();
                instructions.emplace_back(AdditionInstruction{expressionResult, static_cast<uint64_t>(fieldOffset), sourcePointer});
                copyData(instructions, sourcePointer, fieldSize, targetPointer);
            }
        }
        return instructions;
    }
    if (std::holds_alternative<IdentifierNode>(identifiers)) {
        std::vector<Instruction> instructions;
        std::set<std::string> visited;
        auto variableSize = type->getSize(globalSymbolTable, visited).value();
        auto variablePointer = getIdentifierReferenceRegister(std::get<IdentifierNode>(identifiers));
        instructions.emplace_back(AllocationInstruction{static_cast<size_t>(variableSize), variablePointer});
        if (expression != nullptr) {
            auto [expressionInstructions, expressionResult] = expression->generateIntermediateRepresentation(globalSymbolTable, true);
            for (auto &instruction : expressionInstructions) {
                instructions.emplace_back(std::move(instruction));
            }
            if (expressionResult.type == RegisterType::Reference) {
                copyData(instructions, expressionResult, variableSize, variablePointer);
            } else {
                instructions.emplace_back(StoreInstruction{expressionResult, variablePointer});
            }
        }
        return instructions;
    }
    // std::cout << "generateIntermediateRepresentation error 6" << std::endl;
    exit(EXIT_FAILURE); // NOLINT
    return {};
}

auto ExpressionStatement::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable) -> std::vector<Instruction> {
    // std::cout << "ExpressionStatement::generateIntermediateRepresentation" << std::endl;
    auto [expressionInstructions, expressionResult] = expression->generateIntermediateRepresentation(globalSymbolTable, false);
    return expressionInstructions;
}

auto ExpressionList::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::vector<std::pair<std::vector<Instruction>, Register>> {
    // std::cout << "ExpressionList::generateIntermediateRepresentation" << std::endl;
    std::vector<std::pair<std::vector<Instruction>, Register>> instructions;
    instructions.reserve(expressions.size());
    for (auto &expression : expressions) {
        instructions.emplace_back(expression->generateIntermediateRepresentation(globalSymbolTable, false));
    }
    return instructions;
}

auto IdentifierExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "IdentifierExpression::generateIntermediateRepresentation" << std::endl;
    auto type = identifier->getInferredType(globalSymbolTable);
    if (!isAssignedTo &&
        (type->toIntegerType(globalSymbolTable) ||
         type->toFloatType(globalSymbolTable) ||
         type->toBooleanType(globalSymbolTable) ||
         type->toPointerType(globalSymbolTable))) {
        auto value = getNewRegister(globalSymbolTable, type);
        return {{LoadInstruction{getIdentifierReferenceRegister(identifier), value}}, value};
    }
    return {{}, getIdentifierReferenceRegister(identifier)};
}

auto LiteralExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "LiteralExpression::generateIntermediateRepresentation" << std::endl;
    if (literal->toIntegerLiteral()) {
        AssignmentInstruction instruction;
        Register destination;
        auto integerType = literal->getType(true)->toIntegerType(globalSymbolTable);
        if (integerType) {
            switch (integerType->getIntegerSize()) {
            case IntegerSize::ONE_BYTE:
                destination = getNewRegister(RegisterType::Integer8);
                instruction = {static_cast<uint8_t>(literal->toIntegerLiteral()->getValue()), destination};
                break;
            case IntegerSize::TWO_BYTE:
                destination = getNewRegister(RegisterType::Integer16);
                instruction = {static_cast<uint16_t>(literal->toIntegerLiteral()->getValue()), destination};
                break;
            case IntegerSize::FOUR_BYTE:
                destination = getNewRegister(RegisterType::Integer32);
                instruction = {static_cast<uint32_t>(literal->toIntegerLiteral()->getValue()), destination};
                break;
            case IntegerSize::EIGHT_BYTE:
                destination = getNewRegister(RegisterType::Integer64);
                instruction = {static_cast<uint64_t>(literal->toIntegerLiteral()->getValue()), destination};
                break;
            }
        }
        auto floatType = literal->getType(true)->toFloatType(globalSymbolTable);
        if (floatType) {
            switch (floatType->getFloatSize()) {
            case FloatSize::FOUR_BYTE:
                destination = getNewRegister(RegisterType::Float32);
                instruction = {static_cast<float_t>(literal->toIntegerLiteral()->getValue()), destination};
                break;
            case FloatSize::EIGHT_BYTE:
                destination = getNewRegister(RegisterType::Float64);
                instruction = {static_cast<double_t>(literal->toIntegerLiteral()->getValue()), destination};
                break;
            }
        }
        return {{instruction}, destination};
    }
    if (literal->toFloatLiteral()) {
        AssignmentInstruction instruction;
        Register destination;
        auto integerType = literal->getType(true)->toIntegerType(globalSymbolTable);
        if (integerType) {
            switch (integerType->getIntegerSize()) {
            case IntegerSize::ONE_BYTE:
                destination = getNewRegister(RegisterType::Integer8);
                instruction = {static_cast<uint8_t>(literal->toFloatLiteral()->getValue()), destination};
                break;
            case IntegerSize::TWO_BYTE:
                destination = getNewRegister(RegisterType::Integer16);
                instruction = {static_cast<uint16_t>(literal->toFloatLiteral()->getValue()), destination};
                break;
            case IntegerSize::FOUR_BYTE:
                destination = getNewRegister(RegisterType::Integer32);
                instruction = {static_cast<uint32_t>(literal->toFloatLiteral()->getValue()), destination};
                break;
            case IntegerSize::EIGHT_BYTE:
                destination = getNewRegister(RegisterType::Integer64);
                instruction = {static_cast<uint64_t>(literal->toFloatLiteral()->getValue()), destination};
                break;
            }
        }
        auto floatType = literal->getType(true)->toFloatType(globalSymbolTable);
        if (floatType) {
            switch (floatType->getFloatSize()) {
            case FloatSize::FOUR_BYTE:
                destination = getNewRegister(RegisterType::Float32);
                instruction = {static_cast<float_t>(literal->toFloatLiteral()->getValue()), destination};
                break;
            case FloatSize::EIGHT_BYTE:
                destination = getNewRegister(RegisterType::Float64);
                instruction = {static_cast<double_t>(literal->toFloatLiteral()->getValue()), destination};
                break;
            }
        }
        return {{instruction}, destination};
    }
    if (literal->toBooleanLiteral()) {
        auto operand = static_cast<uint8_t>(literal->toBooleanLiteral()->getValue() ? 1 : 0);
        auto destination = getNewRegister(RegisterType::Integer8);
        return {{AssignmentInstruction{operand, destination}}, destination};
    }
    if (literal->toCharacterLiteral()) {
        auto operand = static_cast<uint8_t>(literal->toCharacterLiteral()->getValue());
        auto destination = getNewRegister(RegisterType::Integer8);
        return {{AssignmentInstruction{operand, destination}}, destination};
    }
    if (literal->toStringLiteral()) {
        auto value = literal->toStringLiteral()->getValue();
        auto size = value.size() + 1;
        std::vector<Instruction> instructions;
        auto stringDestination = getNewRegister(RegisterType::Reference);
        instructions.emplace_back(AllocationInstruction{size, stringDestination});
        for (size_t i = 0; i < value.size(); i++) {
            auto characterOperand = value[i];
            auto characterDestination = getNewRegister(RegisterType::Reference);
            instructions.emplace_back(AdditionInstruction{stringDestination, static_cast<uint64_t>(i), characterDestination});
            instructions.emplace_back(StoreInstruction{static_cast<uint8_t>(characterOperand), characterDestination});
        }
        auto terminatorOperand = static_cast<uint8_t>(0);
        auto terminatorDestination = getNewRegister(RegisterType::Reference);
        instructions.emplace_back(AdditionInstruction{stringDestination, static_cast<uint64_t>(value.size()), terminatorDestination});
        instructions.emplace_back(StoreInstruction{static_cast<uint8_t>(terminatorOperand), terminatorDestination});
        return {instructions, stringDestination};
    }
    // std::cout << "generateIntermediateRepresentation error 7" << std::endl;
    exit(EXIT_FAILURE); // NOLINT
    return {};
}

auto ArrayExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "ArrayExpression::generateIntermediateRepresentation" << std::endl;
    auto arraySize = expressions->getExpressions().size();
    std::set<std::string> visited;
    auto elementSize = this->getInferredType()->toArrayType(globalSymbolTable)->getElementType()->getSize(globalSymbolTable, visited).value();
    auto arrayPointer = getNewRegister(RegisterType::Reference);
    std::vector<Instruction> instructions;
    instructions.emplace_back(AllocationInstruction{static_cast<size_t>(arraySize * elementSize), arrayPointer});
    for (size_t i = 0; i < expressions->getExpressions().size(); i++) {
        auto elementPointer = getNewRegister(RegisterType::Reference);
        auto &expression = expressions->getExpressions()[i];
        auto [elementInstructions, elementDestination] = expression->generateIntermediateRepresentation(globalSymbolTable, false);
        for (auto &instruction : elementInstructions) {
            instructions.emplace_back(std::move(instruction));
        }
        instructions.emplace_back(AdditionInstruction{arrayPointer, i * elementSize, elementPointer});
        instructions.emplace_back(StoreInstruction{elementDestination, elementPointer});
    }
    return {instructions, arrayPointer};
}

auto TupleExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "TupleExpression::generateIntermediateRepresentation" << std::endl;
    std::set<std::string> visited;
    auto tupleSize = this->getInferredType()->getSize(globalSymbolTable, visited).value();
    auto tuplePointer = getNewRegister(RegisterType::Reference);
    std::vector<Instruction> instructions;
    instructions.emplace_back(AllocationInstruction{static_cast<size_t>(tupleSize), tuplePointer});
    size_t offset = 0;
    for (auto &expression : expressions->getExpressions()) {
        auto fieldPointer = getNewRegister(RegisterType::Reference);
        auto [fieldInstructions, fieldDestination] = expression->generateIntermediateRepresentation(globalSymbolTable, false);
        for (auto &instruction : fieldInstructions) {
            instructions.emplace_back(std::move(instruction));
        }
        instructions.emplace_back(AdditionInstruction{tuplePointer, offset, fieldPointer});
        instructions.emplace_back(StoreInstruction{fieldDestination, fieldPointer});
        visited.clear();
        auto fieldSize = expression->getInferredType()->getSize(globalSymbolTable, visited).value();
        offset += fieldSize;
    }
    return {instructions, tuplePointer};
}

auto ReferenceExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "ReferenceExpression::generateIntermediateRepresentation" << std::endl;
    auto tupleType = operand->getInferredType()->toTupleType(globalSymbolTable);
    TypeNode fieldType;
    uint32_t fieldOffset = 0;
    if (std::holds_alternative<IdentifierNode>(identifierOrLiteral)) {
        auto fieldName = std::get<IdentifierNode>(identifierOrLiteral)->getName();
        fieldType = tupleType->getFieldType(fieldName);
        fieldOffset = tupleType->getFieldOffset(globalSymbolTable, fieldName).value();
    } else if (std::holds_alternative<LiteralNode>(identifierOrLiteral)) {
        auto fieldIndex = std::get<LiteralNode>(identifierOrLiteral)->toIntegerLiteral()->getValue();
        fieldType = tupleType->getFieldType(fieldIndex);
        fieldOffset = tupleType->getFieldOffset(globalSymbolTable, fieldIndex).value();
    } else {
        // std::cout << "generateIntermediateRepresentation error 8" << std::endl;
        exit(EXIT_FAILURE); // NOLINT
    }
    std::vector<Instruction> instructions;
    auto fieldPointerRegister = getNewRegister(RegisterType::Reference);
    auto [operandInstructions, operandPointerRegister] = operand->generateIntermediateRepresentation(globalSymbolTable, isAssignedTo);
    for (auto &instruction : operandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(AdditionInstruction{operandPointerRegister, fieldOffset, fieldPointerRegister});
    if (!isAssignedTo &&
        (fieldType->toIntegerType(globalSymbolTable) ||
         fieldType->toFloatType(globalSymbolTable) ||
         fieldType->toBooleanType(globalSymbolTable) ||
         fieldType->toPointerType(globalSymbolTable))) {
        auto fieldValueRegister = getNewRegister(globalSymbolTable, fieldType);
        instructions.emplace_back(LoadInstruction{fieldPointerRegister, fieldValueRegister});
        return {instructions, fieldValueRegister};
    }
    return {instructions, fieldPointerRegister};
}

auto DereferenceExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "DereferenceExpression::generateIntermediateRepresentation" << std::endl;
    auto tupleType = operand->getInferredType()->toPointerType(globalSymbolTable)->getPointeeType()->toTupleType(globalSymbolTable);
    TypeNode fieldType;
    uint32_t fieldOffset = 0;
    if (std::holds_alternative<IdentifierNode>(identifierOrLiteral)) {
        auto fieldName = std::get<IdentifierNode>(identifierOrLiteral)->getName();
        fieldType = tupleType->getFieldType(fieldName);
        fieldOffset = tupleType->getFieldOffset(globalSymbolTable, fieldName).value();
    } else if (std::holds_alternative<LiteralNode>(identifierOrLiteral)) {
        auto fieldIndex = std::get<LiteralNode>(identifierOrLiteral)->toIntegerLiteral()->getValue();
        fieldType = tupleType->getFieldType(fieldIndex);
        fieldOffset = tupleType->getFieldOffset(globalSymbolTable, fieldIndex).value();
    } else {
        // std::cout << "generateIntermediateRepresentation error 9" << std::endl;
        exit(EXIT_FAILURE); // NOLINT
    }
    auto [operandInstructions, operandRegister] = operand->generateIntermediateRepresentation(globalSymbolTable, isAssignedTo);
    auto fieldPointerRegister = getNewRegister(RegisterType::Reference);
    std::vector<Instruction> instructions;
    for (auto &instruction : operandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(AdditionInstruction{operandRegister, fieldOffset, fieldPointerRegister});
    if (!isAssignedTo &&
        (fieldType->toIntegerType(globalSymbolTable) ||
         fieldType->toFloatType(globalSymbolTable) ||
         fieldType->toBooleanType(globalSymbolTable) ||
         fieldType->toPointerType(globalSymbolTable))) {
        auto fieldValueRegister = getNewRegister(globalSymbolTable, fieldType);
        instructions.emplace_back(LoadInstruction{fieldPointerRegister, fieldValueRegister});
        return {instructions, fieldValueRegister};
    }
    return {instructions, fieldPointerRegister};
}

auto SubscriptExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "SubscriptExpression::generateIntermediateRepresentation" << std::endl;
    auto [arrayInstructions, arrayPointer] = operand->generateIntermediateRepresentation(globalSymbolTable, true);
    size_t size = 0;
    if (operand->getInferredType()->toPointerType(globalSymbolTable)) {
        auto pointeeType = operand->getInferredType()->toPointerType(globalSymbolTable)->getPointeeType();
        std::set<std::string> visited;
        size = pointeeType->getSize(globalSymbolTable, visited).value();
    } else if (operand->getInferredType()->toArrayType(globalSymbolTable)) {
        auto elementType = operand->getInferredType()->toArrayType(globalSymbolTable)->getElementType();
        std::set<std::string> visited;
        size = elementType->getSize(globalSymbolTable, visited).value();
    } else {
        // std::cout << "generateIntermediateRepresentation error 10" << std::endl;
        exit(EXIT_FAILURE); // NOLINT
    }
    auto [indexInstructions, indexValue] = operand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto resultPointer = getNewRegister(RegisterType::Reference);
    std::vector<Instruction> instructions;
    for (auto &instruction : arrayInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : indexInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(SubscriptInstruction{arrayPointer, size, indexValue, resultPointer});
    if (operand->getInferredType()->toPointerType(globalSymbolTable)) {
        auto pointeeType = operand->getInferredType()->toPointerType(globalSymbolTable)->getPointeeType();
        if (!isAssignedTo &&
            (pointeeType->toIntegerType(globalSymbolTable) ||
             pointeeType->toFloatType(globalSymbolTable) ||
             pointeeType->toBooleanType(globalSymbolTable) ||
             pointeeType->toPointerType(globalSymbolTable))) {
            auto pointeeValueRegister = getNewRegister(globalSymbolTable, pointeeType);
            instructions.emplace_back(LoadInstruction{resultPointer, pointeeValueRegister});
            return {instructions, pointeeValueRegister};
        }
        return {instructions, resultPointer};
    }
    if (operand->getInferredType()->toArrayType(globalSymbolTable)) {
        auto elementType = operand->getInferredType()->toArrayType(globalSymbolTable)->getElementType();
        if (!isAssignedTo &&
            (elementType->toIntegerType(globalSymbolTable) ||
             elementType->toFloatType(globalSymbolTable) ||
             elementType->toBooleanType(globalSymbolTable) ||
             elementType->toPointerType(globalSymbolTable))) {
            auto elementValueRegister = getNewRegister(globalSymbolTable, elementType);
            instructions.emplace_back(LoadInstruction{resultPointer, elementValueRegister});
            return {instructions, elementValueRegister};
        }
        return {instructions, resultPointer};
    }
    // std::cout << "generateIntermediateRepresentation error 10.1" << std::endl;
    exit(EXIT_FAILURE); // NOLINT
}

auto FunctionCallExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "FunctionCallExpression::generateIntermediateRepresentation" << std::endl;
    auto functionName = operand->getName();
    auto returnType = globalSymbolTable.lock()->searchFunction(functionName)->toFunctionType(globalSymbolTable)->getReturnType();
    std::vector<Instruction> instructions;
    std::vector<Register> argumentRegisters;
    for (auto &argument : arguments->getExpressions()) {
        auto [argumentInstructions, argumentRegister] = argument->generateIntermediateRepresentation(globalSymbolTable, false);
        for (auto &instruction : argumentInstructions) {
            instructions.emplace_back(std::move(instruction));
        }
        argumentRegisters.emplace_back(argumentRegister);
    }
    Register returnValueRegister;
    if (returnType->toVoidType(globalSymbolTable)) {
        returnValueRegister = Register{"", RegisterType::Void};
    } else {
        returnValueRegister = getNewRegister(globalSymbolTable, returnType);
    }
    instructions.emplace_back(FunctionCallInstruction{functionName, argumentRegisters, returnValueRegister});
    return {instructions, returnValueRegister};
}

auto TypeCastExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "TypeCastExpression::generateIntermediateRepresentation" << std::endl;
    auto [operandInstructions, operandRegister] = operand->generateIntermediateRepresentation(globalSymbolTable, false);
    std::vector<Instruction> instructions;
    for (auto &instruction : operandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    auto &sourceType = operand->getInferredType();
    auto &targetType = type;
    auto resized = getNewRegister(globalSymbolTable, targetType);
    std::set<std::string> visited;
    auto sourceTypeSize = sourceType->getSize(globalSymbolTable, visited);
    visited.clear();
    auto targetTypeSize = targetType->getSize(globalSymbolTable, visited);
    if (sourceTypeSize > targetTypeSize) {
        if (sourceType->toFloatType(globalSymbolTable)) {
            instructions.emplace_back(FloatTruncationInstruction{operandRegister, resized});
        } else {
            instructions.emplace_back(IntegerTruncationInstruction{operandRegister, resized});
        }
    } else if (sourceTypeSize < targetTypeSize) {
        if (sourceType->toIntegerType(globalSymbolTable)) {
            auto isSigned = sourceType->toIntegerType(globalSymbolTable)->getSignedness();
            if (isSigned) {
                instructions.emplace_back(SignedExtensionInstruction{operandRegister, resized});
            } else {
                instructions.emplace_back(UnsignedExtensionInstruction{operandRegister, resized});
            }
        } else if (sourceType->toFloatType(globalSymbolTable)) {
            instructions.emplace_back(FloatExtensionInstruction{operandRegister, resized});
        } else {
            instructions.emplace_back(UnsignedExtensionInstruction{operandRegister, resized});
        }
    } else {
        instructions.emplace_back(AssignmentInstruction{operandRegister, resized});
    }
    auto converted = getNewRegister(globalSymbolTable, targetType);
    auto isSourceIntegralType = sourceType->toIntegerType(globalSymbolTable) ||
                                sourceType->toBooleanType(globalSymbolTable) ||
                                sourceType->toPointerType(globalSymbolTable);
    auto isSourceFloatType = sourceType->toFloatType(globalSymbolTable);
    auto isTargetIntegralType = targetType->toIntegerType(globalSymbolTable) ||
                                targetType->toBooleanType(globalSymbolTable) ||
                                targetType->toPointerType(globalSymbolTable);
    auto isTargetFloatType = targetType->toFloatType(globalSymbolTable);
    if (isSourceIntegralType && isTargetFloatType) {
        auto isSigned = sourceType->toIntegerType(globalSymbolTable) &&
                        sourceType->toIntegerType(globalSymbolTable)->getSignedness();
        if (isSigned) {
            instructions.emplace_back(SignedToFloatInstruction{resized, converted});
        } else {
            instructions.emplace_back(UnsignedToFloatInstruction{resized, converted});
        }
    } else if (isSourceFloatType && isTargetIntegralType) {
        auto isSigned = targetType->toIntegerType(globalSymbolTable) &&
                        targetType->toIntegerType(globalSymbolTable)->getSignedness();
        if (isSigned) {
            instructions.emplace_back(FloatToSignedInstruction{resized, converted});
        } else {
            instructions.emplace_back(FloatToUnsignedInstruction{resized, converted});
        }
    } else {
        instructions.emplace_back(AssignmentInstruction{resized, converted});
    }
    return {instructions, converted};
}

auto IndirectionExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool isAssignedTo) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "IndirectionExpression::generateIntermediateRepresentation" << std::endl;
    std::vector<Instruction> instructions;
    auto [operandInstructions, operandRegister] = operand->generateIntermediateRepresentation(globalSymbolTable, isAssignedTo);
    for (auto &instruction : operandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    auto operandType = operand->getInferredType()->toPointerType(globalSymbolTable)->getPointeeType();
    if (!isAssignedTo &&
        (operandType->toIntegerType(globalSymbolTable) ||
         operandType->toFloatType(globalSymbolTable) ||
         operandType->toBooleanType(globalSymbolTable) ||
         operandType->toPointerType(globalSymbolTable))) {
        auto valueRegister = getNewRegister(globalSymbolTable, operandType);
        instructions.emplace_back(LoadInstruction{operandRegister, valueRegister});
        return {instructions, valueRegister};
    }
    auto pointerRegister = getNewRegister(RegisterType::Reference);
    instructions.emplace_back(AssignmentInstruction{operandRegister, pointerRegister});
    return {instructions, pointerRegister};
}

auto AddressOfExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "AddressOfExpression::generateIntermediateRepresentation" << std::endl;
    auto [operandInstructions, operandRegister] = operand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto addressRegister = getNewRegister(RegisterType::Integer64);
    std::vector<Instruction> instructions;
    for (auto &instruction : operandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(AssignmentInstruction{operandRegister, addressRegister});
    return {instructions, addressRegister};
}

auto SizeOfExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "SizeOfExpression::generateIntermediateRepresentation" << std::endl;
    std::set<std::string> visited;
    auto size = operand->getInferredType()->getSize(globalSymbolTable, visited).value();
    auto sizeRegister = getNewRegister(RegisterType::Integer64);
    return {{AssignmentInstruction{static_cast<uint64_t>(size), sizeRegister}}, sizeRegister};
}

auto UnaryPlusExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "UnaryPlusExpression::generateIntermediateRepresentation" << std::endl;
    auto [operandInstructions, operandRegister] = operand->generateIntermediateRepresentation(globalSymbolTable, false);
    Register resultRegister;
    std::vector<Instruction> instructions;
    for (auto &instruction : operandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    switch (operandRegister.type) {
    case RegisterType::Integer64:
        return {operandInstructions, operandRegister};
    case RegisterType::Integer32:
        resultRegister = getNewRegister(RegisterType::Integer64);
        if (operand->getInferredType()->toIntegerType(globalSymbolTable)->getSignedness()) {
            instructions.emplace_back(SignedExtensionInstruction{operandRegister, resultRegister});
        } else {
            instructions.emplace_back(UnsignedExtensionInstruction{operandRegister, resultRegister});
        }
        break;
    case RegisterType::Integer16:
        resultRegister = getNewRegister(RegisterType::Integer32);
        if (operand->getInferredType()->toIntegerType(globalSymbolTable)->getSignedness()) {
            instructions.emplace_back(SignedExtensionInstruction{operandRegister, resultRegister});
        } else {
            instructions.emplace_back(UnsignedExtensionInstruction{operandRegister, resultRegister});
        }
        break;
    case RegisterType::Integer8:
        resultRegister = getNewRegister(RegisterType::Integer16);
        if (operand->getInferredType()->toIntegerType(globalSymbolTable)->getSignedness()) {
            instructions.emplace_back(SignedExtensionInstruction{operandRegister, resultRegister});
        } else {
            instructions.emplace_back(UnsignedExtensionInstruction{operandRegister, resultRegister});
        }
        break;
    case RegisterType::Float64:
        return {operandInstructions, operandRegister};
    case RegisterType::Float32:
        resultRegister = getNewRegister(RegisterType::Float64);
        instructions.emplace_back(FloatExtensionInstruction{operandRegister, resultRegister});
        break;
    default:
        // std::cout << "generateIntermediateRepresentation error 12" << std::endl;
        exit(EXIT_FAILURE); // NOLINT
    }
    return {instructions, resultRegister};
}

auto UnaryMinusExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "UnaryMinusExpression::generateIntermediateRepresentation" << std::endl;
    auto [operandInstructions, operandRegister] = operand->generateIntermediateRepresentation(globalSymbolTable, false);
    Register resultRegister = getNewRegister(operandRegister.type);
    std::vector<Instruction> instructions;
    for (auto &instruction : operandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    if (operand->getInferredType()->toIntegerType(globalSymbolTable)) {
        instructions.emplace_back(IntegerNegationInstruction{operandRegister, resultRegister});
    } else if (operand->getInferredType()->toFloatType(globalSymbolTable)) {
        instructions.emplace_back(FloatNegationInstruction{operandRegister, resultRegister});
    } else {
        // std::cout << "generateIntermediateRepresentation error 13" << std::endl;
        exit(EXIT_FAILURE); // NOLINT
    }
    return {instructions, resultRegister};
}

auto BitwiseNotExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "BitwiseNotExpression::generateIntermediateRepresentation" << std::endl;
    auto [operandInstructions, operandRegister] = operand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto resultRegister = getNewRegister(operandRegister.type);
    std::vector<Instruction> instructions;
    for (auto &instruction : operandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(BitwiseNegationInstruction{operandRegister, resultRegister});
    return {instructions, resultRegister};
}

auto LogicalNotExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "LogicalNotExpression::generateIntermediateRepresentation" << std::endl;
    auto [operandInstructions, firstOperandRegister] = operand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto secondOperandRegister = getNewRegister(firstOperandRegister.type);
    auto resultRegister = getNewRegister(firstOperandRegister.type);
    std::vector<Instruction> instructions;
    for (auto &instruction : operandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    switch (secondOperandRegister.type) {
    case RegisterType::Integer64:
        instructions.emplace_back(AssignmentInstruction{static_cast<uint64_t>(0), secondOperandRegister});
        break;
    case RegisterType::Integer32:
        instructions.emplace_back(AssignmentInstruction{static_cast<uint32_t>(0), secondOperandRegister});
        break;
    case RegisterType::Integer16:
        instructions.emplace_back(AssignmentInstruction{static_cast<uint16_t>(0), secondOperandRegister});
        break;
    case RegisterType::Integer8:
        instructions.emplace_back(AssignmentInstruction{static_cast<uint8_t>(0), secondOperandRegister});
        break;
    default:
        // std::cout << "generateIntermediateRepresentation error 14" << std::endl;
        exit(EXIT_FAILURE); // NOLINT
        break;
    }
    instructions.emplace_back(EqualInstruction{firstOperandRegister, secondOperandRegister, resultRegister});
    return {instructions, resultRegister};
}

auto MultiplicationExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "MultiplicationExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(MultiplicationInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto DivisionExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "DivisionExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(DivisionInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto ModuloExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "ModuloExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(ModuloInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto AdditionExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "AdditionExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(AdditionInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto SubtractionExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "SubtractionExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(SubtractionInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto LeftShiftExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "LeftShiftExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(LeftShiftInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto RightShiftExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "RightShiftExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    if (leftOperand->getInferredType()->toIntegerType(globalSymbolTable) &&
        leftOperand->getInferredType()->toIntegerType(globalSymbolTable)->getSignedness()) {
        instructions.emplace_back(ArithmeticRightShiftInstruction{leftOperandRegister, rightOperandRegister, result});
    } else {
        instructions.emplace_back(LogicalRightShiftInstruction{leftOperandRegister, rightOperandRegister, result});
    }
    return {instructions, result};
}

auto LessThanExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "LessThanExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(LessThanInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto LessThanOrEqualExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "LessThanOrEqualExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(LessThanOrEqualInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto GreaterThanExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "GreaterThanExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(GreaterThanInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto GreaterThanOrEqualExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "GreaterThanOrEqualExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(GreaterThanOrEqualInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto EqualExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "EqualExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(EqualInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto NotEqualExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "NotEqualExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(NotEqualInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto BitwiseAndExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "BitwiseAndExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(AndInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto BitwiseXorExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "BitwiseXorExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(XorInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto BitwiseOrExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "BitwiseOrExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(OrInstruction{leftOperandRegister, rightOperandRegister, result});
    return {instructions, result};
}

auto LogicalAndExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "LogicalAndExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto trueLabelName = getNewUniqueLabelName("logical_and_true");
    auto falseLabelName = getNewUniqueLabelName("logical_and_false");
    auto endLabelName = getNewUniqueLabelName("logical_and_end");
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(ConditionalBranch{leftOperandRegister, trueLabelName, falseLabelName});
    instructions.emplace_back(Label{trueLabelName});
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(NotEqualInstruction{rightOperandRegister, static_cast<uint8_t>(0), result});
    instructions.emplace_back(UnconditionalBranch{endLabelName});
    instructions.emplace_back(Label{falseLabelName});
    instructions.emplace_back(AssignmentInstruction{static_cast<uint8_t>(0), result});
    instructions.emplace_back(Label{endLabelName});
    return {instructions, result};
}

auto LogicalOrExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "LogicalOrExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto lhsLabelName = getNewUniqueLabelName("logical_or_lhs");
    auto rhsLabelName = getNewUniqueLabelName("logical_or_rhs");
    auto endLabelName = getNewUniqueLabelName("logical_or_end");
    auto result = getNewRegister(globalSymbolTable, this->getInferredType());
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(ConditionalBranch{leftOperandRegister, lhsLabelName, rhsLabelName});
    instructions.emplace_back(Label{lhsLabelName});
    instructions.emplace_back(NotEqualInstruction{leftOperandRegister, static_cast<uint8_t>(0), result});
    instructions.emplace_back(UnconditionalBranch{endLabelName});
    instructions.emplace_back(Label{rhsLabelName});
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(NotEqualInstruction{rightOperandRegister, static_cast<uint8_t>(0), result});
    instructions.emplace_back(Label{endLabelName});
    return {instructions, result};
}

auto AssignmentExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "AssignmentExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, true);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, true);
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    if (leftOperandRegister.type == RegisterType::Reference && rightOperandRegister.type == RegisterType::Reference) {
        std::set<std::string> visited;
        auto size = leftOperand->getInferredType()->getSize(globalSymbolTable, visited).value();
        copyData(instructions, rightOperandRegister, size, leftOperandRegister);
    } else if (leftOperandRegister.type == RegisterType::Reference && rightOperandRegister.type != RegisterType::Reference) {
        instructions.emplace_back(StoreInstruction{rightOperandRegister, leftOperandRegister});
    } else {
        // std::cout << "generateIntermediateRepresentation error 15" << std::endl;
        exit(EXIT_FAILURE); // NOLINT
    }
    auto resultRegister = getNewRegister(RegisterType::Integer8);
    instructions.emplace_back(NotEqualInstruction{rightOperandRegister, static_cast<uint8_t>(0), resultRegister});
    return {instructions, resultRegister};
}

auto MultiplicationAssignmentExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "MultiplicationAssignmentExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, true);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto leftOperandValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto operationResultValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto resultRegister = getNewRegister(RegisterType::Integer8);
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(LoadInstruction{leftOperandRegister, leftOperandValue});
    instructions.emplace_back(MultiplicationInstruction{leftOperandValue, rightOperandRegister, operationResultValue});
    instructions.emplace_back(StoreInstruction{operationResultValue, leftOperandRegister});
    instructions.emplace_back(NotEqualInstruction{rightOperandRegister, static_cast<uint8_t>(0), resultRegister});
    return {instructions, resultRegister};
}

auto DivisionAssignmentExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "DivisionAssignmentExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, true);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto leftOperandValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto operationResultValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto resultRegister = getNewRegister(RegisterType::Integer8);
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(LoadInstruction{leftOperandRegister, leftOperandValue});
    instructions.emplace_back(DivisionInstruction{leftOperandValue, rightOperandRegister, operationResultValue});
    instructions.emplace_back(StoreInstruction{operationResultValue, leftOperandRegister});
    instructions.emplace_back(NotEqualInstruction{rightOperandRegister, static_cast<uint8_t>(0), resultRegister});
    return {instructions, resultRegister};
}

auto ModuloAssignmentExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "ModuloAssignmentExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, true);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto leftOperandValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto operationResultValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto resultRegister = getNewRegister(RegisterType::Integer8);
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(LoadInstruction{leftOperandRegister, leftOperandValue});
    instructions.emplace_back(ModuloInstruction{leftOperandValue, rightOperandRegister, operationResultValue});
    instructions.emplace_back(StoreInstruction{operationResultValue, leftOperandRegister});
    instructions.emplace_back(NotEqualInstruction{rightOperandRegister, static_cast<uint8_t>(0), resultRegister});
    return {instructions, resultRegister};
}

auto AdditionAssignmentExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "AdditionAssignmentExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, true);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto leftOperandValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto operationResultValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto resultRegister = getNewRegister(RegisterType::Integer8);
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(LoadInstruction{leftOperandRegister, leftOperandValue});
    instructions.emplace_back(AdditionInstruction{leftOperandValue, rightOperandRegister, operationResultValue});
    instructions.emplace_back(StoreInstruction{operationResultValue, leftOperandRegister});
    instructions.emplace_back(NotEqualInstruction{rightOperandRegister, static_cast<uint8_t>(0), resultRegister});
    return {instructions, resultRegister};
}

auto SubtractionAssignmentExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "SubtractionAssignmentExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, true);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto leftOperandValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto operationResultValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto resultRegister = getNewRegister(RegisterType::Integer8);
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(LoadInstruction{leftOperandRegister, leftOperandValue});
    instructions.emplace_back(SubtractionInstruction{leftOperandValue, rightOperandRegister, operationResultValue});
    instructions.emplace_back(StoreInstruction{operationResultValue, leftOperandRegister});
    instructions.emplace_back(NotEqualInstruction{rightOperandRegister, static_cast<uint8_t>(0), resultRegister});
    return {instructions, resultRegister};
}

auto LeftShiftAssignmentExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "LeftShiftAssignmentExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, true);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto leftOperandValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto operationResultValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto resultRegister = getNewRegister(RegisterType::Integer8);
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(LoadInstruction{leftOperandRegister, leftOperandValue});
    instructions.emplace_back(LeftShiftInstruction{leftOperandValue, rightOperandRegister, operationResultValue});
    instructions.emplace_back(StoreInstruction{operationResultValue, leftOperandRegister});
    instructions.emplace_back(NotEqualInstruction{rightOperandRegister, static_cast<uint8_t>(0), resultRegister});
    return {instructions, resultRegister};
}

auto RightShiftAssignmentExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "RightShiftAssignmentExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, true);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto leftOperandValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto operationResultValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto resultRegister = getNewRegister(RegisterType::Integer8);
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(LoadInstruction{leftOperandRegister, leftOperandValue});
    if (leftOperand->getInferredType()->toIntegerType(globalSymbolTable) &&
        leftOperand->getInferredType()->toIntegerType(globalSymbolTable)->getSignedness()) {
        instructions.emplace_back(ArithmeticRightShiftInstruction{leftOperandValue, rightOperandRegister, operationResultValue});
    } else {
        instructions.emplace_back(LogicalRightShiftInstruction{leftOperandValue, rightOperandRegister, operationResultValue});
    }
    instructions.emplace_back(StoreInstruction{operationResultValue, leftOperandRegister});
    instructions.emplace_back(NotEqualInstruction{rightOperandRegister, static_cast<uint8_t>(0), resultRegister});
    return {instructions, resultRegister};
}

auto BitwiseAndAssignmentExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "BitwiseAndAssignmentExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, true);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto leftOperandValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto operationResultValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto resultRegister = getNewRegister(RegisterType::Integer8);
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(LoadInstruction{leftOperandRegister, leftOperandValue});
    instructions.emplace_back(AndInstruction{leftOperandValue, rightOperandRegister, operationResultValue});
    instructions.emplace_back(StoreInstruction{operationResultValue, leftOperandRegister});
    instructions.emplace_back(NotEqualInstruction{rightOperandRegister, static_cast<uint8_t>(0), resultRegister});
    return {instructions, resultRegister};
}

auto BitwiseXorAssignmentExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "BitwiseXorAssignmentExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, true);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto leftOperandValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto operationResultValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto resultRegister = getNewRegister(RegisterType::Integer8);
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(LoadInstruction{leftOperandRegister, leftOperandValue});
    instructions.emplace_back(XorInstruction{leftOperandValue, rightOperandRegister, operationResultValue});
    instructions.emplace_back(StoreInstruction{operationResultValue, leftOperandRegister});
    instructions.emplace_back(NotEqualInstruction{rightOperandRegister, static_cast<uint8_t>(0), resultRegister});
    return {instructions, resultRegister};
}

auto BitwiseOrAssignmentExpression::generateIntermediateRepresentation(GlobalSymbolTableReference &globalSymbolTable, bool /*isAssignedTo*/) -> std::pair<std::vector<Instruction>, Register> {
    // std::cout << "BitwiseOrAssignmentExpression::generateIntermediateRepresentation" << std::endl;
    auto [leftOperandInstructions, leftOperandRegister] = leftOperand->generateIntermediateRepresentation(globalSymbolTable, true);
    auto [rightOperandInstructions, rightOperandRegister] = rightOperand->generateIntermediateRepresentation(globalSymbolTable, false);
    auto leftOperandValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto operationResultValue = getNewRegister(globalSymbolTable, leftOperand->getInferredType());
    auto resultRegister = getNewRegister(RegisterType::Integer8);
    std::vector<Instruction> instructions;
    for (auto &instruction : leftOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    for (auto &instruction : rightOperandInstructions) {
        instructions.emplace_back(std::move(instruction));
    }
    instructions.emplace_back(LoadInstruction{leftOperandRegister, leftOperandValue});
    instructions.emplace_back(OrInstruction{leftOperandValue, rightOperandRegister, operationResultValue});
    instructions.emplace_back(StoreInstruction{operationResultValue, leftOperandRegister});
    instructions.emplace_back(NotEqualInstruction{rightOperandRegister, static_cast<uint8_t>(0), resultRegister});
    return {instructions, resultRegister};
}
