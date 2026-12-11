#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *llink, *rlink;
};

struct node *head;

void insert(int x)
{
    struct node *p = malloc(sizeof(struct node));

    p->data = x;

    p->rlink = head;
    p->llink = head->llink;

    head->llink->rlink = p;
    head->llink = p;
}

void deleteNode(int x)
{
    struct node *p = head->rlink;

    while(p != head && p->data != x)
        p = p->rlink;

    if(p == head)
    {
        printf("Element not found\n");
        return;
    }

    p->llink->rlink = p->rlink;
    p->rlink->llink = p->llink;

    free(p);
    printf("Deleted\n");
}

void forward()
{
    struct node *p = head->rlink;

    printf("Forward: ");

    while(p != head)
    {
        printf("%d ", p->data);
        p = p->rlink;
    }

    printf("\n");
}

void backward()
{
    struct node *p = head->llink;

    printf("Backward: ");

    while(p != head)
    {
        printf("%d ", p->data);
        p = p->llink;
    }

    printf("\n");
}

void verify()
{
    struct node *p = head;

    do
    {
        if(p != p->llink->rlink ||
           p != p->rlink->llink)
        {
            printf("Invalid links\n");
            return;
        }

        p = p->rlink;

    } while(p != head);

    printf("Links verified\n");
}

int main()
{
    int ch, x;

    head = malloc(sizeof(struct node));

    head->rlink = head;
    head->llink = head;

    while(1)
    {
        printf("\n1.Insert\n2.Delete\n");
        printf("3.Forward\n4.Backward\n");
        printf("5.Verify\n6.Exit\n");

        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &x);
                insert(x);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &x);
                deleteNode(x);
                break;

            case 3:
                forward();
                break;

            case 4:
                backward();
                break;

            case 5:
                verify();
                break;

            case 6:
                return 0;
        }
    }
}
