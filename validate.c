#include "headers.h"
int is_valid(char *argv[], int argc)
{
    if (argc < 4)
    {
        return FAILURE;
    }

    /* Validate Operands (argv[1] and argv[3]) */
    for (int i = 1; i <= 3; i += 2)
    {
        int j = 0;
        if (argv[i][j] == '+' || argv[i][j] == '-')
        {
            j++;
        }
        if (argv[i][j] == '\0')
        {
            return FAILURE;
        }
        while (argv[i][j] != '\0')
        {
            if (argv[i][j] < '0' || argv[i][j] > '9')
            {
                return FAILURE;
            }
            j++;
        }
    }

    /* Validate Operator (argv[2]) */
    if (argv[2][1] != '\0')
    {
        return FAILURE;
    }
    char op = argv[2][0];
    if (op != '+' && op != '-' && op != 'x' && op != 'X'  && op != '/' && op != '^' && op != '%')
    {
        return FAILURE;
    }

    /* Remove Leading Zeros for argv[1] */
    int start = 0;
    if (argv[1][0] == '+' || argv[1][0] == '-') start = 1;
    while (argv[1][start] == '0' && argv[1][start + 1] != '\0')
    {
        for (int k = start; argv[1][k] != '\0'; k++)
        {
            argv[1][k] = argv[1][k + 1];
        }
    }

    /* Remove Leading Zeros for argv[3] */
    start = 0;
    if (argv[3][0] == '+' || argv[3][0] == '-') start = 1;
    while (argv[3][start] == '0' && argv[3][start + 1] != '\0')
    {
        for (int k = start; argv[3][k] != '\0'; k++)
        {
            argv[3][k] = argv[3][k + 1];
        }
    }

    return SUCCESS;
}

void remove_leading_zeros(DList **head, DList **tail) {
    while (*head != NULL && (*head)->data == 0 && (*head)->next != NULL) {
        DList *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}