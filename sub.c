#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    int digit1, digit2;
    int result;
    int borrow = 0;

    *headR = NULL;
    *tailR = NULL;

    while(tail1 != NULL || tail2 != NULL)
    {
        // Get digits from both operands
        digit1 = (tail1 != NULL) ? tail1 -> data : 0;
        digit2 = (tail2 != NULL) ? tail2 -> data : 0;

        digit1 -= borrow;

        if(digit1 < digit2)
        {
             digit1 += 10;

             borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        // subtracting and storing in result
        result = digit1 - digit2;

        insert_first(headR, tailR, result);

        if(tail1 != NULL)
        {
            tail1 = tail1 -> prev;
        }

        if(tail2 != NULL)
        {
            tail2 = tail2 -> prev;
        }
    }

    /* Removing leading zeros */

    while(*headR != NULL && (*headR) -> data == 0 && (*headR) -> next != NULL)
    {
        node *temp = *headR;

        *headR = (*headR) -> next;

        (*headR)-> prev = NULL;

        free(temp);
    }

}