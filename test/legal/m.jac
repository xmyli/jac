type structural X1 = (
    .value: [2]boolean
);

type structural X2 = (
    .value: [2]boolean
);

function main() {
    let x: [3]unsigned64 = [420u64, 69u64, 13u64];
    let y: [1]float64 = [3.14f64];
    let z1: [5]X1 = [([true, false],), ([true, false],), ([true, false],), ([true, false],), ([true, false],)];
    let z2: [5]X2 = [([true, false],), ([true, false],), ([true, false],), ([true, false],), ([true, false],)];
}
