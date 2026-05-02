#include "headers.h"
void print_list(DList *head)
{
    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    DList *temp = head;
    
    /* If the very first node is negative, print the minus sign once */
    if (temp->data < 0)
    {
        printf("-");
    }

    while (temp)
    {
        /* Print the absolute value of the digit (0-9) */
        int val = (temp->data < 0) ? -(temp->data) : temp->data;
        printf("%d", val);
        temp = temp->next;
    }
    printf("\n");
}