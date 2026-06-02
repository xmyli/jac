#include "../include/intermediate.hpp"

auto getRegisterString(Register &reg) -> std::string {
    switch (reg.type) {
    case RegisterType::Reference:
        return reg.name + ":*";
    case RegisterType::Integer64:
        return reg.name + ":i64";
    case RegisterType::Integer32:
        return reg.name + ":i32";
    case RegisterType::Integer16:
        return reg.name + ":i16";
    case RegisterType::Integer8:
        return reg.name + ":i8";
    case RegisterType::Float64:
        return reg.name + ":f64";
    case RegisterType::Float32:
        return reg.name + ":f32";
    case RegisterType::Void:
        return "void";
    }
}

auto getImmediateString(Immediate &imm) -> std::string {
    if (std::holds_alternative<uint64_t>(imm)) {
        return std::to_string(std::get<uint64_t>(imm)) + ":i64";
    }
    if (std::holds_alternative<uint32_t>(imm)) {
        return std::to_string(std::get<uint32_t>(imm)) + ":i32";
    }
    if (std::holds_alternative<uint16_t>(imm)) {
        return std::to_string(std::get<uint16_t>(imm)) + ":i16";
    }
    if (std::holds_alternative<uint8_t>(imm)) {
        return std::to_string(std::get<uint8_t>(imm)) + ":i8";
    }
    if (std::holds_alternative<double_t>(imm)) {
        return std::to_string(std::get<double_t>(imm)) + ":f64";
    }
    if (std::holds_alternative<float_t>(imm)) {
        return std::to_string(std::get<float_t>(imm)) + ":f32";
    }
    return "ERROR";
}

