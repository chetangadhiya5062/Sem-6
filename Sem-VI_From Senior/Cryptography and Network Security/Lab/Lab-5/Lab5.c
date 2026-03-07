#include <stdio.h>
#include <stdlib.h>

int is_Prime(int num) {
    if (num < 2) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int compute_GCD(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int modular_Exponentiation(int base, int exponent, int modulus) {
    int result = 1;
    base %= modulus;
    while (exponent > 0) {
        if (exponent % 2 == 1)
            result = (result * base) % modulus;
        exponent /= 2;
        base = (base * base) % modulus;
    }
    return result;
}

int modular_Inverse(int value, int modulus) {
    int original = modulus, quotient, temp;
    int x0 = 0, x1 = 1;

    if (modulus == 1) return 0;

    while (value > 1) {
        quotient = value / modulus;
        temp = modulus;
        modulus = value % modulus;
        value = temp;

        temp = x0;
        x0 = x1 - quotient * x0;
        x1 = temp;
    }

    return (x1 < 0) ? x1 + original : x1;
}

void chosen_Ciphertext_Attack(int *p, int *q, int *e, int *C, int *r) {
    int n = (*p) * (*q);
    int phi = (*p - 1) * (*q - 1);
    int d = modular_Inverse(*e, phi);

    if (d == 0) {
        printf("Error: Unable to compute private exponent.\n");
        return;
    }

    printf("Computed private exponent (d): %d\n", d);

    if (*r <= 1 || *r >= n || compute_GCD(*r, n) != 1) {
        printf("Error: Random number must be in range (1, n) and coprime with n.\n");
        return;
    }

    int encrypted_r = modular_Exponentiation(*r, *e, n);
    int modified_C = (*C * encrypted_r) % n;
    int decrypted_Value = modular_Exponentiation(modified_C, d, n);
    int inverse_r = modular_Inverse(*r, n);

    if (inverse_r == 0) {
        printf("Error: Modular inverse of r does not exist. Choose a different r.\n");
        return;
    }

    int recovered_M = (decrypted_Value * inverse_r) % n;
    printf("Recovered plaintext (M): %d\n", recovered_M);
}

int main() {
    int *p = (int *)malloc(sizeof(int));
    int *q = (int *)malloc(sizeof(int));
    int *e = (int *)malloc(sizeof(int));
    int *C = (int *)malloc(sizeof(int));
    int *r = (int *)malloc(sizeof(int));

    if (!p || !q || !e || !C || !r) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    do {
        printf("Enter prime number p: ");
        scanf("%d", p);
        if (!is_Prime(*p)) {
            printf("Error: p must be a prime number.\n");
        }
    } while (!is_Prime(*p));

    do {
        printf("Enter prime number q: ");
        scanf("%d", q);
        if (!is_Prime(*q)) {
            printf("Error: q must be a prime number.\n");
        }
    } while (!is_Prime(*q));

    printf("Enter public exponent e: ");
    scanf("%d", e);
    printf("Enter ciphertext C: ");
    scanf("%d", C);

    int n = (*p) * (*q);

    do {
        printf("Enter random number r: ");
        scanf("%d", r);
        if (*r <= 1 || *r >= n || compute_GCD(*r, n) != 1) {
            printf("Error: r must be in range (1, %d) and coprime with %d.\n", n, n);
        }
    } while (*r <= 1 || *r >= n || compute_GCD(*r, n) != 1);

    chosen_Ciphertext_Attack(p, q, e, C, r);

    free(p);
    free(q);
    free(e);
    free(C);
    free(r);

    return 0;
}
