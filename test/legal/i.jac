type structural Root1 = (
    .left: *LeftA1,
    .right: *RightA1
);

type structural LeftA1 = (
    .value: LeftB1
);

type structural RightA1 = (
    .value: RightB1
);

type structural LeftB1 = (
    .value: *LeftC1
);

type structural RightB1 = (
    .value: *RightB1
);

type structural LeftC1 = (
    .value: LeftA1
);

type structural RightC1 = (
    .value: RightA1
);

type structural Root2 = (
    .left: *LeftA2,
    .right: *RightA2
);

type structural LeftA2 = (
    .value: LeftB2
);

type structural RightA2 = (
    .value: RightB2
);

type structural LeftB2 = (
    .value: *LeftC2
);

type structural RightB2 = (
    .value: *RightB2
);

type structural LeftC2 = (
    .value: LeftA2
);

type structural RightC2 = (
    .value: RightA2
);

function main() {
    let root1: Root1;
    let root2: Root2;
    root1 = root2;
    root2 = root1;
}
