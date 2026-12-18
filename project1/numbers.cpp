/*
 * numbers.cpp
 * COMP 205 - Project 1: Number Analyzer and Bit Calculator
 *
 * Definitions of the computation functions declared in numbers.h.
 * None of these functions reads input or prints anything.
 */
#include "numbers.h"

/*
 * magnitude - absolute value of an int, computed safely.
 *   (-INT_MIN does not fit in an int, so the result is returned as unsigned.)
 * Parameters: n - any int
 * Returns   : |n| as an unsigned int
 */
unsigned int magnitude(int n)
{
    return (n < 0) ? 0u - (unsigned int)n : (unsigned int)n;
}

/*
 * is_even - checks whether n is even.
 * Parameters: n - any int (negative values work too)
 * Returns   : 1 if n is even, 0 if n is odd
 */
int is_even(int n)
{
    return (n % 2 == 0) ? 1 : 0;
}

/*
 * is_prime - checks whether n is a prime number using trial division
 *            by odd numbers up to sqrt(n).
 * Parameters: n - any int (values below 2 are never prime)
 * Returns   : 1 if n is prime, 0 otherwise
 */
int is_prime(int n)
{
    int i;
    int prime = 1;

    if (n < 2)
        return 0;
    if (n < 4)              /* 2 and 3 */
        return 1;
    if (n % 2 == 0)
        return 0;

    /* i <= n / i is the same as i * i <= n, but it cannot overflow */
    for (i = 3; i <= n / i; i += 2) {
        if (n % i == 0) {
            prime = 0;
            break;          /* a divisor was found, no need to keep looking */
        }
    }
    return prime;
}

/*
 * is_perfect - checks whether n is a perfect number, i.e. equal to the sum
 *              of its proper divisors (6 = 1 + 2 + 3, 28 = 1 + 2 + 4 + 7 + 14).
 *              Divisors are collected in pairs (i, n / i) up to sqrt(n).
 * Parameters: n - any int (values below 2 are never perfect)
 * Returns   : 1 if n is perfect, 0 otherwise
 */
int is_perfect(int n)
{
    long long sum = 1;      /* 1 divides every n >= 2; long long avoids overflow */
    int i;

    if (n < 2)
        return 0;

    for (i = 2; i <= n / i; i++) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i)  /* do not count the square root twice */
                sum += n / i;
        }
    }
    return (sum == n) ? 1 : 0;
}

/*
 * is_palindrome - checks whether the decimal digits of |n| read the same
 *                 forwards and backwards (e.g. 12321). The digits are stored
 *                 in an array and compared from both ends with two indices.
 * Parameters: n - any int (the sign is ignored)
 * Returns   : 1 if |n| is a palindrome, 0 otherwise
 */
int is_palindrome(int n)
{
    int digits[MAX_DEC_DIGITS];
    int len = 0;
    int i, j;
    unsigned int m = magnitude(n);

    do {
        digits[len++] = (int)(m % 10);
        m /= 10;
    } while (m != 0 && len < MAX_DEC_DIGITS);

    /* comma operator: i walks forward and j walks backward in one loop */
    for (i = 0, j = len - 1; i < j; i++, j--) {
        if (digits[i] != digits[j])
            return 0;
    }
    return 1;
}

/*
 * count_digits - number of decimal digits of |n| (0 has one digit).
 * Parameters: n - any int (the sign is ignored)
 * Returns   : digit count, between 1 and 10
 */
int count_digits(int n)
{
    unsigned int m = magnitude(n);
    int count = 0;

    do {
        count++;
        m /= 10;
    } while (m != 0);
    return count;
}

/*
 * digit_sum - sum of the decimal digits of |n| (e.g. 202 -> 4).
 * Parameters: n - any int (the sign is ignored)
 * Returns   : the digit sum
 */
int digit_sum(int n)
{
    unsigned int m = magnitude(n);
    int sum = 0;

    while (m != 0) {
        sum += (int)(m % 10);
        m /= 10;
    }
    return sum;
}

/*
 * to_binary - writes n in base 2 without leading zeros (0 -> "0").
 *             Each bit is obtained ONLY with >> and &: (n >> i) & 1.
 * Parameters: n        - the value to convert
 *             out      - destination character array
 *             out_size - size of out in bytes (BASE_STR_SIZE is enough)
 * Returns   : nothing; out holds a '\0'-terminated string
 */
