#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "input.h"

/* Read one line and reject input that does not fit in the buffer. */
void read_line(const char *prompt, char *out, int size)
{
    int c;

    while (1) {
        printf("%s", prompt);
        fflush(stdout);
        if (fgets(out, size, stdin) == NULL) {
            printf("\nInput closed. Bye.\n");
            exit(0);
        }
        if (strchr(out, '\n') != NULL) {
            out[strcspn(out, "\r\n")] = '\0';
            return;
        }

        c = getchar();
        if (c == EOF) {
            out[strcspn(out, "\r\n")] = '\0';
            return;
        }
        while (c != '\n' && c != EOF)
            c = getchar();
        printf("Too long, try again.\n");
    }
}

/* Read an integer and keep asking until it is inside the allowed range. */
int read_int(const char *prompt, int min, int max)
{
    char line[50];
    char *end;
    long value;

    while (1) {
        read_line(prompt, line, sizeof(line));
        value = strtol(line, &end, 10);
        if (end != line && *end == '\0' && value >= min && value <= max)
            return (int)value;
        printf("Enter a whole number from %d to %d.\n", min, max);
    }
}

/* Read a decimal number and check both its format and range. */
double read_double(const char *prompt, double min, double max)
{
    char line[50];
    char *end;
    double value;

    while (1) {
        read_line(prompt, line, sizeof(line));
        value = strtod(line, &end);
        if (end != line && *end == '\0' && value >= min && value <= max)
            return value;
        printf("Enter a number from %g to %g.\n", min, max);
    }
}

/* Read text that is not empty and does not contain the file separator. */
void read_text(const char *prompt, char *out, int size)
{
    while (1) {
        read_line(prompt, out, size);
        if (out[0] != '\0' && strchr(out, '|') == NULL)
            return;
        printf("Text cannot be empty or contain '|'.\n");
    }
}

/* Check that the phone number contains digits, with an optional leading '+'. */
void read_phone(const char *prompt, char *out, int size)
{
    int start, digits;

    while (1) {
        read_text(prompt, out, size);
        start = 0;
        if (out[0] == '+')
            start = 1;
        digits = 0;
        while (isdigit((unsigned char)out[start + digits]))
            digits++;
        if (digits >= 5 && out[start + digits] == '\0')
            return;
        printf("Phone must have only digits (at least 5), e.g. +994501234567\n");
    }
}
