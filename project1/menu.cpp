/*
 * menu.cpp
 * COMP 205 - Project 1: Number Analyzer and Bit Calculator
 *
 * Input reading, the menu, one function per menu option and small
 * printing helpers. All calculations are delegated to numbers.cpp.
 */
#include <cstdio>
#include <climits>
#include <cfloat>
#include "menu.h"
#include "numbers.h"

/* ======================================================================
 * Input
 * ====================================================================== */

/*
 * read_int - prints a prompt and reads one int with scanf. The return value
 *            of scanf is checked: if the user types letters, extra characters
 *            ("12abc") or a number that does not fit in an int, a warning is
 *            printed, the rest of the line is discarded and the question is
 *            asked again. The program never crashes on bad input.
 * Parameters: prompt - text shown before reading
 *             out    - where the value read is stored (only on success)
 * Returns   : 1 if a valid int was read, 0 on end of input (EOF / Ctrl+D)
 */
int read_int(const char *prompt, int *out)
{
    long long value;   /* read wider than int so that range can be checked */
    int rc;
    int c;
    int extra;

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);

        rc = scanf("%lld", &value);
        if (rc == EOF) {
            printf("\n");
            return 0;
        }

        /* discard the rest of the line and note whether it held anything else */
        extra = 0;
        while ((c = getchar()) != '\n' && c != EOF) {
            if (c != ' ' && c != '\t' && c != '\r')
                extra = 1;
        }

        if (rc != 1 || extra) {
            printf("  Invalid input! Please enter an integer (digits only).\n");
        } else if (value < INT_MIN || value > INT_MAX) {
            printf("  Out of range! An int must be between %d and %d.\n", INT_MIN, INT_MAX);
        } else {
            *out = (int)value;
            return 1;
        }

        if (c == EOF)       /* input ended right after the bad value */
            return 0;
    }
}

/*
 * read_int_in_range - like read_int, but keeps asking until the value is
 *                     between min and max (inclusive).
 * Parameters: prompt   - text shown before reading
 *             min, max - accepted range
 *             out      - where the value read is stored (only on success)
 * Returns   : 1 if a valid value was read, 0 on end of input
 */
int read_int_in_range(const char *prompt, int min, int max, int *out)
{
    int value;

    for (;;) {
        if (!read_int(prompt, &value))
            return 0;
        if (value >= min && value <= max) {
            *out = value;
            return 1;
        }
        printf("  Please enter a value between %d and %d.\n", min, max);
    }
}

/* ======================================================================
 * Output helpers
 * ====================================================================== */

/*
 * yes_no - converts a 1/0 result into text.
 * Parameters: value - 0 means false, anything else means true
 * Returns   : "yes" or "no" (string literal, must not be modified)
 */
const char *yes_no(int value)
{
    return value ? "yes" : "no";
}

/*
 * print_line - prints a horizontal line made of one character.
 * Parameters: c     - the character to repeat
 *             width - how many times to print it
 * Returns   : nothing
 */
void print_line(char c, int width)
{
    int i;

    for (i = 0; i < width; i++)
        putchar(c);
    putchar('\n');
}

/*
 * print_int_row - prints one row of the type size table for an integer type.
 * Parameters: type       - name of the type
 *             bytes      - sizeof the type
 *             smin, smax - limits of the signed version
 *             umax       - maximum of the unsigned version (minimum is always 0)
 * Returns   : nothing
 */
void print_int_row(const char *type, int bytes, long long smin, long long smax,
                   unsigned long long umax)
{
    char urange[40];

    snprintf(urange, sizeof urange, "0 .. %llu", umax);
    printf("%-10s %5d %5d  %21lld %21lld  %s\n",
           type, bytes, bytes * CHAR_BIT, smin, smax, urange);
}

