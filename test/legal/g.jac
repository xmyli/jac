type structural A = (
    .value: *[64]*A
);

type structural B = (
    .value: *[64]*B
);

function main() {
    let a: A;
    let b: B;
    a = b;
    b = a;
}
