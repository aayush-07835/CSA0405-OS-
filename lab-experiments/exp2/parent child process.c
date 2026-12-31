#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    pid_t pid;
    int a, b, i, fact = 1;

    pid = fork();

    if (pid < 0)
    {
        printf("\nUnable to create the process");
    }
    else if (pid == 0)
    {
        printf("\nChild process started");
        printf("\nEnter the value to compute odd or even: ");
        scanf("%d", &a);

        if (a % 2 == 0)
        {
            printf("\nEven number: %d", a);
        }
        else
        {
            printf("\nOdd number: %d", a);
        }

        printf("\nChild is terminated");
    }
    else
    {
        printf("\nParent process");
        wait(NULL);

        printf("\nEnter value to compute factorial: ");
        scanf("%d", &b);

        for (i = 1; i <= b; i++)
        {
            fact *= i;
        }

        printf("\nThe factorial of %d is %d", b, fact);
        printf("\nThe parent says bye!!");
    }

    return 0;
}