void to_binary(unsigned int n, char *out, int out_size)
{
    int top = UINT_BITS - 1;
    int i;
    int k = 0;

    if (out_size <= 0)
        return;

    /* skip leading zeros: find the highest bit that is 1 */
    while (top > 0 && ((n >> top) & 1u) == 0)
        top--;

    for (i = top; i >= 0 && k < out_size - 1; i--)
        out[k++] = ((n >> i) & 1u) ? '1' : '0';
    out[k] = '\0';
}

/*
 * to_binary_grouped - writes all 32 bits of n, most significant first,
 *                     with a space after every 8 bits for readability
 *                     (e.g. "00000000 00000000 00000000 11001010").
 * Parameters: n        - the value (signed values are passed as their bit pattern)
 *             out      - destination character array
 *             out_size - size of out in bytes (BIN_STR_SIZE is enough)
 * Returns   : nothing; out holds a '\0'-terminated string
 */
void to_binary_grouped(unsigned int n, char *out, int out_size)
{
    int i;
    int k = 0;

    if (out_size <= 0)
        return;

    for (i = UINT_BITS - 1; i >= 0 && k < out_size - 1; i--) {
        out[k++] = ((n >> i) & 1u) ? '1' : '0';
        if (i % 8 == 0 && i != 0 && k < out_size - 1)
            out[k++] = ' ';
    }
    out[k] = '\0';
}

/*
 * to_base_pow2 - writes n in base 2^bits_per_digit (3 -> octal, 4 -> hex)
 *                without leading zeros. The lowest digit is n & mask; then
 *                n is shifted right by bits_per_digit to reach the next digit.
 * Parameters: n              - the value to convert
 *             bits_per_digit - 1 (binary), 3 (octal) or 4 (hexadecimal)
 *             out            - destination character array
 *             out_size       - size of out in bytes (BASE_STR_SIZE is enough)
 * Returns   : nothing; out holds a '\0'-terminated string
 */
void to_base_pow2(unsigned int n, int bits_per_digit, char *out, int out_size)
{
    const char symbols[] = "0123456789ABCDEF";
    char reversed[BASE_STR_SIZE];
    unsigned int mask;
    int len = 0;
    int i, j;

    if (out_size <= 0)
        return;
    if (bits_per_digit < 1 || bits_per_digit > 4) {
        out[0] = '\0';
        return;
    }
    mask = (1u << bits_per_digit) - 1u;   /* 3 bits -> 111 (7), 4 bits -> 1111 (15) */

    /* digits come out from least to most significant */
    do {
        reversed[len++] = symbols[n & mask];
        n = n >> bits_per_digit;
    } while (n != 0 && len < BASE_STR_SIZE - 1);

    /* copy them back in the correct order */
    for (i = 0, j = len - 1; j >= 0 && i < out_size - 1; i++, j--)
        out[i] = reversed[j];
    out[i] = '\0';
}

/*
 * count_ones - counts the 1 bits in x (population count) by testing the
 *              lowest bit and shifting right until x becomes 0.
 * Parameters: x - the value
 * Returns   : number of bits that are 1 (0..32)
 */
int count_ones(unsigned int x)
{
    int count = 0;

    while (x != 0) {
        count += (int)(x & 1u);
        x >>= 1;
    }
    return count;
}

/*
 * set_bit - forces bit number pos of x to 1 (x | mask).
 * Parameters: x   - the value
 *             pos - bit index, 0 (least significant) .. 31; checked by the caller
 * Returns   : x with bit pos set
 */
unsigned int set_bit(unsigned int x, int pos)
{
    return x | (1u << pos);
}

/*
 * clear_bit - forces bit number pos of x to 0 (x & ~mask).
 * Parameters: x   - the value
 *             pos - bit index, 0 .. 31; checked by the caller
 * Returns   : x with bit pos cleared
 */
unsigned int clear_bit(unsigned int x, int pos)
{
    return x & ~(1u << pos);
}

/*
 * toggle_bit - inverts bit number pos of x (x ^ mask).
 * Parameters: x   - the value
 *             pos - bit index, 0 .. 31; checked by the caller
 * Returns   : x with bit pos flipped
 */
unsigned int toggle_bit(unsigned int x, int pos)
{
    return x ^ (1u << pos);
}
