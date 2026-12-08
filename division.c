#include "header.h"

static int cmp_div(Node *head1, Node *head2)
{
    Node *t1 = head1, *t2 = head2;
    int c1 = 0, c2 = 0;

    while (t1 != NULL)
    {
        c1++;
        t1 = t1->next;
    }

    while (t2 != NULL)
    {
        c2++;
        t2 = t2->next;
    }

    if (c1 > c2)
        return 1;

    if (c1 < c2)
        return -1;

    t1 = head1;
    t2 = head2;

    while (t1 != NULL)
    {
        if (t1->data > t2->data)
            return 1;

        if (t1->data < t2->data)
            return -1;

        t1 = t1->next;
        t2 = t2->next;
    }

    return 0;
}

void division(Node *head1, Node *head2,
              Node **head_res, Node **tail_res,
              Node **head_rem, Node **tail_rem)
{
    Node *rem_head = NULL, *rem_tail = NULL;
    Node *new_head = NULL, *new_tail = NULL;
    Node *t1 = head1;
    int qdigit;

    while (t1 != NULL)
    {
        insert_last(&rem_head, &rem_tail, t1->data);

        /* Remove leading zeros */
        while (rem_head->data == 0 &&
               rem_head->next != NULL)
        {
            Node *temp = rem_head;
            rem_head = temp->next;
            rem_head->prev = NULL;
            free(temp);
        }

        qdigit = 0;

        while (cmp_div(rem_head, head2) >= 0)
        {
            new_head = NULL;
            new_tail = NULL;

            subtraction(rem_head, head2,
                        &new_head, &new_tail);

            free_list(&rem_head, &rem_tail);

            rem_head = new_head;
            rem_tail = new_tail;

            qdigit++;
        }

        insert_last(head_res, tail_res, qdigit);

        t1 = t1->next;
    }

    /* Remove leading zeros from quotient */
    while ((*head_res)->data == 0 &&
           (*head_res)->next != NULL)
    {
        Node *temp = *head_res;
        *head_res = temp->next;
        (*head_res)->prev = NULL;
        free(temp);
    }

    /* Return remainder */
    *head_rem = rem_head;
    *tail_rem = rem_tail;
}