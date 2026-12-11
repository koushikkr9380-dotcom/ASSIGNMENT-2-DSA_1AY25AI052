#include <stdio.h>

#define SIZE 12

int memory[SIZE];
int top[10], boundary[10], n;

void display()
{
    int i;

    printf("\nMemory: ");
    for(i = 0; i < SIZE; i++)
        printf("%d ", memory[i]);

    printf("\nTop: ");
    for(i = 0; i < n; i++)
        printf("%d ", top[i]);

    printf("\nBoundary: ");
    for(i = 0; i < n; i++)
        printf("%d ", boundary[i]);

    printf("\n");
}

void add(int s, int item)
{
    int i, j;

    if(top[s] == boundary[s])
    {
        for(j = s + 1; j < n; j++)
            if(top[j] < boundary[j])
                break;

        if(j == n)
        {
            printf("Memory full\n");
            return;
        }

        for(i = j; i > s; i--)
        {
            int k;
            for(k = top[i]; k >= boundary[i-1]; k--)
                memory[k+1] = memory[k];

            top[i]++;
            boundary[i-1]++;
        }
    }

    memory[++top[s]] = item;
    display();
}

void delete(int s)
{
    if(top[s] < 0)
        printf("Stack empty\n");
    else
    {
        printf("Deleted: %d\n", memory[top[s]--]);
        display();
    }
}

int main()
{
    int i, ch, s, x;

    printf("Enter number of stacks: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        top[i] = -1;
        boundary[i] = (i+1) * (SIZE/n) - 1;
    }

    boundary[n-1] = SIZE-1;

    while(1)
    {
        printf("\n1.Push 2.Pop 3.Exit\n");
        scanf("%d", &ch);

        if(ch == 3)
            break;

        printf("Enter stack number: ");
        scanf("%d", &s);

        if(s < 0 || s >= n)
        {
            printf("Invalid stack\n");
            continue;
        }

        if(ch == 1)
        {
            printf("Enter value: ");
            scanf("%d", &x);
            add(s, x);
        }
        else if(ch == 2)
            delete(s);
    }

    return 0;
}
