function main() {
    let string = alloc(1024);
    let filename = "file.txt";
    let file = open(&filename[0]);
    let next = read(file);
    let temp = string;
    while (next != 0) {
        *temp = next;
        temp += 1;
        next = read(file);
    }

    temp = string;
    while (*temp != 0) {
        write(*temp, 0);
        temp += 1;
    }

    close(file);
    dealloc(string);
}
