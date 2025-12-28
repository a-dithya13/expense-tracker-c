#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "input.h"
int getValidInt(const char *prompt, int *out)
{
    char buf[50];
    char *end;

    while (1) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin))
            return 0;

        buf[strcspn(buf, "\n")] = '\0';

        if (strlen(buf) == 0) {
            printf("Input cannot be empty.\n");
            continue;
        }

        for (int i = 0; buf[i]; i++) {
            if (!isdigit(buf[i])) {
                printf("Only digits allowed.\n");
                goto retry;
            }
        }

        *out = (int)strtol(buf, &end, 10);
        return 1;

    retry:
        continue;
    }
}
int getValidFloat(const char *prompt, float *out)
{
    char buf[50];
    char *end;

    while (1) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin))
            return 0;

        buf[strcspn(buf, "\n")] = '\0';

        *out = strtof(buf, &end);

        if (end == buf || *end != '\0') {
            printf("Invalid number format.\n");
            continue;
        }

        if (*out < 0) {
            printf("Amount cannot be negative.\n");
            continue;
        }

        return 1;
    }
}
int getValidCategory(const char *prompt, char *out, int maxLen)
{
    char buf[50];

    while (1) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin))
            return 0;

        buf[strcspn(buf, "\n")] = '\0';

        if (strlen(buf) == 0) {
            printf("Category cannot be empty.\n");
            continue;
        }

        for (int i = 0; buf[i]; i++) {
            if (!isalpha(buf[i])) {
                printf("Category must contain only letters.\n");
                goto retry;
            }
        }

        strncpy(out, buf, maxLen - 1);
        out[maxLen - 1] = '\0';
        return 1;

    retry:
        continue;
    }
}
int getValidDate(int *day, int *month, int *year)
{
    char buf[50];

    while (1) {
        printf("Enter Date (DD MM YYYY): ");
        if (!fgets(buf, sizeof(buf), stdin))
            return 0;

        if (sscanf(buf, "%d %d %d", day, month, year) != 3) {
            printf("Invalid date format.\n");
            continue;
        }

        if (*day < 1 || *day > 31 ||
            *month < 1 || *month > 12 ||
            *year < 1900 || *year > 2100) {
            printf("Date values out of range.\n");
            continue;
        }

        return 1;
    }
}
