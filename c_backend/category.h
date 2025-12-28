#ifndef CATEGORY_H
#define CATEGORY_H

#include "expenses.h"

typedef struct CategoryNode {
    char category[20];
    float total;
    struct CategoryNode *next;
} CategoryNode;

void categorySummary(struct Expense *head);

#endif
