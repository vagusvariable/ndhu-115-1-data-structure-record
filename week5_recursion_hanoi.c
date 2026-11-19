#include <stdio.h>
#include <stdlib.h>

// times: 2^n - 1
int moved = 0;
void hanoi(int n, char source, char auxiliary, char destination) {

    if (n == 1) {
        printf("Move sheet from %c to %c\n", source, destination);
        moved++;
    }
    else {
        hanoi(n-1, source, destination, auxiliary);
        hanoi(1, source, auxiliary, destination);
        hanoi(n-1, auxiliary, source, destination);
    }
}

int hanoi_with_count(int n, char source, char auxiliary, char destination) {
    if (n == 1) {
        printf("Move sheet from %c to %c\n", source, destination);
        return 1;
    }
    int moved = 0;

    moved += hanoi_with_count(n - 1, source, destination, auxiliary);
    printf("Move sheet from %c to %c\n", source, destination);
    moved++;
    moved += hanoi_with_count(n - 1, auxiliary, source, destination);
    return moved;
}

// geeksforgeeks
// A: from_rod, B: to_rod, C: aux_rod
void tower_of_hanoi(int n, char A, char B, char C) {
    if (n == 0) {
        return;
    }
    tower_of_hanoi(n - 1, A, C, B);
    printf("Dist %d moved from %c to %c\n", n, A, B);
    tower_of_hanoi(n - 1, C, B, A);
}

int main() {
    int n;

    printf("Please enter number of sheet: ");
    scanf("%d", &n);
    printf("\nTotal moved %d steps\n", hanoi_with_count(n, 'A', 'B', 'C'));
    return 0;
}