#include <stdio.h>
#include <stdlib.h>

struct Job
{
    int id;
    char name[30];
};

int main()
{
    struct Job *q;
    int front = 0, rear = -1;
    int count = 0, cap = 4, ch, i;

    q = malloc(cap * sizeof(struct Job));

    while (1)
    {
        printf("\n1.Add Job\n2.Process Job");
        printf("\n3.Display\n4.Show Status\n5.Exit");
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        if (ch == 1)
        {
            if (count == cap)
            {
                struct Job *temp;
                temp = malloc(cap * 2 * sizeof(struct Job));

                for (i = 0; i < count; i++)
                    temp[i] = q[(front + i) % cap];

                free(q);
                q = temp;
                cap *= 2;
                front = 0;
                rear = count - 1;

                printf("Queue resized to %d\n", cap);
            }

            rear = (rear + 1) % cap;

            printf("Enter job ID and name: ");
            scanf("%d %s", &q[rear].id, q[rear].name);

            count++;
        }
        else if (ch == 2)
        {
            if (count == 0)
                printf("Queue Empty\n");
            else
            {
                printf("Processed: %d %s\n",
                       q[front].id, q[front].name);

                front = (front + 1) % cap;
                count--;
            }
        }
        else if (ch == 3)
        {
            for (i = 0; i < count; i++)
            {
                int k = (front + i) % cap;
                printf("%d %s\n", q[k].id, q[k].name);
            }
        }
        else if (ch == 4)
        {
            printf("Front = %d\n", front);
            printf("Rear = %d\n", rear);
            printf("Capacity = %d\n", cap);
        }
        else if (ch == 5)
            break;
    }

    free(q);
    return 0;
}
