#include <stdio.h>

int mod_pow(int base, int exp, int mod) {
    int result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

int mod_inv(int a, int mod) {
    return mod_pow(a, mod - 2, mod); 
}

int mod_sub(int a, int b, int mod) {
    return (a - b + mod) % mod;
}

int f(int x, int mod) {
    int a = 7 % mod;
    int b = 10 % mod;
    int c = 7 % mod;
    return (a * x % mod * x % mod + b * x % mod + c) % mod;
}

int reconstruct_secret(int x[], int y[], int k, int mod) {
    int secret = 0;
    for (int j = 0; j < k; ++j) {
        int numerator = 1;
        int denominator = 1;
        for (int m = 0; m < k; ++m) {
            if (m != j) {
                numerator = (numerator * mod_sub(0, x[m], mod)) % mod;
                denominator = (denominator * mod_sub(x[j], x[m], mod)) % mod;
            }
        }
        int lj = (numerator * mod_inv(denominator, mod)) % mod;
        secret = (secret + y[j] * lj % mod) % mod;
    }
    return secret;
}

int main() {
    int mod, threshold_k, total_n;
    printf("Enter modulus (prime number): ");
    scanf("%d", &mod);

    printf("Enter threshold (minimum shares required to reconstruct the secret): ");
    scanf("%d", &threshold_k);

    printf("Enter total number of shares to generate: ");
    scanf("%d", &total_n);

    printf("\nShamir's Secret Sharing Scheme: SSS(%d, %d)\n", threshold_k, total_n);
    printf("--------------------------------------------\n");

    int x_vals[total_n], y_vals[total_n];

    for (int x = 1; x <= total_n; ++x) {
        x_vals[x - 1] = x;
        y_vals[x - 1] = f(x, mod);
    }

    printf("Generated Shares:\n");
    for (int i = 0; i < total_n; ++i) {
        printf("(%d, %d)\n", x_vals[i], y_vals[i]);
    }

    int used_k;
    printf("\nEnter how many shares to use to reconstruct the secret (2 to %d): ", total_n);
    scanf("%d", &used_k);

    if (used_k < 2 || used_k > total_n) {
        printf("Invalid number of shares. Must be between 2 and %d.\n", total_n);
        return 1;
    }

    if (used_k < threshold_k || used_k > total_n) {
        printf("Invalid number of shares. Must greater than %d and less than %d.\n", threshold_k,total_n);
        return 1;
    }

    int selected_x[used_k];
    int selected_y[used_k];

    for (int i = 0; i < used_k; ++i) {
        selected_x[i] = x_vals[i];
        selected_y[i] = y_vals[i];
    }

    int secret = reconstruct_secret(selected_x, selected_y, used_k, mod);
    printf("\nReconstructed Secret (f(0)) using %d shares = %d\n", used_k, secret);

    if (used_k < threshold_k)
        printf("Warning: Only %d shares used, which is less than the threshold %d.\nThe reconstructed secret may be incorrect.\n", used_k, threshold_k);
    else
        printf("Sufficient shares used to accurately reconstruct the secret.\n");

    return 0;
}
