#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    int digit1, digit2, digit;
    int sum, carry = 0;

    while(tail1 != NULL || tail2 != NULL)
    {
        // Get digits from both operands
        digit1 = (tail1 != NULL) ? tail1 -> data : 0;
        digit2 = (tail2 != NULL) ? tail2 -> data : 0;

        // Adding two digits along with the previous carry
        sum = digit1 + digit2 + carry;

        // Extracting the result digit and calculating the carry
        digit = sum % 10;
        carry = sum / 10;

        insert_first(headR, tailR, digit);

        // Move to the previous digit in the first operand
        if(tail1 != NULL)
        {
            tail1 = tail1 -> prev;
        }

        // Move to the previous digit in the second operand
        if(tail2 != NULL)
        {
            tail2 = tail2 -> prev;
        }

    }

    //Inserting the remaining carry
    if(carry != 0)
    {
         insert_first(headR, tailR, carry);
    }

}
