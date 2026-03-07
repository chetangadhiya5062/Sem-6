#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int is_prime(int n) {
    if (n < 2) return 0;
    if (n == 2 || n == 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return 0;
    }
    return 1;
}

int generate_prime(int bits) {
    int prime;
    do {
        prime = (rand() % (1 << bits)) | 1; 
    } while (prime % 4 != 3 || !is_prime(prime)); 
    return prime;
}

int gcd(int a, int b) {
    while (b) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

void blum_blum_shub(int seed, int n, int length) {
    int x = seed;
    printf("Generated Random Bits: ");
    for (int i = 0; i < length; i++) {
        x = (x * x) % n;
        printf("%d", x % 2); 
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int bits = 16;
    int p = generate_prime(bits);
    int q = generate_prime(bits);
    int n = p * q;

    int seed = rand() % (n - 1) + 1;
    while (gcd(seed, n) != 1) {
        seed = rand() % (n - 1) + 1;
    }

    int bit_length = 20;
    blum_blum_shub(seed, n, bit_length);

    return 0;
}
