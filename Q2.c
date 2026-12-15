/*
 * Question 2: Command execution.
 * Reads a command entered by the user, creates a child process
 * using fork(), executes the command with execlp(), waits for
 * the child process to finish, and returns to the prompt.
 */

#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include "fct.h"

void Q2(void)
{
    char command[100];
    ssize_t n;

    while (1)
    {
    //use sizeof()-1 to avoid counting the \0 in the end of every c String
        const char prompt[] = "enseash % ";
        write(1, prompt, sizeof(prompt) - 1);

        n = read(0, command, sizeof(command) - 1);

        if (n <= 0)
            break;

        if (command[n - 1] == '\n')
            command[n - 1] = '\0';
        else
            command[n] = '\0';

        if (command[0] == '\0')
            continue;

        pid_t pid = fork();

        if (pid == 0)
        {
            execlp(command, command, (char *)NULL);
            _exit(127);
        }
        else if (pid > 0)
        {
            waitpid(pid, NULL, 0);
        }
    }
}
