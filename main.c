/*
| 
| Name : Shrish Rahav G
| Batch No : 25040_004
| Project : APC
|
*/

#include "headers.h"

int main(int argc, char *argv[])
{
    /* Variable Declarations */
    DList *head1 = NULL, *tail1 = NULL;
    DList *head2 = NULL, *tail2 = NULL;
    DList *head3 = NULL, *tail3 = NULL;

    /* 1. Call Validate Function */
    if (is_valid(argv, argc) == FAILURE)
    {
        printf("Error: Invalid Arguments\n");
        printf("Usage: ./apc <operand1> <operator> <operand2>\n");
        return FAILURE;
    }

    /* 2. Call String to List Conversion */
    // Passing addresses to update the head and tail pointers
    if (convert_to_list(&head1, &tail1, argv[1]) == FAILURE ||
        convert_to_list(&head2, &tail2, argv[3]) == FAILURE)
    {
        printf("Error: Memory allocation failed during conversion\n");
        return FAILURE;
    }

    /* 3. Switch Case for Operations */
    char operator = argv[2][0];
    switch (operator)
    {
        case '+':
            addition(head1, tail1, head2, tail2, &head3, &tail3);
            printf("Result: ");
            print_list(head3);
            break;

        case '-':
            printf("Result: "); // 1. Print the label first
            
            int res = compare(head1, head2);
            
            if (res == -1) // 2. If Operand2 is bigger, print sign before digits
            {
                printf("-");
                subtraction(head1, tail1, head2, tail2, &head3, &tail3);
            }
            else
            {
                subtraction(head1, tail1, head2, tail2, &head3, &tail3);
            }
            
            print_list(head3); // 3. Print the actual digits
            break;

        case 'x':
        case 'X':
            multiplication(head1, tail1, head2, tail2, &head3, &tail3);
            printf("Result: ");
            print_list(head3);
            break;

        case '/':
            if (head2->data == 0 && head2->next == NULL) 
            {
                printf("Error: Division by zero\n");
            }
            else 
            {
                division(head1, tail1, head2, tail2, &head3, &tail3);
                printf("Result: ");
                print_list(head3);
            }
            break;

        default:
            printf("Error: Unsupported operator '%c'\n", operator);
            return FAILURE;
    }

    return SUCCESS;
}