/*
 * print_float_row - prints one row of the type size table for a floating
 *                   point type. Floating point types have no unsigned version.
 * Parameters: type         - name of the type
 *             bytes        - sizeof the type
 *             max          - largest finite value (the minimum is -max)
 *             min_positive - smallest positive normalized value
 * Returns   : nothing
 */
void print_float_row(const char *type, int bytes, double max, double min_positive)
{
    printf("%-10s %5d %5d  %21e %21e  no unsigned (smallest > 0: %e)\n",
           type, bytes, bytes * CHAR_BIT, -max, max, min_positive);
}

/*
 * print_bits_row - prints a label, a value in decimal and its 32-bit pattern.
 * Parameters: label     - text for the first column
 *             bits      - the bit pattern to show
 *             as_signed - 1: show the decimal value as int, 0: as unsigned int
 * Returns   : nothing
 */
void print_bits_row(const char *label, unsigned int bits, int as_signed)
{
    char bin[BIN_STR_SIZE];

    to_binary_grouped(bits, bin, BIN_STR_SIZE);
    if (as_signed)
        printf("%-18s %12d   %s\n", label, (int)bits, bin);
    else
        printf("%-18s %12u   %s\n", label, bits, bin);
}

/* ======================================================================
 * Menu
 * ====================================================================== */

/*
 * print_menu - prints the main menu.
 * Parameters: none
 * Returns   : nothing
 */
void print_menu(void)
{
    printf("\n");
    print_line('=', 48);
    printf("   NUMBER ANALYZER AND BIT CALCULATOR\n");
    print_line('=', 48);
    printf(" 1. Type size table\n");
    printf(" 2. Number analysis\n");
    printf(" 3. Base converter (2, 8, 16)\n");
    printf(" 4. Bit operations\n");
    printf(" 5. Overflow experiment\n");
    printf(" 6. Integer division and type conversion\n");
    printf(" 0. Exit\n");
    print_line('-', 48);
}

/*
 * option_type_sizes - menu option 1: prints sizeof and the limits of the
 *                     basic types, using the constants of <climits> and <cfloat>.
 * Parameters: none
 * Returns   : nothing
 */
void option_type_sizes(void)
{
    printf("\n%-10s %5s %5s  %21s %21s  %s\n",
           "Type", "Bytes", "Bits", "Signed min", "Signed max", "Unsigned min .. max");
    print_line('-', 100);
    print_int_row("char", (int)sizeof(char), SCHAR_MIN, SCHAR_MAX, UCHAR_MAX);
    print_int_row("short", (int)sizeof(short), SHRT_MIN, SHRT_MAX, USHRT_MAX);
    print_int_row("int", (int)sizeof(int), INT_MIN, INT_MAX, UINT_MAX);
    print_int_row("long", (int)sizeof(long), LONG_MIN, LONG_MAX, ULONG_MAX);
    print_int_row("long long", (int)sizeof(long long), LLONG_MIN, LLONG_MAX, ULLONG_MAX);
    print_float_row("float", (int)sizeof(float), FLT_MAX, FLT_MIN);
    print_float_row("double", (int)sizeof(double), DBL_MAX, DBL_MIN);
    print_line('-', 100);

    printf("Plain char is %s on this platform (CHAR_MIN = %d).\n",
           (CHAR_MIN < 0) ? "signed" : "unsigned", CHAR_MIN);
    printf("Pointers are %d bytes, so this is a %d-bit program.\n",
           (int)sizeof(void *), (int)sizeof(void *) * CHAR_BIT);
    printf("Note: long is 8 bytes on 64-bit Linux/macOS but 4 bytes on 32-bit\n"
           "systems and on 64-bit Windows; long long is 8 bytes everywhere.\n");
}

/*
 * option_number_analysis - menu option 2: reads an integer and prints whether
 *                          it is odd/even, positive/negative, prime, perfect
 *                          and a palindrome, plus its digit count and digit sum.
 * Parameters: none
 * Returns   : nothing
 */
