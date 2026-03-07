#include <stdio.h>
#include <string.h>
#include <windows.h>

unsigned char sdes_encrypt(unsigned char plaintext, unsigned short key) {
    return (plaintext ^ (key & 0xFF));
}

unsigned char sdes_decrypt(unsigned char ciphertext, unsigned short key) {
    return (ciphertext ^ (key & 0xFF));
}

unsigned char binary_input_to_decimal(const char *binary) {
    unsigned char result = 0;
    for (int i = 0; binary[i] != '\0'; i++) {
        result = (result << 1) | (binary[i] - '0');
    }
    return result;
}

unsigned short binary_input_to_decimal_10bit(const char *binary) {
    unsigned short result = 0;
    for (int i = 0; binary[i] != '\0'; i++) {
        result = (result << 1) | (binary[i] - '0');
    }
    return result;
}

void decimal_to_binary(unsigned short value, char *binary, int size) {
    for (int i = size - 1; i >= 0; i--) {
        binary[i] = (value & 1) + '0';
        value >>= 1;
    }
    binary[size] = '\0';
}

void generate_sdes_key(unsigned short *key) {
    *key = rand() % 1024;
}

int main() {
    char plaintext_input[9], ciphertext_input[9];
    unsigned char plaintext, ciphertext;
    unsigned short key;
    char binary_key[11];

    LARGE_INTEGER start_time, end_time, frequency;
    double time_taken;

    printf("Enter plaintext (8-bit binary): ");
    scanf("%8s", plaintext_input);
    plaintext = binary_input_to_decimal(plaintext_input);

    printf("Enter ciphertext (8-bit binary): ");
    scanf("%8s", ciphertext_input);
    ciphertext = binary_input_to_decimal(ciphertext_input);

    QueryPerformanceFrequency(&frequency);
    
    QueryPerformanceCounter(&start_time);

    printf("Starting brute force attack...\n");

    generate_sdes_key(&key);
    printf("Generated Key: 0x%03X\n", key);

    int checked_keys = 0;

    for (unsigned short test_key = 0; test_key <= 0x3FF; test_key++) {
        unsigned char test_ciphertext = sdes_encrypt(plaintext, test_key);
        checked_keys++;

        printf("Checked Key: 0x%03X\n", test_key);  

        if (test_ciphertext == ciphertext) {
            decimal_to_binary(test_key, binary_key, 10);
            printf("Key Found: 0x%03X (Binary: %s)\n", test_key, binary_key);
            printf("Verified Decryption: %s\n", 
                   sdes_decrypt(ciphertext, test_key) == plaintext ? "Successful" : "Failed");

            QueryPerformanceCounter(&end_time);
            time_taken = (double)(end_time.QuadPart - start_time.QuadPart) / frequency.QuadPart * 1000000.0;
            printf("Time taken: %.2f microseconds\n", time_taken);
            return 0;
        }
    }

    QueryPerformanceCounter(&end_time);
    time_taken = (double)(end_time.QuadPart - start_time.QuadPart) / frequency.QuadPart * 1000000.0;
    printf("No valid key found.\n");
    printf("Time taken: %.2f microseconds\n", time_taken);
    printf("Total checked keys: %d\n", checked_keys);  

    return 0;
}
