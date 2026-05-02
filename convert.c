#include "headers.h"
int convert_to_list(DList **head, DList **tail, char *str)
{
    int is_negative = 0;

    /* 1. Handle the sign */
    if (*str == '-')
    {
        is_negative = 1;
        str++; // Skip the '-' character to reach the digits
    }
    else if (*str == '+')
    {
        str++; // Skip the '+' if it exists
    }

    /* 2. Process the digits */
    while (*str)
    {
        /* Ensure the character is a digit */
        if (*str >= '0' && *str <= '9')
        {
            int digit = *str - '0';

            /* 3. Logic to store the sign in the FIRST node only */
            if (is_negative && *head == NULL)
            {
                /* Make the first digit negative (e.g., '5' becomes -5) */
                if (insert_at_last(head, tail, -digit) == FAILURE)
                {
                    return FAILURE;
                }
            }
            else
            {
                /* Normal positive digit insertion */
                if (insert_at_last(head, tail, digit) == FAILURE)
                {
                    return FAILURE;
                }
            }
        }
        else
        {
            /* If non-digit character found, handle error if necessary */
        }
        str++;
    }

    return SUCCESS;
}