function factorial(n: unsigned64) -> unsigned64 {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n-1);
    }
}

function fibonacci(n: unsigned64) -> unsigned64 {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return fibonacci(n-1) + fibonacci(n-2);
    }
}

function atoi(string: *unsigned8) -> unsigned64 {
    let integer = 0;
    let i: unsigned64;
    for (i = 0; string[i] != 0; i += 1) {
        if (string[i] >= 48 && string[i] <= 57) {
            integer = integer * 10 + (string[i] as unsigned64 - 48);
        } else {
            return integer;
        }
    }
    return integer;
}

function itoa(integer: unsigned64) -> *unsigned8 {
    let string = alloc(64);
    let stringCopy = string + 63;
    while (integer > 0) {
        *stringCopy = '0' + (integer % 10) as unsigned8;
        stringCopy -= 1;
        integer %= 10;
    }
    return string;
}

function main() {
    let string = alloc(64);
    let stringCopy = string;
    let character = read(0);
    while (character != 0 && (stringCopy - string) < 64) {
        *stringCopy = character;
        stringCopy += 1;
        character = read(0);
    }
    let integer = atoi(string);
    let result1 = itoa(factorial(integer));
    let result2 = itoa(fibonacci(integer));
}
