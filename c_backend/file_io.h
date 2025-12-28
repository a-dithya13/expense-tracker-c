#ifndef FILE_IO_H
#define FILE_IO_H

#include "expenses.h"


int saveExpensesToCSV(const char *filename, struct Expense *head);

int loadExpensesFromCSV(const char *filename, struct Expense **head);

#endif
