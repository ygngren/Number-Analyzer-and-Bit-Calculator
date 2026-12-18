/*
 * main.cpp
 * COMP 205 - Project 1: Number Analyzer and Bit Calculator
 *
 * Shows the menu in a do...while loop, dispatches the choice with switch
 * and ends when the user enters 0 (or when input ends with Ctrl+D).
 */
#include <cstdio>
#include "menu.h"

/*
 * main - program entry point: runs the menu loop.
 * Parameters: none
 * Returns   : 0 on normal termination
 */
int main(void)
{
    int choice;

    do {
        print_menu();
        if (!read_int("Choice: ", &choice))
            choice = 0;             /* end of input: leave like option 0 */

        switch (choice) {
        case 1:
            option_type_sizes();
            break;
        case 2:
            option_number_analysis();
            break;
        case 3:
            option_base_converter();
            break;
        case 4:
            option_bit_operations();
            break;
        case 5:
            option_overflow();
            break;
        case 6:
            option_division();
            break;
        case 0:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice (%d). Please choose a number from 0 to 6.\n", choice);
            break;
        }
    } while (choice != 0);

    return 0;
}
