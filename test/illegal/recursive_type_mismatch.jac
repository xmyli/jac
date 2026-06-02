type structural A = (
    .value: [64]*X
);

type structural X = (
    .value: [64]*A
);

type structural B = (
    .value: [64]*Y
);

type structural Y = (
    .value: [64]*Y
);

function main() {
    let a: A;
    let b: B;
    a = b;
    b = a;
}
