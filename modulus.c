#include "header.h"

void modulus(Node *head1, Node *head2,
             Node **head_res, Node **tail_res)
{
    Node *head_quot = NULL, *tail_quot = NULL;
    Node *head_rem = NULL, *tail_rem = NULL;
    Node *temp;

    division(head1, head2,
             &head_quot, &tail_quot,
             &head_rem, &tail_rem);

    temp = head_rem;

    while (temp != NULL)
    {
        insert_last(head_res, tail_res, temp->data);
        temp = temp->next;
    }

    free_list(&head_quot, &tail_quot);
    free_list(&head_rem, &tail_rem);
}