auto getInstructionString(Instruction &instruction) -> std::string {
    std::string result;
    if (std::holds_alternative<Label>(instruction)) {
        auto unwrapped = std::get<Label>(instruction);
        result += unwrapped.name + ":";
    }
    if (std::holds_alternative<AllocationInstruction>(instruction)) {
        auto unwrapped = std::get<AllocationInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = alloc ";
        result += std::to_string(unwrapped.size);
    }
    if (std::holds_alternative<AssignmentInstruction>(instruction)) {
        auto unwrapped = std::get<AssignmentInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = ";
        if (std::holds_alternative<Register>(unwrapped.operand)) {
            result += getRegisterString(std::get<Register>(unwrapped.operand));
        } else if (std::holds_alternative<Immediate>(unwrapped.operand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.operand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<StoreInstruction>(instruction)) {
        auto unwrapped = std::get<StoreInstruction>(instruction);
        result += "store ";
        if (std::holds_alternative<Register>(unwrapped.operand)) {
            result += getRegisterString(std::get<Register>(unwrapped.operand));
        } else if (std::holds_alternative<Immediate>(unwrapped.operand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.operand));
        } else {
            result += "ERROR";
        }
        result += " ";
        result += getRegisterString(unwrapped.destination);
    }
    if (std::holds_alternative<LoadInstruction>(instruction)) {
        auto unwrapped = std::get<LoadInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = load ";
        result += getRegisterString(unwrapped.address);
    }
    if (std::holds_alternative<FunctionCallInstruction>(instruction)) {
        auto unwrapped = std::get<FunctionCallInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = call ";
        result += unwrapped.functionName;
        result += "(";
        for (size_t i = 0; i < unwrapped.arguments.size(); i++) {
            result += getRegisterString(unwrapped.arguments[i]);
            if (i < unwrapped.arguments.size() - 1) {
                result += ",";
            }
        }
        result += ")";
    }
    if (std::holds_alternative<IntegerNegationInstruction>(instruction)) {
        auto unwrapped = std::get<IntegerNegationInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = integer_negate ";
        result += getRegisterString(unwrapped.operand);
    }
    if (std::holds_alternative<FloatNegationInstruction>(instruction)) {
        auto unwrapped = std::get<FloatNegationInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = float_negate ";
        result += getRegisterString(unwrapped.operand);
    }
    if (std::holds_alternative<BitwiseNegationInstruction>(instruction)) {
        auto unwrapped = std::get<BitwiseNegationInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = bitwise_negate ";
        result += getRegisterString(unwrapped.operand);
    }
    if (std::holds_alternative<SubscriptInstruction>(instruction)) {
        auto unwrapped = std::get<SubscriptInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = subscript ";
        result += getRegisterString(unwrapped.initial);
        result += " ";
        result += getImmediateString(unwrapped.size);
        result += " ";
        result += getRegisterString(unwrapped.index);
    }
    if (std::holds_alternative<IntegerTruncationInstruction>(instruction)) {
        auto unwrapped = std::get<IntegerTruncationInstruction>(instruction);
        result += getRegisterString(unwrapped.target);
        result += " = integer_truncate ";
        result += getRegisterString(unwrapped.source);
    }
    if (std::holds_alternative<FloatTruncationInstruction>(instruction)) {
        auto unwrapped = std::get<FloatTruncationInstruction>(instruction);
        result += getRegisterString(unwrapped.target);
        result += " = float_truncate ";
        result += getRegisterString(unwrapped.source);
    }
    if (std::holds_alternative<UnsignedExtensionInstruction>(instruction)) {
        auto unwrapped = std::get<UnsignedExtensionInstruction>(instruction);
        result += getRegisterString(unwrapped.target);
        result += " = unsigned_extend ";
        result += getRegisterString(unwrapped.source);
    }
    if (std::holds_alternative<SignedExtensionInstruction>(instruction)) {
        auto unwrapped = std::get<SignedExtensionInstruction>(instruction);
        result += getRegisterString(unwrapped.target);
        result += " = signed_extend ";
        result += getRegisterString(unwrapped.source);
    }
    if (std::holds_alternative<FloatExtensionInstruction>(instruction)) {
        auto unwrapped = std::get<FloatExtensionInstruction>(instruction);
        result += getRegisterString(unwrapped.target);
        result += " = float_extend ";
        result += getRegisterString(unwrapped.source);
    }
    if (std::holds_alternative<UnsignedToFloatInstruction>(instruction)) {
        auto unwrapped = std::get<UnsignedToFloatInstruction>(instruction);
        result += getRegisterString(unwrapped.target);
        result += " = unsigned_to_float ";
        result += getRegisterString(unwrapped.source);
    }
    if (std::holds_alternative<SignedToFloatInstruction>(instruction)) {
        auto unwrapped = std::get<SignedToFloatInstruction>(instruction);
        result += getRegisterString(unwrapped.target);
        result += " = signed_to_float ";
        result += getRegisterString(unwrapped.source);
    }
    if (std::holds_alternative<FloatToUnsignedInstruction>(instruction)) {
        auto unwrapped = std::get<FloatToUnsignedInstruction>(instruction);
        result += getRegisterString(unwrapped.target);
        result += " = float_to_unsigned ";
        result += getRegisterString(unwrapped.source);
    }
    if (std::holds_alternative<FloatToSignedInstruction>(instruction)) {
        auto unwrapped = std::get<FloatToSignedInstruction>(instruction);
        result += getRegisterString(unwrapped.target);
        result += " = float_to_signed ";
        result += getRegisterString(unwrapped.source);
    }
    if (std::holds_alternative<MultiplicationInstruction>(instruction)) {
        auto unwrapped = std::get<MultiplicationInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = multiply ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<DivisionInstruction>(instruction)) {
        auto unwrapped = std::get<DivisionInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = divide ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<ModuloInstruction>(instruction)) {
        auto unwrapped = std::get<ModuloInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = modulo ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<AdditionInstruction>(instruction)) {
        auto unwrapped = std::get<AdditionInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = add ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<SubtractionInstruction>(instruction)) {
        auto unwrapped = std::get<SubtractionInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = subtract ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<LeftShiftInstruction>(instruction)) {
        auto unwrapped = std::get<LeftShiftInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = left_shift ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<ArithmeticRightShiftInstruction>(instruction)) {
        auto unwrapped = std::get<ArithmeticRightShiftInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += "  = arithmetic_right_shift ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<LogicalRightShiftInstruction>(instruction)) {
        auto unwrapped = std::get<LogicalRightShiftInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = logical_right_shift ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<LessThanInstruction>(instruction)) {
        auto unwrapped = std::get<LessThanInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = less_than ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<LessThanOrEqualInstruction>(instruction)) {
        auto unwrapped = std::get<LessThanOrEqualInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = less_than_or_equal ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<GreaterThanInstruction>(instruction)) {
        auto unwrapped = std::get<GreaterThanInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = greater_than ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<GreaterThanOrEqualInstruction>(instruction)) {
        auto unwrapped = std::get<GreaterThanOrEqualInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = greater_than_or_equal ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<EqualInstruction>(instruction)) {
        auto unwrapped = std::get<EqualInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = equal ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<NotEqualInstruction>(instruction)) {
        auto unwrapped = std::get<NotEqualInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = not_equal ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<AndInstruction>(instruction)) {
        auto unwrapped = std::get<AndInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = and ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<XorInstruction>(instruction)) {
        auto unwrapped = std::get<XorInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = xor ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<OrInstruction>(instruction)) {
        auto unwrapped = std::get<OrInstruction>(instruction);
        result += getRegisterString(unwrapped.destination);
        result += " = or ";
        if (std::holds_alternative<Register>(unwrapped.leftOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.leftOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.leftOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.leftOperand));
        } else {
            result += "ERROR";
        }
        result += " ";
        if (std::holds_alternative<Register>(unwrapped.rightOperand)) {
            result += getRegisterString(std::get<Register>(unwrapped.rightOperand));
        } else if (std::holds_alternative<Immediate>(unwrapped.rightOperand)) {
            result += getImmediateString(std::get<Immediate>(unwrapped.rightOperand));
        } else {
            result += "ERROR";
        }
    }
    if (std::holds_alternative<UnconditionalBranch>(instruction)) {
        auto unwrapped = std::get<UnconditionalBranch>(instruction);
        result += "unconditional_branch " + unwrapped.label;
    }
    if (std::holds_alternative<ConditionalBranch>(instruction)) {
        auto unwrapped = std::get<ConditionalBranch>(instruction);
        result += "conditional_branch ";
        result += getRegisterString(unwrapped.condition);
        result += " ";
        result += unwrapped.isNotZeroLabel;
        result += " ";
        result += unwrapped.isZeroLabel;
    }
    if (std::holds_alternative<ReturnTerminator>(instruction)) {
        auto unwrapped = std::get<ReturnTerminator>(instruction);
        if (unwrapped.value.has_value()) {
            result += "return ";
            result += getRegisterString(unwrapped.value.value());
        } else {
            result += "return";
        }
    }
    result += "\n";
    return result;
}

auto Function::getStringRepresentation() -> std::string {
    std::string result;
    result += "fn " + name + "(";
    for (size_t i = 0; i < parameters.size(); i++) {
        result += getRegisterString(parameters[i]);
        if (i < parameters.size() - 1) {
            result += ", ";
        }
    }
    result += ") -> ";
    switch (returnType) {
    case RegisterType::Reference:
        result += "ref";
        break;
    case RegisterType::Integer64:
        result += "i64";
        break;
    case RegisterType::Integer32:
        result += "i32";
        break;
    case RegisterType::Integer16:
        result += "i16";
        break;
    case RegisterType::Integer8:
        result += "i8";
        break;
    case RegisterType::Float64:
        result += "f64";
        break;
    case RegisterType::Float32:
        result += "f32";
        break;
    case RegisterType::Void:
        result += "void";
        break;
    }
    result += ":\n";
    for (auto &label : labels) {
        result += "    " + label + ":\n";
        for (auto &command : basicBlocks[label].commands) {
            result += "        " + getInstructionString(command);
        }
        result += "        " + getInstructionString(basicBlocks[label].exit);
    }
    return result;
}