void option_number_analysis(void)
{
    int n;

    if (!read_int("Number: ", &n))
        return;

    printf("%-16s: %s\n", "Odd / even", is_even(n) ? "even" : "odd");
    printf("%-16s: %s\n", "Sign", (n > 0) ? "positive" : (n < 0) ? "negative" : "zero");
    printf("%-16s: %s\n", "Prime", yes_no(is_prime(n)));
    printf("%-16s: %s\n", "Perfect number", yes_no(is_perfect(n)));
    printf("%-16s: %s\n", "Palindrome", yes_no(is_palindrome(n)));
    printf("%-16s: %d\n", "Number of digits", count_digits(n));
    printf("%-16s: %d\n", "Digit sum", digit_sum(n));
    if (n < 0)
        printf("(For a negative number the digit checks use |n| = %u.)\n", magnitude(n));
}

/*
 * option_base_converter - menu option 3: reads a positive integer and prints
 *                         it in base 2, 8 and 16. The conversions use only
 *                         the >> and & operators (see numbers.cpp).
 * Parameters: none
 * Returns   : nothing
 */
void option_base_converter(void)
{
    int n;
    char buf[BASE_STR_SIZE];

    if (!read_int_in_range("Number: ", 1, INT_MAX, &n))
        return;

    to_binary((unsigned int)n, buf, BASE_STR_SIZE);
    printf("Base 2 : %s\n", buf);
    to_base_pow2((unsigned int)n, 3, buf, BASE_STR_SIZE);
    printf("Base 8 : %s\n", buf);
    to_base_pow2((unsigned int)n, 4, buf, BASE_STR_SIZE);
    printf("Base 16: %s\n", buf);
}

/*
 * option_bit_operations - menu option 4: reads two integers and a shift
 *                         amount, shows &, |, ^, ~, <<, >> in decimal and
 *                         binary, counts the 1 bits, then sets, clears and
 *                         toggles a chosen bit of the first number.
 * Parameters: none
 * Returns   : nothing
 */
void option_bit_operations(void)
{
    int a, b, shift, pos;
    unsigned int ua, ub;
    char label[32];

    if (!read_int("First number  (a): ", &a))
        return;
    if (!read_int("Second number (b): ", &b))
        return;
    if (!read_int_in_range("Shift amount (0-31): ", 0, UINT_BITS - 1, &shift))
        return;

    ua = (unsigned int)a;
    ub = (unsigned int)b;

    printf("\n%-18s %12s   %s\n", "Expression", "Decimal", "Binary (32-bit two's complement)");
    print_line('-', 70);
    print_bits_row("a", ua, 1);
    print_bits_row("b", ub, 1);
    print_bits_row("a & b", (unsigned int)(a & b), 1);
    print_bits_row("a | b", (unsigned int)(a | b), 1);
    print_bits_row("a ^ b", (unsigned int)(a ^ b), 1);
    print_bits_row("~a", (unsigned int)(~a), 1);
    print_bits_row("~b", (unsigned int)(~b), 1);

    /* Left shift is done on the unsigned copy: shifting a negative int to
       the left is undefined behaviour in C++17. */
    snprintf(label, sizeof label, "a << %d", shift);
    print_bits_row(label, ua << shift, 1);

    /* Right shift of a signed int is arithmetic on g++: the sign bit is copied. */
    snprintf(label, sizeof label, "a >> %d", shift);
    print_bits_row(label, (unsigned int)(a >> shift), 1);

    /* Right shift of an unsigned int is logical: zeros come in from the left. */
    snprintf(label, sizeof label, "(unsigned)a >> %d", shift);
    print_bits_row(label, ua >> shift, 0);

    printf("\nNumber of 1 bits: a -> %d, b -> %d\n", count_ones(ua), count_ones(ub));

    if (!read_int_in_range("Bit position n (0-31) to change in a: ", 0, UINT_BITS - 1, &pos))
        return;

    printf("\nBit %d of a is currently %u.\n", pos, (ua >> pos) & 1u);
    print_line('-', 70);
    print_bits_row("a", ua, 1);
    snprintf(label, sizeof label, "set bit %d", pos);
    print_bits_row(label, set_bit(ua, pos), 1);
    snprintf(label, sizeof label, "clear bit %d", pos);
    print_bits_row(label, clear_bit(ua, pos), 1);
    snprintf(label, sizeof label, "toggle bit %d", pos);
    print_bits_row(label, toggle_bit(ua, pos), 1);
}

