#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int isPrime(long long num)
{
    if (num < 2)
        return 0;
    if (num == 2 || num == 3)
        return 1;
    if (num % 2 == 0)
        return 0;
    for (long long i = 3; i <= sqrt(num); i += 2)
    {
        if (num % i == 0)
            return 0;
    }
    return 1;
}

long long modExp(long long base, long long exponent, long long mod)
{
    long long result = 1;
    base %= mod;
    while (exponent > 0)
    {
        if (exponent % 2 == 1)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exponent /= 2;
    }
    return result;
}

long long getRandom(long long min, long long max)
{
    return min + rand() % (max - min + 1);
}

int main()
{
    srand(time(0));

    long long p, x;
    do
    {
        printf("Enter a prime number p: ");
        scanf("%lld", &p);
        if (!isPrime(p))
            printf("Error: p must be a prime number! Try again.\n");
    } while (!isPrime(p));

    do
    {
        printf("Enter a private key x (1 <= x <= %lld): ", p - 2);
        scanf("%lld", &x);
        if (x < 1 || x > p - 2)
            printf("Error: x must be in range [1, %lld]. Try again.\n", p - 2);
    } while (x < 1 || x > p - 2);

    long long g = 11, y = modExp(g, x, p);
    printf("Public Key: (p=%lld, g=%lld, y=%lld)\n", p, g, y);
    printf("Private Key: x=%lld\n", x);

    long long message;
    do
    {
        printf("Enter the message (as an integer < p): ");
        scanf("%lld", &message);
        if (message >= p)
            printf("Error: Message must be smaller than p! Try again.\n");
    } while (message >= p);

    long long k = getRandom(1, p - 2), a = modExp(g, k, p);
    long long b = (modExp(y, k, p) * message) % p;

    printf("Ciphertext: (a=%lld, b=%lld)\n", a, b);

    long long s = modExp(a, x, p), s_inv = modExp(s, p - 2, p);
    long long decryptedMessage = (b * s_inv) % p;

    printf("Decrypted Message: %lld\n", decryptedMessage);

    return 0;
}
