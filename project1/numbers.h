/*
 * numbers.h
 * COMP 205 - Project 1: Number Analyzer and Bit Calculator
 *
 * Pure computation functions (no input/output): number properties,
 * base conversion and bit manipulation. Their definitions are in numbers.cpp.
 */
#ifndef NUMBERS_H
#define NUMBERS_H

#include <climits>

/* Number of bits in an unsigned int (32 on all common platforms). */
const int UINT_BITS = (int)(sizeof(unsigned int) * CHAR_BIT);

/* Buffer size for a base-2/8/16 string without leading zeros: 32 digits + '\0'. */
const int BASE_STR_SIZE = UINT_BITS + 1;

/* Buffer size for a 32-bit binary string grouped by 8 bits: 32 digits + 3 spaces + '\0'. */
const int BIN_STR_SIZE = UINT_BITS + UINT_BITS / 8;

/* An int has at most 10 decimal digits (|INT_MIN| = 2147483648). */
const int MAX_DEC_DIGITS = 10;

/* ---------- number analysis ---------- */
unsigned int magnitude(int n);
int is_even(int n);
int is_prime(int n);
int is_perfect(int n);
int is_palindrome(int n);
int count_digits(int n);
int digit_sum(int n);

/* ---------- base conversion ---------- */
void to_binary(unsigned int n, char *out, int out_size);
void to_binary_grouped(unsigned int n, char *out, int out_size);
void to_base_pow2(unsigned int n, int bits_per_digit, char *out, int out_size);

/* ---------- bit manipulation ---------- */
int count_ones(unsigned int x);
unsigned int set_bit(unsigned int x, int pos);
unsigned int clear_bit(unsigned int x, int pos);
unsigned int toggle_bit(unsigned int x, int pos);

#endif /* NUMBERS_H */
