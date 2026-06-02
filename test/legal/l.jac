type nominal Tuple = (
    .value1: unsigned64,
    .value2: float64,
    .value3: boolean,
    .value4: SubTuple,
    .value5: SubTuple
);

type structural SubTuple = (
    .value1: unsigned64,
    .value2: float64,
    .value3: boolean
);

type nominal SingleTuple = (
    .value: unsigned64
);

function main() {
    let a: Tuple = (42u64, 3.14f64, true, (37u64, 2.7f64, false), (69u64, 1.3f64, true));
    let b: SingleTuple = (13u64,);
}
