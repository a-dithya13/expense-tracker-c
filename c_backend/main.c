#include <stdio.h>
#include "expenses.h"
#include "undo.h"
#include "sort.h"
#include "category.h"
#include "file_io.h"


int main() {
    struct Expense *head = NULL;
    int choice, id;

    while (1) {
        printf(
            "\n1. Add Expense"
            "\n2. Display Expenses"
            "\n3. Delete Expense"
            "\n4. Undo"
            "\n5. Sort by Amount"
            "\n6. Category Summary"
            "\n7. Save to CSV"
            "\n8. Load from CSV"
            "\n9. Exit\n"
        );

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addExpense(&head);
                break;

            case 2:
                displayExpenses(head);
                break;

            case 3:
                printf("Enter Expense ID to delete: ");
                scanf("%d", &id);
                deleteExpenseByID(&head, id);
                break;

            case 4:
                undoLastAction(&head);
                break;

            case 5:
                sortExpensesByAmount(head);
                break;

            case 6:
                categorySummary(head);
                break;

            case 7:saveExpensesToCSV("expenses.csv", head);
                   break;

            case 8:head = NULL;  /* clear existing list */
                   loadExpensesFromCSV("expenses.csv", &head);
                   break;

            case 9:return 0;

        }
    }
}
