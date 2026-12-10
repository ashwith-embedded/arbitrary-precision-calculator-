#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;
    node *temp2 = tail2;

    node *headp = NULL;
    node *tailp = NULL;
    node *headsum = NULL;
    node *tailsum = NULL;
    node *headnew = NULL;
    node *tailnew = NULL;

    int carry, i;
    int digit2;
    int product;
    int digit;
    int shift = 0;

    while(temp2 != NULL)
    {
        carry = 0;
        temp1 = tail1;
        digit2 = temp2 -> data;

        /* Multiply operand 1 by the current digit */
        while(temp1 != NULL)
        {
            product = temp1 -> data * digit2 + carry;

            digit = product % 10;
            carry = product / 10;

            insert_first(&headp, &tailp, digit);

            temp1 = temp1 -> prev; 
            
        }

        /* Insert any remaining carry */
        if(carry != 0)
        {
            insert_first(&headp, &tailp, carry);
        }

        /* Shift the partial product by appending zeros */
        for(i = 0;i < shift;i++)
        {
            insert_last(&headp, &tailp, 0);
        }

        /* First partial product becomes the accumulated sum */
        if(headsum == NULL)
        {
            headsum = headp;
            tailsum = tailp;

            headp = NULL;
            tailp = NULL;
        }
        else
        {
            /* Add the current partial product to the accumulated sum */
            addition(tailp, tailsum, &headnew, &tailnew);

            /* Free the previous accumulated sum */
            delete_list(&headp,&tailp);

            /* The new sum becomes the accumulated sum */
            delete_list(&headsum,&tailsum);

            headsum = headnew;
            tailsum = tailnew;
           

            headp = NULL;
            tailp = NULL;
            headnew = NULL;
            tailnew = NULL;

        }

        temp2 = temp2 -> prev;
        shift++;

    }

    // Remove leading zeros from the result
    remove_pre_zeros(&headsum);

    /* Return the final result */
    *headR = headsum;
    *tailR = tailsum;

}
