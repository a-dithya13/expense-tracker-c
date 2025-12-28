#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "category.h"

/* Find category node by name */
static CategoryNode* findCategory(CategoryNode *head, const char *name)
{
    while (head != NULL) {
        if (strcmp(head->category, name) == 0)
            return head;
        head = head->next;
    }
    return NULL;
}

void categorySummary(struct Expense *head)//groups expenses //
{
    if (head == NULL) {
        printf("No expenses available.\n");
        return;
    }

    CategoryNode *catHead = NULL;
    struct Expense *temp = head;

    while (temp != NULL) {
        CategoryNode *cat = findCategory(catHead, temp->category);//pointer to the category node if found NULL if category does not exist yet This is grouping logic.

        if (cat == NULL) {
            CategoryNode *newNode =
                (CategoryNode *)malloc(sizeof(CategoryNode));

            if (newNode == NULL)
                return;

            strcpy(newNode->category, temp->category);
            newNode->total = temp->amount;
            newNode->next = catHead;
            catHead = newNode;
        } else {
            cat->total += temp->amount;
        }

        temp = temp->next;
    }

    printf("\n--- Category-wise Summary ---\n");
    CategoryNode *c = catHead;
    while (c != NULL) {
        printf("Category: %-10s | Total: %.2f\n",
               c->category, c->total);
        c = c->next;
    }

    /* Free category list */
    while (catHead != NULL) {
        CategoryNode *del = catHead;
        catHead = catHead->next;
        free(del);
    }
}

// The categorySummary function traverses the expense linked list and groups expenses based on category using a temporary linked list. If a category already exists, the amount is added to its total; otherwise, a new category node is created. After processing all expenses, the function displays total spending per category and frees the temporary list, without modifying the original data.