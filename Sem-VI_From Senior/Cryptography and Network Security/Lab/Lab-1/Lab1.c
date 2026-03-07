#include <stdio.h>
#include <string.h>

#define MAX_KEY_LEN 11
#define MAX_TEXT_LEN 9

int P10[] = {3, 5, 2, 7, 4, 10, 1, 9, 8, 6};
int P8[] = {6, 3, 7, 4, 8, 5, 10, 9};
int EP[] = {4, 1, 2, 3, 2, 3, 4, 1};
int P4[] = {2, 4, 3, 1};

int S0[4][4] = {{1, 0, 3, 2}, {3, 2, 1, 0}, {0, 2, 1, 3}, {3, 1, 3, 2}};
int S1[4][4] = {{0, 1, 2, 3}, {2, 0, 1, 3}, {3, 0, 1, 0}, {2, 1, 0, 3}};

int IP[] = {2, 6, 3, 1, 4, 8, 5, 7};
int IPI[] = {4, 1, 3, 5, 7, 2, 8, 6};

void permute(int* input, int* output, int* table, int size) {
    for (int i = 0; i < size; i++) {
        output[i] = input[table[i] - 1];
    }
}

void left_shift(int* input, int* output, int shifts) {
    for (int i = 0; i < 5; i++) {
        output[i] = input[(i + shifts) % 5];
    }
}

void s_box(int* bits, int box[4][4], int* output) {
    int row = bits[0] * 2 + bits[3];
    int col = bits[1] * 2 + bits[2];
    int value = box[row][col];
    output[0] = (value >> 1) & 1;
    output[1] = value & 1;
}

void f_function(int* right, int* subkey, int* output) {
    int expanded[8], xored[8];
    permute(right, expanded, EP, 8);
    for (int i = 0; i < 8; i++) {
        xored[i] = expanded[i] ^ subkey[i];
    }
    int left[4], right_sbox[4];
    for (int i = 0; i < 4; i++) {
        left[i] = xored[i];
        right_sbox[i] = xored[i + 4];
    }
    int left_sbox[2], right_sbox_output[2];
    s_box(left, S0, left_sbox);
    s_box(right_sbox, S1, right_sbox_output);
    int combined[4] = {left_sbox[0], left_sbox[1], right_sbox_output[0], right_sbox_output[1]};
    permute(combined, output, P4, 4);
}

void generate_keys(int* key, int* K1, int* K2) {
    int permuted_key[10];
    permute(key, permuted_key, P10, 10);
    int left[5], right[5];
    for (int i = 0; i < 5; i++) {
        left[i] = permuted_key[i];
        right[i] = permuted_key[i + 5];
    }
    int left_shifted[5], right_shifted[5];
    left_shift(left, left_shifted, 1);
    left_shift(right, right_shifted, 1);
    int combined[10];
    for (int i = 0; i < 5; i++) {
        combined[i] = left_shifted[i];
        combined[i + 5] = right_shifted[i];
    }
    permute(combined, K1, P8, 8);
    left_shift(left_shifted, left, 2);
    left_shift(right_shifted, right, 2);
    for (int i = 0; i < 5; i++) {
        combined[i] = left[i];
        combined[i + 5] = right[i];
    }
    permute(combined, K2, P8, 8);
}

void encrypt_decrypt(int* input, int* K1, int* K2, const char* mode, int* output) {
    int IP_output[8];
    permute(input, IP_output, IP, 8);
    int left[4], right[4];
    for (int i = 0; i < 4; i++) {
        left[i] = IP_output[i];
        right[i] = IP_output[i + 4];
    }
    int f_output[4];
    int* subkey = (strcmp(mode, "encrypt") == 0) ? K1 : K2;
    f_function(right, subkey, f_output);
    for (int i = 0; i < 4; i++) {
        left[i] = left[i] ^ f_output[i];
    }
    int temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = left[i];
        left[i] = right[i];
        right[i] = temp[i];
    }
    subkey = (strcmp(mode, "encrypt") == 0) ? K2 : K1;
    f_function(right, subkey, f_output);
    for (int i = 0; i < 4; i++) {
        left[i] = left[i] ^ f_output[i];
    }
    int combined[8] = {left[0], left[1], left[2], left[3], right[0], right[1], right[2], right[3]};
    permute(combined, output, IPI, 8);
}

void print_binary(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d", arr[i]);
    }
    printf("\n");
}

int main() {
    char key_str[MAX_KEY_LEN], pt_str[MAX_TEXT_LEN];
    int key[MAX_KEY_LEN], pt[MAX_TEXT_LEN], ct[MAX_TEXT_LEN], decrypted[MAX_TEXT_LEN];
    printf("Kartik Akbari\n22BCP255\n");
    printf("Enter a 10-bit key: ");
    scanf("%s", key_str);
    printf("Enter an 8-bit plaintext : ");
    scanf("%s", pt_str);
    for (int i = 0; i < 10; i++) {
        key[i] = key_str[i] - '0';
    }
    for (int i = 0; i < 8; i++) {
        pt[i] = pt_str[i] - '0';
    }
    int K1[8], K2[8];
    generate_keys(key, K1, K2);
    encrypt_decrypt(pt, K1, K2, "encrypt", ct);
    printf("Ciphertext: ");
    print_binary(ct, 8);
    encrypt_decrypt(ct, K1, K2, "decrypt", decrypted);
    printf("Decrypted plaintext: ");
    print_binary(decrypted, 8);
    return 0;
}
