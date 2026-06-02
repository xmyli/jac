type structural T = (
    .x: float64,
    .y: float64
);

function operation(x: float64, y: float64, z: float64) -> float64 {
	return x * y * z;
}

function main() {
	let f;
	let continue;
    if (continue) {
		let (x, y, z);
		let i;
        let list: [1024]unsigned64;
        for (i = 0; i < sizeof(list); i += 1) {
			if (list[i] == 0) {
				continue = false;
			} else {
				list[i] += 1;
			}
		}

		f = operation(x, y, z);
	}
    let t: T;
    t.x = 0.1;
    t.y = 2;
    t.0 = 1;
    t.1 = 0.2;
}
