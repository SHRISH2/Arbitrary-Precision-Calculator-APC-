#include "headers.h"
int insert_at_last(DList **head, DList **tail, int data)
{
    /* Create a new node */
    DList *new_node = malloc(sizeof(DList));
    if (new_node == NULL)
    {
        return FAILURE;
    }

    /* Initialize node data */
    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = NULL;

    /* If list is empty */
    if (*head == NULL)
    {
        *head = new_node;
        *tail = new_node;
        return SUCCESS;
    }

    /* Attach to the end of the list */
    (*tail)->next = new_node;
    new_node->prev = *tail;
    
    /* Update the tail pointer to the new last node */
    *tail = new_node;

    return SUCCESS;
}