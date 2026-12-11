#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

char *stack;
int top = -1, size = 4;

void push(char c)
{
    if (top == size - 1)
    {
        char *temp;
        temp = realloc(stack, size * 2);

        if (temp == NULL)
        {
            printf("Memory error");
            exit(1);
        }

        stack = temp;
        printf("Stack grew from %d to %d\n", size, size * 2);
        size *= 2;
    }

    stack[++top] = c;
}

char pop()
{
    return stack[top--];
}

int prec(char c)
{
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/' || c == '%') return 2;
    return 0;
}

int main()
{
    char infix[100], postfix[100];
    int i, j = 0, a, b, val[100], t = -1;

    stack = malloc(size);

    printf("Enter infix expression: ");
    scanf("%s", infix);

    for (i = 0; infix[i]; i++)
    {
        char c = infix[i];

        if (isdigit(c))
            postfix[j++] = c;

        else if (c == '(')
            push(c);

        else if (c == ')')
        {
            while (top != -1 && stack[top] != '(')
                postfix[j++] = pop();

            if (top == -1)
            {
                printf("Invalid expression");
                free(stack);
                return 0;
            }

            pop();
        }

        else
        {
            while (top != -1 && stack[top] != '(' &&
                   prec(stack[top]) >= prec(c))
                postfix[j++] = pop();

            push(c);
        }
    }

    while (top != -1)
    {
        if (stack[top] == '(')
        {
            printf("Unbalanced parentheses");
            free(stack);
            return 0;
        }

        postfix[j++] = pop();
    }

    postfix[j] = '\0';

    printf("Postfix expression: %s\n", postfix);

    for (i = 0; postfix[i]; i++)
    {
        char c = postfix[i];

        if (isdigit(c))
            val[++t] = c - '0';

        else
        {
            b = val[t--];
            a = val[t--];

            switch (c)
            {
                case '+': val[++t] = a + b; break;
                case '-': val[++t] = a - b; break;
                case '*': val[++t] = a * b; break;

                case '/':
                    if (b == 0)
                    {
                        printf("Division by zero");
                        free(stack);
                        return 0;
                    }
                    val[++t] = a / b;
                    break;

                case '%':
                    if (b == 0)
                    {
                        printf("Division by zero");
                        free(stack);
                        return 0;
                    }
                    val[++t] = a % b;
                    break;
            }
        }
    }

    printf("Result = %d\n", val[t]);

    free(stack);
    return 0;
}
