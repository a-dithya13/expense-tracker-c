#include <stdio.h>
#include <stdlib.h>
#include "file_io.h"

int saveExpensesToCSV(const char *filename, struct Expense *head)
{
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Failed to open file for writing.\n");
        return 0;
    }

    /* CSV header */
    fprintf(fp, "id,category,amount,day,month,year\n");

    struct Expense *temp = head;
    while (temp != NULL) {
        fprintf(fp, "%d,%s,%.2f,%d,%d,%d\n",
                temp->id,
                temp->category,
                temp->amount,
                temp->day,
                temp->month,
                temp->year);
        temp = temp->next;
    }

    fclose(fp);
    printf("Expenses saved to %s successfully.\n", filename);
    return 1;
}
int loadExpensesFromCSV(const char *filename, struct Expense **head)
{
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("File not found: %s\n", filename);
        return 0;
    }

    char line[256];

    /* Skip header */
    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp)) {
        struct Expense *node =
            (struct Expense *)malloc(sizeof(struct Expense));

        if (!node) {
            fclose(fp);
            return 0;
        }

        sscanf(line, "%d,%19[^,],%f,%d,%d,%d",
               &node->id,
               node->category,
               &node->amount,
               &node->day,
               &node->month,
               &node->year);

        node->next = *head;
        *head = node;
    }

    fclose(fp);
    printf("Expenses loaded from %s successfully.\n", filename);
    return 1;
}
