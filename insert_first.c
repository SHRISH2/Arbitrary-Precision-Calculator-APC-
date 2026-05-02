#include "headers.h"
int insert_at_first(DList **head, DList **tail, int data)
{
    DList *new_node = malloc(sizeof(DList));
    if (new_node == NULL) return FAILURE;

    new_node->data = data;
    new_node->prev = NULL;
    new_node->next = *head;

    if (*head == NULL)
    {
        *head = new_node;
        *tail = new_node;
    }
    else
    {
        (*head)->prev = new_node;
        *head = new_node;
    }

    return SUCCESS;
}