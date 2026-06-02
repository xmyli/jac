type structural UntaggedTuple = (unsigned64, float64, boolean);

type structural TaggedTuple = (
    .first: unsigned64,
    .second: float64,
    .third: boolean
);

function main() {
    let untagged: UntaggedTuple;
    untagged.0 = 42 as unsigned64;
    untagged.1 = 3.14 as float64;
    untagged.2 = true;

    let tagged: TaggedTuple;
    tagged.first = 69 as unsigned64;
    tagged.second = 2.7 as float64;
    tagged.third = false;
}
