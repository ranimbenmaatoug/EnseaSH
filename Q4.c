#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "fct.h"
/*
 * Question 4: Display the exit status of the previous command.
 * Displays the exit code or signal number directly in the shell prompt.
 */

void Q4(void)
{
    char command[100];
    char prompt[100] = "enseash % ";
    ssize_t n;
    int status;

    while (1)
    {
        write(1, prompt, strlen(prompt));

        n = read(0, command, sizeof(command) - 1);

        if (n <= 0)
            break;

        if (command[n - 1] == '\n')
            command[n - 1] = '\0';
        else
            command[n] = '\0';

        if (strcmp(command, "exit") == 0)
            break;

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
            waitpid(pid, &status, 0);

            if (WIFEXITED(status))
                snprintf(prompt, sizeof(prompt),
                         "enseash [exit:%d] %% ", WEXITSTATUS(status));

            else if (WIFSIGNALED(status))
                snprintf(prompt, sizeof(prompt),
                         "enseash [sign:%d] %% ", WTERMSIG(status));
        }
    }
}
