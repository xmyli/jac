type structural Vector100 = (
    .data: [100]float64
);

function dot(x: Vector100, y: Vector100) -> (.error: boolean, .value: Vector100) {
    let value: Vector100;
    let i: unsigned32 = 0u32;
    for (; i < 100u32; i+=1u32) {
        let sum: float64 = 0f64;
        let j: unsigned32 = 0u32;
        for (; i < 100u32; i+=1u32) {
            sum += x.data[i] * y.data[j];
        }
        value.data[i] = sum;
    }
    let result: (.error: boolean, .value: Vector100);
    result.error = false;
    result.value = value;
    return result;
}
