#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node
{
    char *data;
    struct Node *next;
    struct Node *prev;
} Node;

Node *insert_at_start(Node *head, char value[]);
Node *insert_at_end(Node *head, char value[]);

Node *new_node(char value[]);
void print_list(Node *head);

int main()
{

    Node *head = new_node("A");

    head->next = new_node("B");
    head->next->prev = head;

    head->next->next = new_node("C");
    head->next->next->prev = head->next;

    head->next->next->next = new_node("D");
    head->next->next->next->prev = head->next->next;

    Node *temp = head;
    printf("Before inserts: \n");
    print_list(temp);

    //Node *temp_start = temp;
    temp = insert_at_start(temp, "X");
    printf("Insert at start: \n");
    print_list(temp);

    //Node *temp_end = temp;
    temp = insert_at_end(temp, "Y");
    printf("Insert at end: \n");
    print_list(temp);

    return 0;
}

Node *insert_at_start(Node *head, char value[])
{
    Node *n = new_node(value);
 
    n->next = head;
    if (head != NULL)
        head->prev = n;
 
    return n;
}

Node *insert_at_end(Node *head, char value[])
{
    Node *n = new_node(value);

    if (head == NULL)
        return n;

    Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = n;
    n->prev = temp;

    return head;
}

/*
* Earlier version of insert_at_end, kept for reference. This one works;
* I replaced it with a shorter loop. Bugs I fixed along the way:
*
* 1. I didn't handle an empty list. If head was NULL, the while loop never
*    ran, so n was never linked in (and leaked), and I returned NULL
*    instead of the new node.
*
* 2. I had temp->next->prev = temp->next;, which points n->prev at n
*    itself, not at the node before it. It only seemed to work because
*    n->prev = temp; on the next line overwrote it. Once I commented that
*    line out, the back link pointed at the node itself.
*
* 3. printf(temp->data); used the node's string as the format string. Any
*    '%' in the data would make printf read arguments that don't exist.
*    I fixed it with printf("%s\n", temp->data);.
*
* Note to self: temp = head copies the pointer, not the list. Moving temp
* never changes head, but temp->next = n changes a node that head can also
* reach. That's why printing head showed the new node at the end.
*
* The replacement walks with while (temp->next != NULL) and stops on the
* last node, so it doesn't need the if/break.
*/

/*
Node *insert_at_end(Node *head, char value[])
{
    printf("\n");
    Node *n = new_node(value);

    printf("----------------1----------------\n");
    print_list(head);
    printf("---------------------------------\n");

    if (head == NULL) {
        head = n;
        return head;
    }

    Node *temp = head;

    while (temp != NULL)
    {
        printf("----------------?----------------\n");
        print_list(temp);
        printf("%s\n", temp->data);
        printf("\n");
        printf("---------------------------------\n");
        if (temp->next == NULL)
        {
            temp->next = n;
            n->prev = temp;
            break;
        }
        temp = temp->next;
    }
    printf("------------------------------------------------------------------\n");

    printf("----------------H----------------\n");
    print_list(head);
    printf("---------------------------------\n");

    printf("----------------N----------------\n");
    print_list(n);
    printf("---------------------------------\n");

    printf("----------------T----------------\n");
    print_list(head);
    printf("---------------------------------\n");

    return head;
}
*/
void find()
{
}

void delete()
{
}

// Helper Functions

Node *new_node(char value[])
{
    Node *node = malloc(sizeof(Node));
    char *data = malloc(strlen(value) + 1);
    if (node == NULL || data == NULL)
    {
        fprintf(stderr, "Error: malloc failed in new_node()\n");
        exit(EXIT_FAILURE);
    }
    strcpy(data, value);
    node->data = data;
    node->next = NULL;
    node->prev = NULL;
    return node;
}

void print_list(Node *head)
{
    struct Node *temp = head;
    while (temp != NULL)
    {
        printf(temp->data);
        temp->next != NULL
            ? printf(" <-> ")
            : printf("\n");
        temp = temp->next;
    }
}
