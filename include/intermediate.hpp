#ifndef INTERMEDIATE_HPP
#define INTERMEDIATE_HPP

#include "type.hpp"

#include <cmath>
#include <cstddef>
#include <string>
#include <variant>
#include <vector>

enum class RegisterType {
    Reference,
    Integer64,
    Integer32,
    Integer16,
    Integer8,
    Float64,
    Float32,
    Void
};

struct Register {
    std::string name;
    RegisterType type;
};

using Immediate = std::variant<uint64_t, uint32_t, uint16_t, uint8_t, double_t, float_t>;

struct Label {
    std::string name;
};

struct AllocationInstruction {
    size_t size;
    Register destination;
};

struct AssignmentInstruction {
    std::variant<Register, Immediate> operand;
    Register destination;
};

struct StoreInstruction {
    std::variant<Register, Immediate> operand;
    Register destination;
};

struct LoadInstruction {
    Register address;
    Register destination;
};

// Function caller is allowed to pass in pointer-typed registers.
// Basic types (integer, float, boolean, and real pointers) are copied by the caller.
// Aggregate types (array, tuple, and functions, if somehow done), are passed as pointer-typed registers.
// The called function is then responsible for copying the underlying data into itself.
// Remember this.
struct FunctionCallInstruction {
    std::string functionName;
    std::vector<Register> arguments;
    Register destination;
};

struct IntegerNegationInstruction {
    Register operand;
    Register destination;
};

struct FloatNegationInstruction {
    Register operand;
    Register destination;
};

struct BitwiseNegationInstruction {
    Register operand;
    Register destination;
};

struct SubscriptInstruction {
    Register initial;
    Immediate size;
    Register index;
    Register destination;
};

struct IntegerTruncationInstruction {
    Register source;
    Register target;
};

struct FloatTruncationInstruction {
    Register source;
    Register target;
};

struct UnsignedExtensionInstruction {
    Register source;
    Register target;
};

struct SignedExtensionInstruction {
    Register source;
    Register target;
};

struct FloatExtensionInstruction {
    Register source;
    Register target;
};

struct UnsignedToFloatInstruction {
    Register source;
    Register target;
};

struct SignedToFloatInstruction {
    Register source;
    Register target;
};

struct FloatToUnsignedInstruction {
    Register source;
    Register target;
};

struct FloatToSignedInstruction {
    Register source;
    Register target;
};

struct MultiplicationInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct DivisionInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct ModuloInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct AdditionInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct SubtractionInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct LeftShiftInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct ArithmeticRightShiftInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct LogicalRightShiftInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct LessThanInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct LessThanOrEqualInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct GreaterThanInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct GreaterThanOrEqualInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct EqualInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct NotEqualInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct AndInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct XorInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct OrInstruction {
    std::variant<Register, Immediate> leftOperand;
    std::variant<Register, Immediate> rightOperand;
    Register destination;
};

struct UnconditionalBranch {
    std::string label;
};

struct ConditionalBranch {
    Register condition;
    std::string isNotZeroLabel;
    std::string isZeroLabel;
};

struct ReturnTerminator {
    std::optional<Register> value;
};

using Instruction = std::variant<
    Label,
    AllocationInstruction,
    AssignmentInstruction,
    StoreInstruction,
    LoadInstruction,
    FunctionCallInstruction,
    IntegerNegationInstruction,
    FloatNegationInstruction,
    BitwiseNegationInstruction,
    SubscriptInstruction,
    IntegerTruncationInstruction,
    FloatTruncationInstruction,
    UnsignedExtensionInstruction,
    SignedExtensionInstruction,
    FloatExtensionInstruction,
    UnsignedToFloatInstruction,
    SignedToFloatInstruction,
    FloatToUnsignedInstruction,
    FloatToSignedInstruction,
    MultiplicationInstruction,
    DivisionInstruction,
    ModuloInstruction,
    AdditionInstruction,
    SubtractionInstruction,
    LeftShiftInstruction,
    ArithmeticRightShiftInstruction,
    LogicalRightShiftInstruction,
    LessThanInstruction,
    LessThanOrEqualInstruction,
    GreaterThanInstruction,
    GreaterThanOrEqualInstruction,
    EqualInstruction,
    NotEqualInstruction,
    AndInstruction,
    XorInstruction,
    OrInstruction,
    UnconditionalBranch,
    ConditionalBranch,
    ReturnTerminator>;

struct BasicBlock {
    std::string label;
    std::vector<Instruction> commands;
    Instruction exit;
};

class Function {
private:
    std::string name;
    std::vector<Register> parameters;
    RegisterType returnType;
    std::vector<std::string> labels;
    std::map<std::string, BasicBlock> basicBlocks;

public:
    Function(std::string name, std::vector<Register> parameters, RegisterType returnType, std::vector<std::string> labels, std::map<std::string, BasicBlock> basicBlocks) : name(std::move(name)), parameters(std::move(parameters)), returnType(returnType), labels(std::move(labels)), basicBlocks(std::move(basicBlocks)) {}
    auto getStringRepresentation() -> std::string;
};

#endif
