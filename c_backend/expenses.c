#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "expenses.h"
#include "undo.h"
#include "input.h"


void addExpense(struct Expense **head)
{
    struct Expense *newNode =
        (struct Expense *)malloc(sizeof(struct Expense));

    if (newNode == NULL) {
        printf("Memory Allocation Failed\n");
        return;
    }

    /* VALIDATED INPUT */
    if (!getValidInt("Enter Expense ID: ", &newNode->id)) {
        free(newNode);
        return;
    }

    if (!getValidCategory("Enter Category: ", newNode->category, 20)) {
        free(newNode);
        return;
    }

    if (!getValidFloat("Enter Amount: ", &newNode->amount)) {
        free(newNode);
        return;
    }

    if (!getValidDate(&newNode->day, &newNode->month, &newNode->year)) {
        free(newNode);
        return;
    }

    newNode->next = NULL;

    /* PUSH UNDO FOR ADD */
    pushUndo(ADD, newNode);

    if (*head == NULL) {
        *head = newNode;
        return;
    }

    struct Expense *temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
}

void displayExpenses(struct Expense *head)
{
    if (head == NULL) {
        printf("No expenses recorded.\n");
        return;
    }

    struct Expense *temp = head;
    printf("\n--- Expense List ---\n");

    while (temp != NULL) {
        printf(
            "ID: %d | Category: %s | Amount: %.2f | Date: %02d-%02d-%04d\n",
            temp->id,
            temp->category,
            temp->amount,
            temp->day,
            temp->month,
            temp->year
        );
        temp = temp->next;
    }
}

void deleteExpenseByID(struct Expense **head, int id)
{
    if (*head == NULL) {
        printf("Expense list is empty.\n");
        return;
    }

    struct Expense *temp = *head;
    struct Expense *prev = NULL;

    /* first node */
    if (temp->id == id) {

         pushUndo(DELETE, temp);

        *head = temp->next;
        free(temp);
        printf("Expense deleted successfully.\n");
        return;
    }

    /* searching */
    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Expense ID not found.\n");
        return;
    }

     pushUndo(DELETE, temp);

    prev->next = temp->next;
    free(temp);
    printf("Expense deleted successfully.\n");
}
static void deleteWithoutUndo(struct Expense **head, int id)
{
    struct Expense *temp = *head;
    struct Expense *prev = NULL;

    if (temp == NULL)
        return;

    if (temp->id == id) {
        *head = temp->next;
        free(temp);
        return;
    }

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
        return;

    prev->next = temp->next;
    free(temp);
}
void undoLastAction(struct Expense **head)
{
    ActionType action;
    struct Expense exp;

    if (!popUndo(&action, &exp))
        return;

    if (action == ADD) {
        deleteWithoutUndo(head, exp.id);
        printf("Undo: Added expense removed.\n");
    }
    else if (action == DELETE) {
        struct Expense *node =
            (struct Expense *)malloc(sizeof(struct Expense));

        if (node == NULL) {
            printf("Undo failed: memory error\n");
            return;
        }

        *node = exp;        /* struct copy */
        node->next = *head;
        *head = node;

        printf("Undo: Deleted expense restored.\n");
    }
}


