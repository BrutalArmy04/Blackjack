int cmmdcRec(int a, int b) {
    if (b == 0) {
        return a;
    }
    return cmmdcRec(b, a % b);
}

int max(int a, int b) {
    if (a < b) return b;
    return a;
}

int min(int a, int b) {
    if (a < b) return a;
    return b;
}

int increment(int number) {
    if (number < 5) {
        number += 1;
    }
    else if (number < 50) {
        number += 5;
    }
    else if (number < 100) {
        number += 10;
    }
    else if (number < 500) {
        number += 50;
    }
    return number;
}

int decrement(int number) {
    if (number > 500) {
        number -= 50;
    }
    else if (number > 100) {
        number -= 50;
    }
    else if (number > 50) {
        number -= 10;
    }
    else if (number > 5) {
        number -= 5;
    }
    else if (number > 0) {
        number -= 1;
    }
    return number;
}