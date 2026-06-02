type structural StructuralType = (
    .integerValue: unsigned64,
    .floatValue: float64,
    .booleanValue: boolean,
    .structuralValue: XStructural,
    .nominalValue: XNominal,
    .structuralPointer: *XStructural,
    .nominalPointer: *XNominal,
    .structuralArray: [64]XStructural,
    .nominalArray: [64]XNominal,
    .recursive: *[64]*[64]*[64]StructuralType
);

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

type structural XStructural = (
    .fieldA: unsigned64,
    .fieldB: signed64,
    .fieldC: boolean
);

type nominal XNominal = (
    .fieldA: unsigned64,
    .fieldB: signed64,
    .fieldC: boolean
);

function main() {
    let structuralType: StructuralType;
    let nominalType: NominalType;
    nominalType = structuralType;

    let test: NominalType;
    test = nominalType;
}
