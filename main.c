#include<stdio.h>
#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL, *headfract = NULL, *tailfract = NULL;

    // Validation

	if(argc != 4)
	{
		printf("Invalid argument");
		return -1;
	}

	//Operator Validation

	char oper = argv[2][0];

	if(argv[2][1] != '\0' || (oper != '+' && oper != '-' && oper != '*' &&
		 oper != 'X' && oper != 'x' && oper != '/'))
	{
		printf("Enter valid operator");
		return -1;
	}


	//Operand Validation
	if(validate_operand(argv[1]) == FAILURE)
	{
    	printf("Invalid operand\n");
    	return -1;
	}

	if(validate_operand(argv[3]) == FAILURE)
	{
    	printf("Invalid operand\n");
    	return -1;
	}

	int sign1 = 1, sign2 = 1, Rsign = 1;

	if (argv[1][0] == '-')
    	sign1 = -1;

	if (argv[3][0] == '-')
    	sign2 = -1;

	if(create_list(argv[1],&head1,&tail1) == FAILURE)
	{
		printf("list creation is failed");
		return FAILURE;
	}

	if(create_list(argv[3],&head2,&tail2) == FAILURE)
	{
		printf("list creation is failed");
		return FAILURE;
	}
	

	remove_pre_zeros(&head1);
	remove_pre_zeros(&head2);


	if (oper == '+' || oper == '-')
	{
		int effective_sign2;
		int cmp;

		effective_sign2 = (oper == '-') ? -sign2 : sign2;
		cmp = compare_list(head1, head2);

		if (sign1 == effective_sign2)
		{
			addition(tail1, tail2, &headR, &tailR);
			Rsign = sign1;
		}
		else if (cmp == SAME)
		{
			insert_first(&headR, &tailR, 0);
			Rsign = 1;
		}
		else if (cmp == OPERAND1)
		{
			subtraction(tail1, tail2, &headR, &tailR);
			Rsign = sign1;
		}
		else
		{
			subtraction(tail2, tail1, &headR, &tailR);
			Rsign = effective_sign2;
		}

		printf("The Result is : ");

		if (Rsign == -1 &&
			!(headR->data == 0 && headR->next == NULL))
		{
			printf("-");
		}

		print_list(headR);
		printf("\n");

		delete_list(&headR, &tailR);

	}

    else
    {
        switch (oper)
        {
            case 'x':
            case 'X':
                multiplication(tail1, tail2, &headR, &tailR);

                Rsign = sign1 * sign2;

                printf("The Result is : ");

                if (Rsign == -1 &&
                    !(headR->data == 0 && headR->next == NULL))
                {
                    printf("-");
                }

                print_list(headR);
                printf("\n");

                delete_list(&headR, &tailR);
                break;

            case '/':
                division(head1, tail1, head2, tail2,
                         &headR, &tailR,
                         &headfract, &tailfract);

                if (headR != NULL)
                {
                    Rsign = sign1 * sign2;

                    printf("The Result is : ");

                    if (Rsign == -1 &&
                        !(headR->data == 0 &&
                          headR->next == NULL))
                    {
                        printf("-");
                    }

                    print_list(headR);
                    printf(".");
                    print_list(headfract);
                    printf("\n");
                }

                delete_list(&headfract, &tailfract);
                delete_list(&headR, &tailR);
                break;

            default:
                printf("Invalid operator\n");
        }
    }
}