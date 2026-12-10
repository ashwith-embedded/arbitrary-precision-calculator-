#include "apc.h"

void division(node *head1, node *tail1, node *head2, node *tail2, node **headR, node **tailR, node **headfract, node **tailfract)
{

    node *headRem = NULL, *tailRem = NULL;
    node *headNew = NULL, *tailNew = NULL;

    node *temp = NULL;

    int quotient = 0, i;
    int digit;

    /* Check division by zero */

    if(head2 == NULL || head2 -> data == 0 && head2 -> next == NULL)
    {
        printf("ERROR : Division By Zero!\n");
        return;
    }

     /* Copy dividend into the remainder list */

     temp = head1;

     while(temp != NULL)
     {
        insert_last(&headRem, &tailRem, temp -> data);
        temp = temp -> next;
     }

     /* Repeated subtraction */

     while(compare_list(headRem, head2) != OPERAND2)
     {
        /* Subtracting divisor from current remainder */
        subtraction(tailRem, tail2, &headNew, &tailNew);

        /* Removing the previous remainder list */
        delete_list(&headRem, &tailRem);

        /* Updating remainder to the new difference */
        headRem = headNew;
        tailRem = tailNew;

        /* Clearing temporary pointers without freeing the list */
        headNew = NULL;
        tailNew = NULL;

        quotient++;

     }

     /* Converting integer quotient into a digit-by-digit list */

     if(quotient == 0)
     {
        insert_first(headR, tailR, 0);
     }
     else
     {
        while(quotient != 0)
        {
            digit = quotient % 10;
            quotient /= 10;
            insert_first(headR, tailR, digit);
        }
     }

     /*Generating 10 fractional digits */
     for(i = 0;i < 10;i++)
     {
        digit = 0;

        /* If remainder is zero*/
        if(headRem != NULL && headRem -> data == 0 && headRem -> next == NULL)
        {
            insert_last(headfract, tailfract, 0);
            continue;
        }

        /* Multiplying remainder by 10 */
        insert_last(&headRem, &tailRem, 0);

        /* Find the next decimal digit using subtraction */
        while(compare_list(headRem, head2) != OPERAND2)
        {
            subtraction(tailRem, tail2, &headNew, &tailNew);

            delete_list(&headRem, &tailRem);

            headRem = headNew;
            tailRem = tailNew;

            headNew = NULL;
            tailNew = NULL;

            digit++;
        }

        /* Storing the fractional digit */
        insert_last(headfract, tailfract, digit);


     }

     /* Free the final remainder list */

     delete_list(&headRem,&tailRem);

}
