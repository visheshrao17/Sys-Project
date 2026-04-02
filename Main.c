#include <stdio.h>
#include <string.h>
#include "os.h"

#define MEM_SIZE 1024

static void clearInputLine(void) {
    int ch = 0;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int promptInt(const char* prompt, int* outValue) {
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", outValue) == 1) {
            clearInputLine();
            return 1;
        }
        if (feof(stdin)) {
            return -1;
        }
        clearInputLine();
        printf("Invalid input. Please enter a valid integer.\n");
    }
}

static int readLine(const char* prompt, char* buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }
    buffer[strcspn(buffer, "\n")] = '\0';
    return 1;
}

static String* createStringFromInput(const char* prompt) {
    char buffer[256];
    size_t i = 0;
    size_t len = 0;
    String* value = NULL;

    if (!readLine(prompt, buffer, sizeof(buffer))) {
        return NULL;
    }

    len = strlen(buffer);
    value = String_new((int)len + 1);
    if (!value) {
        return NULL;
    }

    for (i = 0; i < len; ++i) {
        String_appendChar(value, buffer[i]);
    }

    return value;
}

static void printMenu(void) {
    printf("\n========================================\n");
    printf("        SYS Interactive Operations\n");
    printf("========================================\n");
    printf(" 1. Add two numbers\n");
    printf(" 2. Subtract two numbers\n");
    printf(" 3. Multiply two numbers\n");
    printf(" 4. Divide two numbers\n");
    printf(" 5. Modulus (remainder)\n");
    printf(" 6. Power (base^exponent)\n");
    printf(" 7. String length\n");
    printf(" 8. Convert string to UPPERCASE\n");
    printf(" 9. Reverse a string\n");
    printf("10. Memory write (poke)\n");
    printf("11. Memory read (peek)\n");
    printf("12. Exit program\n");
    printf("========================================\n");
}

void Main_main(void) {
    int choice = 0;

    printf("\n--- User Program Running ---\n");
    printf("Tip: Press Ctrl+D (EOF) anytime to exit.\n");

    while (1) {
        int a = 0;
        int b = 0;

        printMenu();
        if (promptInt("Enter your choice (1-12): ", &choice) == -1) {
            printf("\nInput stream closed. Exiting.\n");
            return;
        }

        if (choice == 1) {
            if (promptInt("Enter first number: ", &a) == -1 ||
                promptInt("Enter second number: ", &b) == -1) return;
            printf("Addition of %d and %d is = %d\n", a, b, Math_add(a, b));
        } else if (choice == 2) {
            if (promptInt("Enter first number: ", &a) == -1 ||
                promptInt("Enter second number: ", &b) == -1) return;
            printf("Subtraction of %d from %d is = %d\n", b, a, Math_subtract(a, b));
        } else if (choice == 3) {
            if (promptInt("Enter first number: ", &a) == -1 ||
                promptInt("Enter second number: ", &b) == -1) return;
            printf("Multiplication of %d and %d is = %d\n", a, b, Math_multiply(a, b));
        } else if (choice == 4) {
            if (promptInt("Enter numerator: ", &a) == -1 ||
                promptInt("Enter denominator: ", &b) == -1) return;
            if (b == 0) {
                printf("Division by zero is not allowed.\n");
                continue;
            }
            printf("Division of %d by %d is = %d\n", a, b, Math_divide(a, b));
        } else if (choice == 5) {
            if (promptInt("Enter first number: ", &a) == -1 ||
                promptInt("Enter second number: ", &b) == -1) return;
            if (b == 0) {
                printf("Modulus by zero is not allowed.\n");
                continue;
            }
            printf("Remainder when %d is divided by %d is = %d\n", a, b, Math_mod(a, b));
        } else if (choice == 6) {
            if (promptInt("Enter base: ", &a) == -1 ||
                promptInt("Enter exponent (>= 0): ", &b) == -1) return;
            if (b < 0) {
                printf("Negative exponent is not supported in integer mode.\n");
                continue;
            }
            printf("%d to the power %d is = %d\n", a, b, Math_power(a, b));
        } else if (choice == 7) {
            String* text = createStringFromInput("Enter text: ");
            if (!text) {
                printf("String allocation/read failed.\n");
                continue;
            }
            printf("Length of \"%s\" is = %d\n", text->chars, String_length(text));
            String_dispose(text);
        } else if (choice == 8) {
            String* text = createStringFromInput("Enter text: ");
            if (!text) {
                printf("String allocation/read failed.\n");
                continue;
            }
            String_toUpper(text);
            printf("Uppercase version is = %s\n", text->chars);
            String_dispose(text);
        } else if (choice == 9) {
            String* text = createStringFromInput("Enter text: ");
            if (!text) {
                printf("String allocation/read failed.\n");
                continue;
            }
            String_reverse(text);
            printf("Reverse of the given text is = %s\n", text->chars);
            String_dispose(text);
        } else if (choice == 10) {
            if (promptInt("Enter memory address (0-1023): ", &a) == -1 ||
                promptInt("Enter value to store: ", &b) == -1) return;
            if (a < 0 || a >= MEM_SIZE) {
                printf("Address out of range.\n");
                continue;
            }
            Memory_poke(a, b);
            printf("Memory updated: value %d is stored at address %d\n", b, a);
        } else if (choice == 11) {
            if (promptInt("Enter memory address (0-1023): ", &a) == -1) return;
            if (a < 0 || a >= MEM_SIZE) {
                printf("Address out of range.\n");
                continue;
            }
            printf("Value stored at memory address %d is = %d\n", a, Memory_peek(a));
        } else if (choice == 12) {
            printf("\n--- User Program Finished ---\n");
            return;
        } else {
            printf("Invalid choice. Please select a number between 1 and 12.\n");
        }
    }
}
