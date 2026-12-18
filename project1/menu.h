/*
 * menu.h
 * COMP 205 - Project 1: Number Analyzer and Bit Calculator
 *
 * Safe input reading, the menu, and one function per menu option.
 * Their definitions are in menu.cpp.
 */
#ifndef MENU_H
#define MENU_H

/* ---------- input ---------- */
int read_int(const char *prompt, int *out);
int read_int_in_range(const char *prompt, int min, int max, int *out);

/* ---------- menu and menu options ---------- */
void print_menu(void);
void option_type_sizes(void);       /* 1 */
void option_number_analysis(void);  /* 2 */
void option_base_converter(void);   /* 3 */
void option_bit_operations(void);   /* 4 */
void option_overflow(void);         /* 5 */
void option_division(void);         /* 6 */

/* ---------- output helpers ---------- */
const char *yes_no(int value);
void print_line(char c, int width);
void print_int_row(const char *type, int bytes, long long smin, long long smax,
                   unsigned long long umax);
void print_float_row(const char *type, int bytes, double max, double min_positive);
void print_bits_row(const char *label, unsigned int bits, int as_signed);

#endif /* MENU_H */
