# jac

A compiler front-end for a C-like statically-typed procedural language written in C++

### Features
- Type Checking
- Type Inference
- Detailed Error Messages

### Usage
1. If clang is installed, `make build/jac` will build the binary and output to `build/`.
2. The `CC` variable in `Makefile` can be changed to use a different compiler such as g++.
3. The executable can be run directly, with a source code file as argument. This will compile the program and write the intermediate representation to standard output.

### Example

##### Source Code
```
function factorial(n: unsigned64) -> unsigned64 {
    if ((n == 0u64)) {
        return 1u64;
    } else {
        return (n * factorial((n - 1u64)));
    }
}
```

##### Abstract Syntax Tree
```
└─FunctionDeclaration
  ├─Identifier ("factorial")
  ├─ParameterList
  │ └─Parameter
  │   ├─Identifier ("n")
  │   └─IntegerType (unsigned64)
  ├─IntegerType (unsigned64)
  └─StatementList
    └─IfStatement
      ├─EqualExpression: boolean
      │ ├─IdentifierExpression: unsigned64
      │ │ └─Identifier ("n")
      │ └─LiteralExpression: unsigned64
      │   └─IntegerLiteral (0u64)
      ├─BlockStatement
      │ └─StatementList
      │   └─ReturnStatement
      │     └─LiteralExpression: unsigned64
      │       └─IntegerLiteral (1u64)
      └─BlockStatement
        └─StatementList
          └─ReturnStatement
            └─MultiplicationExpression: unsigned64
              ├─IdentifierExpression: unsigned64
              │ └─Identifier ("n")
              └─FunctionCallExpression: unsigned64
                ├─Identifier ("factorial")
                └─ExpressionList: unsigned64
                  └─SubtractionExpression: unsigned64
                    ├─IdentifierExpression: unsigned64
                    │ └─Identifier ("n")
                    └─LiteralExpression: unsigned64
                      └─IntegerLiteral (1u64)
```

##### Intermediate Representation
```
fn factorial(%n_0_1:*) -> i64:
    _entry:
        %38:i64 = load %n_0_1:*
        %39:i64 = 0:i64
        %40:i8 = equal %38:i64 %39:i64
        conditional_branch %40:i8 conditional_then_1 conditional_else_1
    conditional_then_1:
        %41:i64 = 1:i64
        return %41:i64
    conditional_else_1:
        %42:i64 = load %n_0_1:*
        %43:i64 = load %n_0_1:*
        %44:i64 = 1:i64
        %45:i64 = subtract %43:i64 %44:i64
        %46:i64 = call factorial(%45:i64)
        %47:i64 = multiply %42:i64 %46:i64
        return %47:i64
```

### Syntax

For more detailed examples, refer to the tests in `test/`.

##### Literals
- Integer Literals
	- `100u64`: Unsigned 64-bit integer
	- `100u32`: Unsigned 32-bit integer
	- `100u16`: Unsigned 16-bit integer
	- `100u8`: Unsigned 8-bit integer
	- `-100s64`: Signed 64-bit integer
	- `-100s32`: Signed 32-bit integer
	- `-100s16`: Signed 16-bit integer
	- `-100s8`: Signed 8-bit integer
- Float Literals
	- `3.14f64`: 64-bit float
	- `3.14f32`: 32-bit float
- Boolean
	- `true` and `false`
- Character
	- `'a'`, `'b'`, `'c'`
- String
	- `"Hello, World!"`

##### Built-In Types
- Integer
	- `unsigned64`
	- `unsigned32`
	- `unsigned16`
	- `unsigned8`
	- `signed64`
	- `signed32`
	- `signed16`
	- `signed8`
- Float
	- `float64`
	- `float32`
- Boolean
	- `boolean`
- Pointer
	- `*TypeName`
- Array
	- `[arraySize]elementType`
- Tuples
	- `(.label1: value1, .label2: value2, .label3: value3)`
	- `(value1, value2, value3)`

##### User-Defined Types
Untagged "Structural" Types
```
type structural UntaggedTuple = (
	unsigned64,
	float64,
	boolean
);
```

Tagged "Structural" Types
```
type structural TaggedTuple = (
    .first: unsigned64,
    .second: float64,
    .third: boolean
);
```

"Nominal" Types
```
type nominal NominalType = (
    .integerValue: unsigned64,
    .floatValue: float64,
    .booleanValue: boolean,
    .structuralValue: XStructural,
    .nominalValue: XNominal,
    .structuralPointer: *XStructural,
    .nominalPointer: *XNominal,
    .structuralArray: [64]XStructural,
    .nominalArray: [64]XNominal,
    .recursive: *[64]*[64]*[64]NominalType
);
```

##### Functions
```
function collatz(n: unsigned64) -> unsigned64 {
    let i: unsigned32 = 0u32;
    for (; i < 64u32; i += 1u32) {
        if (n % 2u64 == 0u64) {
            n /= 2u64;
        } else {
            n = 3u64*n + 1u64;
        }
    }
    return n;
}

function main() {
    let nums: [1024]unsigned64;
    let i: unsigned64 = 0u64;
    for (; i < sizeof(nums)/sizeof(nums[0]); i += 1u64) {
        nums[i] = collatz(i);
    }
}
```

##### Casting
`as` keyword
```
let variable32: unsigned32;
let variable64 = variable32 as unsigned64;
```

##### Size Operator
`sizeof` keyword
```
let variable: unsigned64;
let variableSize = sizeof(variable);
```
