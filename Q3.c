/*
 * Question 3: Shell exit handling.
 * Allows the user to exit the shell by typing "exit" or
 * pressing Ctrl+D (end-of-file).
 * The read() function returns the number of bytes read.
 */

#include <unistd.h>
#include <string.h>
#include "fct.h"
void Q3()
{
    char command[100];
    char Bye[] = "Bye Bye..\n";
    ssize_t n;

    while (1)
    {
        const char prompt[] = "enseash % ";
        write(1, prompt, sizeof(prompt) - 1);

        n = read(0, command, sizeof(command) - 1);

        if (n <= 0)
        {
            write(1, Bye, sizeof(Bye) - 1);
            break;
        }

        if (command[n - 1] == '\n')
            command[n - 1] = '\0';
        else
            command[n] = '\0';

        if (strncmp(command, "exit", 5) == 0)
        {
            write(1, Bye, sizeof(Bye) - 1);
            break;
        }
    }
}
