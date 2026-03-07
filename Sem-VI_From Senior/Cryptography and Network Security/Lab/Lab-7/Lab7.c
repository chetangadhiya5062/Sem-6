#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MODULO(a, b) (((a) % (b) + (b)) % (b))

int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) 
            result = (result * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

int mod_inverse(int a, int m) {
    int m0 = m, t, q;
    int x0 = 0, x1 = 1;
    if (m == 1) return 0;
    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m, a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }
    return (x1 + m0) % m0;
}

int simple_hash(const char *message, int p) {
    int hash = 0;
    for (int i = 0; message[i] != '\0'; i++) {
        hash = (hash + message[i]) % p;
    }
    return hash;
}

int main() {
    srand(time(0));
    int p = 467, g = 2; 
    int x = rand() % (p - 2) + 1; 
    int y = mod_exp(g, x, p); 

    printf("Public Key (p, g, y): %d, %d, %d\n", p, g, y);
    printf("Private Key (x): %d\n", x);

    char message[256];
    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0;

    int hash = simple_hash(message, p);
    printf("Hash: %d\n", hash);

    int k;
    do {
        k = rand() % (p - 2) + 1;
    } while (gcd(k, p - 1) != 1);

    int r = mod_exp(g, k, p);
    int k_inv = mod_inverse(k, p - 1);
    int s = MODULO((hash - x * r) * k_inv, p - 1);

    printf("Signature (r, s): %d, %d\n", r, s);

    int v1 = mod_exp(g, hash, p);
    int v2 = (mod_exp(y, r, p) * mod_exp(r, s, p)) % p;
    
    if (v1 == v2)
        printf("Signature is VALID!\n");
    else
        printf("Signature is INVALID!\n");
    
    return 0;
}