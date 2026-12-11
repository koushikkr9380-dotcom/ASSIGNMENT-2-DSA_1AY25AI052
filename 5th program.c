#include <stdio.h>
#include <stdlib.h>

struct node
{
    int row, col, value;
    struct node *right, *down;
};

int main()
{
    int r, c, n, i, j, x, y, v;
    int sum;

    struct node *row[20], *col[20], *p;

    printf("Enter rows, columns and terms: ");
    scanf("%d%d%d", &r, &c, &n);

    for(i = 0; i < r; i++)
    {
        row[i] = malloc(sizeof(struct node));
        row[i]->right = row[i];
    }

    for(i = 0; i < c; i++)
    {
        col[i] = malloc(sizeof(struct node));
        col[i]->down = col[i];
    }

    for(i = 0; i < n; i++)
    {
        printf("Enter row, column and value: ");
        scanf("%d%d%d", &x, &y, &v);

        p = malloc(sizeof(struct node));

        p->row = x;
        p->col = y;
        p->value = v;

        p->right = row[x]->right;
        row[x]->right = p;

        p->down = col[y]->down;
        col[y]->down = p;
    }

    printf("\nSparse Matrix:\n");

    for(i = 0; i < r; i++)
    {
        p = row[i]->right;

        for(j = 0; j < c; j++)
        {
            if(p != row[i] && p->col == j)
            {
                printf("%d ", p->value);
                p = p->right;
            }
            else
                printf("0 ");
        }
        printf("\n");
    }

    printf("\nColumn Sums:\n");

    for(i = 0; i < c; i++)
    {
        sum = 0;
        p = col[i]->down;

        while(p != col[i])
        {
            sum += p->value;
            p = p->down;
        }

        printf("Column %d = %d\n", i, sum);
    }

    printf("Total nodes = %d\n",
           (r > c ? r : c) + n + 1);

    return 0;
}
