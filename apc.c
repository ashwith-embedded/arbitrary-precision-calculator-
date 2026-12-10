#include<ctype.h>
#include "apc.h"
// Function definitions


int insert_first(node **head, node **tail, int data)
{
    node *newnode = malloc(sizeof(node));
    if (newnode == NULL) 
    {
        return FAILURE; // Allocation failed
    }

    // Set node values safely AFTER malloc check
    newnode->data = data;
    newnode->prev = NULL;

    if (*head == NULL) { 
        // Case 1: List is empty
        newnode->next = NULL;
        *head = newnode;
        *tail = newnode;
    }
    else 
    { 
        // Case 2: List is not empty
        newnode->next = *head;
        (*head)->prev = newnode; // Connect previous head back to new node
        *head = newnode;         // Update head pointer to new node
    }

    return SUCCESS; // Success
}

int insert_last(node **head, node **tail, int data)
{
    node *newnode = malloc(sizeof(node));

    if(newnode == NULL)
    {
        return FAILURE;
    }

    newnode -> data = data;
    newnode -> prev = NULL;
    newnode -> next = NULL;

    if(*head == NULL)
    {
        *head = newnode;
        *tail = newnode;
    }
    else
    {
        newnode -> prev = *tail;
        (*tail) -> next = newnode;
        *tail = newnode;
    }

    return SUCCESS;
}

int delete_list(node **head, node **tail)
{
    if(*head == NULL)
    {
        return SUCCESS;
    }

    if(*head == *tail)
    {
        free(*head);
        *head = NULL;
        *tail = NULL;

        return SUCCESS;
    }

    node *temp;

    while(*head != NULL)
    {
        temp = *head;

        *head = (*head) -> next;

        free(temp);
    }

    *tail = NULL;

    return SUCCESS;
}


int validate_operand(char *str)
{
	int i;

	if(str[0] == '+' || str[0] == '-')
	{
		if(isdigit(str[1]) == 0)
		{
			printf("Invalid Operand");
			return FAILURE;
		}
		i = 1;
	}

	else if(isdigit(str[0]) != 0)
	{
		i = 0;
	}
	else
	{
		printf("Invalid Operand");
		return FAILURE;
	}

	while(str[i] != '\0')
	{
		if(isdigit(str[i]) == 0)
		{
			printf("Invalid Operand");
			return FAILURE;
		}

		i++;
	}

	return SUCCESS;
}

int create_list(char *operand, node **head, node **tail)
{
    // Skip the optional sign
    if (*operand == '+' || *operand == '-')
    {
        operand++;
    }

    while (*operand != '\0')
    {
        node *newnode = malloc(sizeof(node));

        if (newnode == NULL)
        {
            node *temp = *head;

            while(temp != NULL)
            {
                node *next = temp -> next;
                free(temp);
                temp = next;
            }

            *head = NULL;
            *tail = NULL;
            
            return FAILURE;
        }

        newnode->data = *operand - '0';
        newnode->prev = *tail;
        newnode->next = NULL;

        if (*head == NULL)
        {
            *head = newnode;
            *tail = newnode;
        }
        else
        {
            (*tail)->next = newnode;
            *tail = newnode;
        }

        operand++;
    }

    return SUCCESS;
}


void remove_pre_zeros(node **head)
{
    if (*head == NULL)
    {
        return;
    }

    node *temp = *head;

    while (temp->data == 0 && temp->next != NULL)
    {
        *head = temp->next;
        (*head)->prev = NULL;

        free(temp);

        temp = *head;
    }
}

int list_len(node *head)
{
    int count = 0;

    while(head != NULL)
    {
        count++;
        head = head -> next;
    }

    return count;

}

int compare_list(node *head1, node *head2)
{
    int ope1_len, ope2_len;

    ope1_len = list_len(head1);
    ope2_len = list_len(head2);

    if(ope1_len > ope2_len)
    {
        return OPERAND1;
    }

    if(ope2_len > ope1_len)
    {
        return OPERAND2;
    }

    while(head1 != NULL && head2 != NULL)
    {
        if(head1 -> data > head2 -> data)
        {
            return OPERAND1;
        }
        else if(head1 -> data < head2 -> data)
        {
            return OPERAND2;
        }

        head1 = head1 -> next;
        head2 = head2 -> next;
    }

    return SAME;
}

void print_list(node *head)
{
    while(head != NULL)
    {
        printf("%d",head -> data);
        head = head -> next;
    }
    
}



