#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool is_prime(int num) {
    if (num < 2) return false;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return false;
    }
    return true;
}

int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int find_e(int phi) {
    for (int e = 2; e < phi; e++) {
        if (gcd(e, phi) == 1) {
            return e;
        }
    }
    return -1;
}

int mod_inverse(int e, int phi) {
    int t1 = 0, t2 = 1, r1 = phi, r2 = e;
    while (r2 > 0) {
        int quotient = r1 / r2;
        int temp = r1 - quotient * r2;
        r1 = r2;
        r2 = temp;
        temp = t1 - quotient * t2;
        t1 = t2;
        t2 = temp;
    }
    if (r1 == 1) {
        return (t1 + phi) % phi;
    }
    return -1;
}

long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

void rsa_encryption(int p, int q, int message) {
    int n = p * q;
    int phi = (p - 1) * (q - 1);
    int e = find_e(phi);
    if (e == -1) {
        printf("No valid e found. Exiting.\n");
        return;
    }
    int d = mod_inverse(e, phi);
    if (d == -1) {
        printf("No modular inverse found. Exiting.\n");
        return;
    }

    printf("Public Key (e, n): (%d, %d)\n", e, n);
    printf("Private Key (d, n): (%d, %d)\n", d, n);

    long long encrypted_message = mod_exp(message, e, n);
    printf("Encrypted message: %lld\n", encrypted_message);
    long long decrypted_message = mod_exp(encrypted_message, d, n);
    printf("Decrypted message: %lld\n", decrypted_message);
}

int main() {
    int *p = (int *)malloc(sizeof(int));
    int *q = (int *)malloc(sizeof(int));
    int *message = (int *)malloc(sizeof(int));

    if (!p || !q || !message) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    do {
        printf("Enter a prime number p: ");
        scanf("%d", p);
        if (!is_prime(*p)) {
            printf("Error: p is not a prime number. Please enter a prime number.\n");
        }
    } while (!is_prime(*p));

    do {
        printf("Enter a prime number q: ");
        scanf("%d", q);
        if (!is_prime(*q)) {
            printf("Error: q is not a prime number. Please enter a prime number.\n");
        }
    } while (!is_prime(*q));

    printf("Enter the message (as an integer) to encrypt: ");
    scanf("%d", message);

    rsa_encryption(*p, *q, *message);

    free(p);
    free(q);
    free(message);

    return 0;
}