/*
 * option_overflow - menu option 5: shows what happens when 1 is added to the
 *                   largest int and when 1 is subtracted from an unsigned
 *                   int holding 0, and explains both results.
 * Parameters: none
 * Returns   : nothing
 */
void option_overflow(void)
{
    int big = INT_MAX;
    int wrapped;
    unsigned int zero = 0u;
    unsigned int under;

    /* Signed overflow (big + 1 on an int) is UNDEFINED BEHAVIOUR in C++, so a
       correct program must not do it. To show what the hardware does, the
       addition is performed in unsigned arithmetic (always defined, modulo
       2^32) and the resulting bit pattern is converted back to int. On a
       two's complement machine this gives the same result as big + 1. */
    wrapped = (int)((unsigned int)big + 1u);

    printf("\n--- 1) INT_MAX + 1 ---\n");
    print_bits_row("INT_MAX", (unsigned int)big, 1);
    print_bits_row("INT_MAX + 1", (unsigned int)wrapped, 1);
    printf("-> 0111...1 + 1 = 1000...0. In two's complement the highest bit is the\n"
           "   sign bit, so the result wraps around to INT_MIN (%d).\n", INT_MIN);
    printf("-> For signed types this is undefined behaviour; test before adding:\n"
           "   if (x > INT_MAX - 1) -> here the test says: %s\n",
           (big > INT_MAX - 1) ? "overflow would occur" : "safe");

    /* Unsigned arithmetic is defined modulo 2^32, so this is perfectly legal. */
    under = zero - 1u;

    printf("\n--- 2) unsigned int 0 - 1 ---\n");
    print_bits_row("u = 0", zero, 0);
    print_bits_row("u - 1", under, 0);
    printf("-> Unsigned arithmetic works modulo 2^32, so 0 - 1 wraps to UINT_MAX\n"
           "   (%u, all bits 1). Unlike signed overflow, this is well defined.\n", UINT_MAX);
}

/*
 * option_division - menu option 6: prints the results of integer division,
 *                   remainder and type conversion examples with a one-line
 *                   explanation for each.
 * Parameters: none
 * Returns   : nothing
 */
void option_division(void)
{
    printf("\n%-15s %-7s %s\n", "Expression", "Result", "Explanation");
    print_line('-', 86);
    printf("%-15s %-7d %s\n", "7 / 2", 7 / 2,
           "int / int is integer division: the fraction is discarded");
    printf("%-15s %-7.1f %s\n", "7.0 / 2", 7.0 / 2,
           "7.0 is double, so 2 is converted to double: real division");
    printf("%-15s %-7.1f %s\n", "(double)7 / 2", (double)7 / 2,
           "the cast binds tighter than /, so 7 becomes 7.0 first");
    printf("%-15s %-7d %s\n", "7 % 2", 7 % 2,
           "remainder: 7 = 2 * 3 + 1");
    printf("%-15s %-7d %s\n", "-7 / 2", -7 / 2,
           "integer division truncates toward zero, so -3.5 becomes -3 (not -4)");
    printf("%-15s %-7d %s\n", "-7 % 2", -7 % 2,
           "remainder has the sign of the dividend: -7 = 2 * (-3) + (-1)");
    printf("%-15s %-7.1f %s\n", "(double)(7 / 2)", (double)(7 / 2),
           "extra: 7 / 2 = 3 is computed first, the cast comes too late");
}
