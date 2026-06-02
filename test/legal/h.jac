type structural A = (
    .value: [64]*X
);

type structural B = (
    .value: [64]*[64]boolean
);

type structural X = [64]boolean;

function main() {
    let a: A;
    let b: B;
    a = b;
    b = a;
}
