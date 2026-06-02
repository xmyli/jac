type structural A = (
    .value: [64]B
);

type structural B = (
    .value: *C
);

type structural C = (
    .value: A
);

type structural X = (
    .value: [64]Y
);

type structural Y = (
    .value: *Z
);

type structural Z = (
    .value: A
);

function main() {
    let a: A;
    let x: X;
    a = x;
    x = a;
}
