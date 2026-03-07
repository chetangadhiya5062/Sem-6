#include <stdio.h>
#include <stdlib.h>

void extendedEuclidean(int a, int b) {
    int s1 = 1, s2 = 0, t1 = 0, t2 = 1;
    int original_a = a, original_b = b;

    int capacity = 10;
    int count = 0;
    int (*table)[5] = malloc(capacity * sizeof(*table));
    if (!table) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("\nStep-wise Calculation Table:\n");
    printf("%-10s %-10s %-10s %-10s %-10s\n", "q", "r", "s", "t", "gcd");
    printf("-----------------------------------------------------------------\n");

    while (b != 0) {
        if (count >= capacity) {
            capacity *= 2;
            table = realloc(table, capacity * sizeof(*table));
            if (!table) {
                printf("Memory reallocation failed!\n");
                return;
            }
        }

        int q = a / b;
        int r = a % b;

        int s = s1 - q * s2;
        int t = t1 - q * t2;

        table[count][0] = q;
        table[count][1] = r;
        table[count][2] = s1;
        table[count][3] = t1;
        table[count][4] = a;

        count++;

        a = b;
        b = r;

        s1 = s2;
        s2 = s;

        t1 = t2;
        t2 = t;
    }

    for (int i = 0; i < count; i++) {
        printf("%-10d %-10d %-10d %-10d %-10d\n", table[i][0], table[i][1], table[i][2], table[i][3], table[i][4]);
    }
    free(table);

    printf("\nGCD of %d and %d is: %d\n", original_a, original_b, a);
    printf("Coefficients: s = %d, t = %d\n", s1, t1);

    if (a == 1) {
        int modInverse = (s1 % original_b + original_b) % original_b;
        printf("Multiplicative inverse of %d modulo %d is: %d\n", original_a, original_b, modInverse);
    } else {
        printf("Multiplicative inverse does not exist (GCD != 1).\n");
    }
}

int main() {
    int a, b;
    printf("Enter two integers: ");
    scanf("%d %d", &a, &b);

    extendedEuclidean(a, b);

    return 0;
}