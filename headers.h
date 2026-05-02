#ifndef HEADERS_H
#define HEADERS_H

#include <stdio.h>
#include <stdlib.h>

/* Macros */
#define SUCCESS 0
#define FAILURE -1

/* Structure for Doubly Linked List */
typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
} DList;

/* Function Prototypes */
int insert_at_last(DList **head, DList **tail, int data);
void print_list(DList *head);
int insert_at_first(DList **head, DList **tail, int data);
int convert_to_list(DList **head, DList **tail, char *str);
int is_valid(char *argv[], int argc);
void remove_leading_zeros(DList **head, DList **tail);
int compare(DList *head1, DList *head2);
int addition(DList *head1, DList *tail1, DList *head2, DList *tail2, DList **head3, DList **tail3);
int subtraction(DList *head1, DList *tail1, DList *head2, DList *tail2, DList **head3, DList **tail3);
int multiplication(DList *head1, DList *tail1, DList *head2, DList *tail2, DList **head3, DList **tail3);
int division(DList *head1, DList *tail1, DList *head2, DList *tail2, DList **head3, DList **tail3);

#endif