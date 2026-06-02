type structural StructuralTuple = (
    .first: unsigned64,
    .second: float64,
    .third: boolean
);

type nominal NominalTuple = (
    .first: unsigned64,
    .second: float64,
    .third: boolean
);

function main() {
    let (a, b, c) = (42u64, 3.14f64, true);
    
    let structuralTuple: StructuralTuple;
    let (i, j, k) = structuralTuple;

    let nominalTuple: NominalTuple;
    let (x, y, z) = nominalTuple;

    let integer: unsigned64;
    let float: float64;
    let bool: boolean;

    integer = a;
    integer = i;
    integer = x;
    
    float = b;
    float = j;
    float = y;

    bool = c;
    bool = k;
    bool = z;
}
