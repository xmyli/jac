type structural NodeA = (
    .data: unsigned64,
    .next: *NodeB
);

type structural NodeB = (
    .data: float64,
    .next: *NodeC
);

type structural NodeC = (
    .data: boolean,
    .next: *NodeA
);
