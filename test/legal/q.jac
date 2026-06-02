type structural Vector = (
    .x: float64,
    .y: float64
);

function dot(a: Vector, b: Vector) -> (.error: boolean, .result: float64) {
    return (false, (a.x * b.x) + (a.y * b.y));
}

function main() {
//    let (a, b);
//    let c = dot(a, b);
    let a;
    let b;
    let c;
    c = dot(a, b);
}
