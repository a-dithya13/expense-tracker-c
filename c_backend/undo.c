#include <stdio.h>
#include <stdlib.h>
#include "undo.h"
static UndoNode *top=NULL;
void pushUndo(ActionType action, struct Expense *expense)
{
    UndoNode *node =(UndoNode *)malloc(sizeof(UndoNode));
    if(node ==NULL) return;
    node->action=action;
    node->data=*expense;//a copy struct  
    node->next= top;
    top=node;
}
int popUndo(ActionType *action,struct Expense *expense)
{
    if(top==NULL)
    {
        printf("Nothing to undo.\n");
        return 0;
    }
    UndoNode *temp =top;
    *action =temp->action;//actual variable ,it tells the caller what the last action was
    *expense =temp->data;//actual expense,it gives the caller the expense data needed to undo the operation 

    top =temp->next;
    free(temp);
    return 1;

}
// typedef struct UndoNode {
//     ActionType action;      // what happened
//     struct Expense data;    // what data was affected
//     struct UndoNode *next;
// } UndoNode;
