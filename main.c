#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int to_Decimal(const char input[], int base, long *result) {
    char *endptr = NULL;
    errno = 0;
    long val = strtol(input, &endptr, base);

    if (input == endptr || *endptr != '\0' || val < 0 || errno == ERANGE) {
        return 0;
    }

    *result = val;
    return 1;
}

void printBase(long num, int base) {
    if (num == 0) {
        putchar('0');
        return;
    }

    char digits[] = "0123456789ABCDEF";
    char buffer[128];
    int idx = 0;

    while (num > 0 && idx < (int)sizeof(buffer) - 1) {
        buffer[idx++] = digits[num % base];
        num /= base;
    }

    for (int i = idx - 1; i >= 0; i--) {
        putchar(buffer[i]);
    }
}

int main(void) {
    int choice;
    char input[128];
    long decValue;

    while (1) {
        printf("\n ~~~ Number System Converter ~~~~\n");
        printf("1. Decimal to Binary\n");
        printf("2. Binary to Decimal\n");
        printf("3. Decimal to Octal\n");
        printf("4. Octal to Decimal\n");
        printf("5. Hexadecimal to Binary\n");
        printf("6. Binary to Hexadecimal\n");
        printf("0. Exit\n");
        printf("\nChoose an option: \n");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice!\n");
            break;
        }

        if (choice == 0) {
            printf("See you next time!\n");
            break;
        }

        if (choice < 1 || choice > 6) {
            printf("Please choose between 0 and 6\n");
            continue;
        }

        printf("Enter the number: ");
        scanf("%127s", input);

        switch (choice) {
            case 1:
                if (to_Decimal(input, 10, &decValue)) {
                    printf("%s in Binary: ", input);
                    printBase(decValue, 2);
                    putchar('\n');
                } else {
                    printf("Invalid decimal number!\n");
                }
                break;

            case 2:
                if (to_Decimal(input, 2, &decValue)) {
                    printf("%s in Decimal: %ld\n", input, decValue);
                } else {
                    printf("Invalid Binary number (use only 0 and 1)!\n");
                }
                break;

            case 3:
                if (to_Decimal(input, 10, &decValue)) {
                    printf("%s in Octal: ", input);
                    printBase(decValue, 8);
                    putchar('\n');
                } else {
                    printf("Invalid Decimal number!\n");
                }
                break;

            case 4:
                if (to_Decimal(input, 8, &decValue)) {
                    printf("%s in Decimal: %ld\n", input, decValue);
                } else {
                    printf("Invalid Octal number (use digits 0-7)!\n");
                }
                break;

            case 5:
                if (to_Decimal(input, 16, &decValue)) {
                    printf("%s in Binary: ", input);
                    printBase(decValue, 2);
                    putchar('\n');
                } else {
                    printf("Invalid Hexadecimal number!\n");
                }
                break;

            case 6:
                if (to_Decimal(input, 2, &decValue)) {
                    printf("%s in Hexadecimal: ", input);
                    printBase(decValue, 16);
                    putchar('\n');
                } else {
                    printf("Invalid Binary number!\n");
                }
                break;
        }
    }

    return 0;
}