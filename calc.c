// Efe Hakan Hatira
// Student ID: 241ADB019
// GitHub: https://github.com/Efeninho06/pl-lab1-calc
// Compile: gcc -std=c17 -O2 -Wall -Wextra -o calc calc.c
// Simple arithmetic parser (Grade 4)

#include <stdio.h>
#include <ctype.h>

int main(int argc, char *argv[]){
    // check if file name is given
    if(argc < 2){
        printf("Usage: %s input.txt\n", argv[0]);
        return 1;
    }

    // open the file
    FILE *f = fopen(argv[1], "r");
    if(!f){
        printf("Cannot open file\n");
        return 1;
    }

    int c;
    long long sum = 0, n = 0;
    int sign = 1;          // current sign (+ or -)
    int innum = 0;         // if we are reading a number

    // read every character in file
    while((c = fgetc(f)) != EOF){
        if(isspace(c)) continue;     // ignore spaces

        if(isdigit(c)){              // build the number
            n = n * 10 + (c - '0');
            innum = 1;
        }
        else if(c == '+' || c == '-'){
            // add the last number before read next sign
            if(innum){
                sum += sign * n;
                n = 0;
                innum = 0;
            }
            // change sign for next number
            sign = (c == '-') ? -1 : 1;
        }
        else{
            // wrong character -> print error
            printf("ERROR\n");
            fclose(f);
            return 0;
        }
    }

    // add the final number if its exists
    if(innum) sum += sign * n;

    // print final result
    printf("%lld\n", sum);

    fclose(f);
    return 0;
}
