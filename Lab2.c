/*
 ============================================================================
 Name        : Lab2.c
 Author      : Austin Tian
 Version     :
 Copyright   : Copyright 2020
 Description : Signed number and unsigned numbers, Ansi-style
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define SIZE 32   // maximum size of the binary number is 32 bit.
#define number1 "11000001010010000000000000000000"
#define number2 "01000001010101000000000000000000"

void convert_binary_to_signed(const char *binary);
void convert_binary_to_float(const char *binary);

char *menu =    "\n" \
                "\n" \
                "===================================================================\n" \
                "************Please select the following options********************\n" \
                " * 1. Binary number to signed decimal number conversion.(Lab 2) *\n" \
                " * 2. Binary number to Floating number conversion (Lab 2)       *\n" \
                " *******************************************************************\n" \
                " * e. To Exit, Type 'e'                                         *\n" \
                " *******************************************************************\n";

int main(void) {
    char options;  // the option should only be a byte
    char inputs[33] = {0};  // 32-bit string plus a ending indicator.

    do{
        puts(menu); /* prints Memory Simulation */
        fflush(stdin);  // clear the input buffer before getchar.
        options = getchar();
        switch (options)
        {
            case '1': /* lab 2. Convert binary number into a SIGNED decimal
                       number and display */
                puts("Please input your BINARY number, "\
                        "I will convert it to signed decimal:");
                scanf("%s", &inputs[0]);  // Input must be a string with 0/1

                convert_binary_to_signed(inputs);
                break;
            case '2':/* lab 2. Convert 32-bit binary number into a floating
                      * point number number and display */
                puts("Please input your 32-bit floating point number " \
                        "in binary, I will convert it to decimal");
                scanf("%s", &inputs[0]);  // Input must be a string with 0/1
                // Finish function convert_binary_to_float to convert the 32-bit binary inputs to floating point number.
                                convert_binary_to_float(inputs);
                break;
            case 'e':
                puts("Code finished, exit now");
                return EXIT_SUCCESS;
            default:
                puts("Not a valid entry, exit now");
                continue;
        }
    }while (1);

}

// OPTION 1: 8-bit Signed Conversion
void convert_binary_to_signed(const char *binary) {
    int value = 0;

    // Convert 8-bit binary to decimal
    for(int i = 0; i < 8; i++){
        value = value * 2;
        if(binary[i] == '1'){
            value += 1;
        }
    }

    // If MSB is 1, subtract 256 for signed conversion
    if(binary[0] == '1'){
        value -= 256;
    }

    printf("%d\n", value);
}

// OPTION 2: 32-bit Float Conversion
void convert_binary_to_float_simple(const char *binary) {
    int sign = (binary[0] == '1') ? -1 : 1;

    // Calculate exponent (next 8 bits)
    int exponent = 0;
    for (int i = 1; i <= 8; i++) {
        exponent = exponent * 2 + (binary[i] - '0');
    }
    int true_exp = exponent - 127;

    // Calculate mantissa (last 23 bits)
    float mantissa = 1.0; // implicit leading 1
    float factor = 0.5;   // start with 2^-1
    for (int i = 9; i < 32; i++) {
        if (binary[i] == '1') {
            mantissa += factor;
        }
        factor /= 2.0; // next negative power of 2
    }

    float final_value = sign * mantissa;
    // Apply exponent
    if (true_exp > 0) {
        for (int i = 0; i < true_exp; i++) final_value *= 2;
    } else if (true_exp < 0) {
        for (int i = 0; i < -true_exp; i++) final_value /= 2;
    }

    printf("%f\n", final_value);
}
