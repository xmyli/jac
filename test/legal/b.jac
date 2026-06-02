function collatz(n: unsigned64) -> unsigned64 {
    let i: unsigned32 = 0u32;
    for (; i < 64u32; i += 1u32) {
        if (n % 2u64 == 0u64) {
            n /= 2u64;
        } else {
            n = 3u64*n + 1u64;
        }
    }
    return n;
}

function swap(a: *unsigned64, b: *unsigned64) {
    let temp: unsigned64 = *a;
    *a = *b;
    *b = temp;
}

function partition(arr: [1024]unsigned64, low: unsigned32, high: unsigned32) -> unsigned32 {
    let pivot: unsigned64 = arr[high];
    return 0u32;
}

function main() {
    let nums: [1024]unsigned64;
    let i: unsigned64 = 0u64;
    for (; i < sizeof(nums)/sizeof(nums[0]); i += 1u64) {
        nums[i] = collatz(i);
    }
}
