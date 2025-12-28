#include <stdio.h>
#include <stdlib.h>
#include "sort.h"

static int countExpenses(struct Expense *head)
{
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

void sortExpensesByAmount(struct Expense *head)
{
    printf("[DEBUG] Entered sortExpensesByAmount()\n");

    if (head == NULL) {
        printf("No expenses to sort.\n");
        return;
    }

    int n = countExpenses(head);
    printf("[DEBUG] Count = %d\n", n);

    struct Expense *arr =
        (struct Expense *)malloc(n * sizeof(struct Expense));

    if (arr == NULL) {
        printf("Memory Allocation failed.\n");
        return;
    }

    struct Expense *temp = head;
    for (int i = 0; i < n; i++) {
        arr[i] = *temp;   /* struct copy */
        temp = temp->next;
    }

    /* Bubble sort: descending order */
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].amount < arr[j + 1].amount) {
                struct Expense swap = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = swap;
            }
        }
    }

    printf("\n--- Expenses Sorted by Amount (High → Low) ---\n");
    for (int i = 0; i < n; i++) {
        printf("ID: %d | Category: %s | Amount: %.2f | Date: %02d-%02d-%04d\n",
               arr[i].id,
               arr[i].category,
               arr[i].amount,
               arr[i].day,
               arr[i].month,
               arr[i].year);
    }

    free(arr);
}
