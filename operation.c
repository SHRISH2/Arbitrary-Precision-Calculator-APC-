#include "headers.h"

/* Compares two lists; returns 1 if L1 > L2, -1 if L2 > L1, 0 if equal */
int compare(DList *head1, DList *head2)
{
    /* Skip leading zeros to align numbers for comparison */
    while (head1 != NULL && head1->data == 0 && head1->next != NULL) head1 = head1->next;
    while (head2 != NULL && head2->data == 0 && head2->next != NULL) head2 = head2->next;

    /* Check length differences */
    int len1 = 0, len2 = 0;
    DList *temp1 = head1, *temp2 = head2;

    while (temp1 != NULL) { len1++; temp1 = temp1->next; }
    while (temp2 != NULL) { len2++; temp2 = temp2->next; }

    if (len1 > len2) return 1;
    if (len2 > len1) return -1;

    /* Compare digit by digit if lengths are identical */
    while (head1 != NULL && head2 != NULL)
    {
        int v1 = (head1->data < 0) ? -(head1->data) : head1->data;
        int v2 = (head2->data < 0) ? -(head2->data) : head2->data;

        if (v1 > v2) return 1;
        if (v2 > v1) return -1;
        
        head1 = head1->next;
        head2 = head2->next;
    }

    return 0; // Lists represent the same value
}

/* Performs basic addition on two positive linked lists */
int addition(DList *head1, DList *tail1, DList *head2, DList *tail2, DList **head3, DList **tail3)
{
    int carry = 0;
    int sum = 0;

    /* Traverse backwards from tails until digits and carry are exhausted */
    while (tail1 != NULL || tail2 != NULL || carry != 0)
    {
        int val1 = (tail1 != NULL) ? ((tail1->data < 0) ? -(tail1->data) : tail1->data) : 0;
        int val2 = (tail2 != NULL) ? ((tail2->data < 0) ? -(tail2->data) : tail2->data) : 0;

        sum = val1 + val2 + carry;
        carry = sum / 10;
        
        /* Insert current digit into the result list */
        if (insert_at_first(head3, tail3, sum % 10) == FAILURE)
        {
            return FAILURE;
        }

        if (tail1 != NULL) tail1 = tail1->prev;
        if (tail2 != NULL) tail2 = tail2->prev;
    }

    return SUCCESS;
}

/* Performs subtraction by finding the difference between absolute values */
int subtraction(DList *head1, DList *tail1, DList *head2, DList *tail2, DList **head3, DList **tail3)
{
    /* Determine which number is larger to ensure positive difference */
    int res = compare(head1, head2);
    DList *t1, *t2;

    if (res == 0) {
        insert_at_first(head3, tail3, 0);
        return SUCCESS;
    } else if (res == 1) {
        t1 = tail1; t2 = tail2;
    } else {
        t1 = tail2; t2 = tail1;
    }

    int borrow = 0;
    while (t1 != NULL)
    {
        int v1 = (t1->data < 0) ? -(t1->data) : t1->data;
        int v2 = (t2 != NULL) ? ((t2->data < 0) ? -(t2->data) : t2->data) : 0;

        int val1 = v1 - borrow;
        int val2 = v2;

        /* Apply borrow logic if current digit is smaller than divisor digit */
        if (val1 < val2) {
            val1 += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }

        insert_at_first(head3, tail3, val1 - val2);
        t1 = t1->prev;
        if (t2 != NULL) t2 = t2->prev;
    }

    /* Clean up the result */
    remove_leading_zeros(head3, tail3);
    return SUCCESS;
}

/* Division using the schoolbook (digit-by-digit) method */
int division(DList *head1, DList *tail1, DList *head2, DList *tail2, DList **reshead, DList **restail)
{
    /* Safety check for zero divisor */
    if (head2->data == 0 && head2->next == NULL)
    {
        printf("Error: Division by zero.\n");
        return FAILURE;
    }

    /* Track if the final quotient should be negative */
    int is_res_negative = 0;
    if ((head1->data < 0 && head2->data >= 0) || (head1->data >= 0 && head2->data < 0))
    {
        is_res_negative = 1;
    }

    /* Return 0 immediately if dividend is smaller than divisor */
    if (compare(head1, head2) == -1)
    {
        insert_at_first(reshead, restail, 0);
        return SUCCESS;
    }

    DList *current_val_h = NULL, *current_val_t = NULL;
    DList *temp_h1 = head1;

    /* Process dividend digits from left to right */
    while (temp_h1 != NULL)
    {
        int digit = (temp_h1->data < 0) ? -(temp_h1->data) : temp_h1->data;
        insert_at_last(&current_val_h, &current_val_t, digit);

        remove_leading_zeros(&current_val_h, &current_val_t);

        int count = 0;
        /* Count how many times divisor fits into current segment */
        while (compare(current_val_h, head2) != -1)
        {
            DList *next_h = NULL, *next_t = NULL;
            subtraction(current_val_h, current_val_t, head2, tail2, &next_h, &next_t);
            current_val_h = next_h;
            current_val_t = next_t;
            count++;
        }

        insert_at_last(reshead, restail, count);
        temp_h1 = temp_h1->next;
    }

    remove_leading_zeros(reshead, restail);

    /* Apply sign to result head if necessary */
    if (is_res_negative && (*reshead)->data != 0)
    {
        (*reshead)->data = -((*reshead)->data);
    }

    return SUCCESS;
}

/* Multiplication using digit-by-digit accumulation */
int multiplication(DList *head1, DList *tail1, DList *head2, DList *tail2, DList **reshead, DList **restail)
{
    /* Identify result sign */
    int is_res_negative = 0;
    if ((head1->data < 0 && head2->data >= 0) || (head1->data >= 0 && head2->data < 0))
    {
        is_res_negative = 1;
    }

    /* Return 0 if either operand is zero */
    if ((head1->data == 0 && head1->next == NULL) || (head2->data == 0 && head2->next == NULL))
    {
        insert_at_first(reshead, restail, 0);
        return SUCCESS;
    }

    insert_at_first(reshead, restail, 0);

    int shift = 0;
    DList *t2 = tail2; 

    /* Multiply list1 by each digit of list2 */
    while (t2 != NULL)
    {
        DList *newHead = NULL, *newTail = NULL;
        DList *t1 = tail1;
        int carry = 0;

        while (t1 != NULL)
        {
            int v1 = (t1->data < 0) ? -(t1->data) : t1->data;
            int v2 = (t2->data < 0) ? -(t2->data) : t2->data;

            int prod = (v1 * v2) + carry;
            insert_at_first(&newHead, &newTail, prod % 10);
            carry = prod / 10;
            t1 = t1->prev;
        }

        if (carry) insert_at_first(&newHead, &newTail, carry);

        /* Add trailing zeros for decimal alignment */
        for (int i = 0; i < shift; i++) insert_at_last(&newHead, &newTail, 0);

        DList *finalHead = NULL, *finalTail = NULL;
        addition(*reshead, *restail, newHead, newTail, &finalHead, &finalTail);

        /* Update main result list */
        *reshead = finalHead;
        *restail = finalTail;

        shift++;
        t2 = t2->prev;
    }

    remove_leading_zeros(reshead, restail);

    /* Attach negative sign to head data if required */
    if (is_res_negative && (*reshead)->data != 0)
    {
        (*reshead)->data = -((*reshead)->data);
    }

    return SUCCESS;
}