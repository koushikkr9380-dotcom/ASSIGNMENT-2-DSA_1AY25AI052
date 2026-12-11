#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node
{
    int data;
    struct node *next;
};

struct node *head = NULL;

void insertFront(int x)
{
    struct node *p = malloc(sizeof(struct node));
    p->data = x;
    p->next = head;
    head = p;
}

void insertEnd(int x)
{
    struct node *p = malloc(sizeof(struct node));
    struct node *t;

    p->data = x;
    p->next = NULL;

    if(head == NULL)
        head = p;
    else
    {
        t = head;
        while(t->next != NULL)
            t = t->next;

        t->next = p;
    }
}

void deleteKey(int x)
{
    struct node *t = head, *prev = NULL;

    while(t != NULL && t->data != x)
    {
        prev = t;
        t = t->next;
    }

    if(t == NULL)
        printf("Element not found\n");
    else
    {
        if(prev == NULL)
            head = t->next;
        else
            prev->next = t->next;

        free(t);
        printf("Deleted\n");
    }
}

void search(int x)
{
    struct node *t = head;

    while(t != NULL)
    {
        if(t->data == x)
        {
            printf("Element found\n");
            return;
        }
        t = t->next;
    }

    printf("Not found\n");
}

void display()
{
    struct node *t = head;

    while(t != NULL)
    {
        printf("%d ", t->data);
        t = t->next;
    }
    printf("\n");
}

void length()
{
    struct node *t = head;
    int c = 0;

    while(t != NULL)
    {
        c++;
        t = t->next;
    }

    printf("Length = %d\n", c);
}

void reverse()
{
    struct node *prev = NULL, *cur = head, *next;

    while(cur != NULL)
    {
        next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }

    head = prev;
}

void palindrome()
{
    char str[50];
    char stack[50], queue[50];
    int i, top = -1, front = 0;

    printf("Enter word: ");
    scanf("%s", str);

    for(i = 0; str[i]; i++)
    {
        stack[++top] = str[i];
        queue[i] = str[i];
    }

    for(i = 0; i < strlen(str); i++)
    {
        if(stack[top--] != queue[front++])
        {
            printf("Not Palindrome\n");
            return;
        }
    }

    printf("Palindrome\n");
}

int main()
{
    int ch, x;

    while(1)
    {
        printf("\n1.Insert Front\n2.Insert End\n");
        printf("3.Delete\n4.Search\n5.Display\n");
        printf("6.Length\n7.Reverse\n8.Palindrome\n9.Exit\n");

        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                scanf("%d", &x);
                insertFront(x);
                break;

            case 2:
                scanf("%d", &x);
                insertEnd(x);
                break;

            case 3:
                scanf("%d", &x);
                deleteKey(x);
                break;

            case 4:
                scanf("%d", &x);
                search(x);
                break;

            case 5:
                display();
                break;

            case 6:
                length();
                break;

            case 7:
                reverse();
                break;

            case 8:
                palindrome();
                break;

            case 9:
                return 0;
        }
    }
}
