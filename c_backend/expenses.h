#ifndef EXPENSE_H
#define EXPENSE_H
//structure for the expenses
struct Expense
{
    int id;
    char category[20];
    float amount;
    int day,month,year;
    struct Expense *next;
};
//function
void addExpense(struct Expense **head);
void displayExpenses(struct Expense *head);
void deleteExpenseByID(struct Expense **head,int id);
void undoLastAction(struct Expense **head);

#endif
// //#ifndef EXPENSE_H & #endif this is called a header guard
// //**head  */ * → access data
// ** → access the pointer that points to data