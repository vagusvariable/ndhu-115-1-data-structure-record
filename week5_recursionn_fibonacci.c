#include <stdio.h>

// recursion
int fib(int n) {
    // base case
    if (n == 0 || n == 1) {
        return n;
    }
    // recursive case
    else {
        return fib(n - 1) + fib(n - 2);
    }
}

// loop
int fib_loop(int n) {
    if (n == 0 || n == 1) {
        return n;
    }
    // F[i-2]
    int a = 0;
    // F[i-1]
    int b = 1;

    for (int i = 2; i < n; i++) {
        int temp = b;
        // F[i]
        b = a + b;
        // F[i-1]
        a = temp;
    }
    return b;
}

int main() {
    // look table
    int fib[20];

    fib[0] = 0;
    fib[1] = 1;
    // O(n)
    for (int i = 2; i < 20; i++) {
        fib[i] = fib[i-1] + fib[i-2];
    }
    return 0;
}