#ifndef UNDO_H
#define UNDO_H

#include "expenses.h"

typedef enum {
    ADD,
    DELETE
} ActionType;

typedef struct UndoNode {
    ActionType action;
    struct Expense data;
    struct UndoNode *next;
} UndoNode;

void pushUndo(ActionType action, struct Expense *expense);
int popUndo(ActionType *action, struct Expense *expense);

#endif
