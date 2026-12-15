#include <unistd.h>
#include <stdio.h>
#include "fct.h"

int main(void)
{
    int choice;

    write(1, "Choose a question (1-7): ", 25);

    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            Q1();
            break;

        case 2:
            Q2();
            break;

        case 3:
            Q3();
            break;

        case 4:
            Q4();
            break;

        case 5:
            Q5();
            break;

        case 6:
            Q6();
            break;
        case 7:
            Q7();
            break;

        default:
            write(1, "Invalid choice.\n", 16);
            break;
    }

    return 0;
}
