#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <fcntl.h>
#include "fct.h"

/*
 * Question 7: Input and output redirections.
 * Allows the user to redirect command output using '>'
 * and command input using '<'.
 */

void Q7(void)
{
    const char prompt[] = "enseash % ";
    const char Bye[] = "Bye Bye..\n";

    char command[100];
    ssize_t n;

    while (1)
    {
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

        if (strcmp(command, "exit") == 0)
        {
            write(1, Bye, sizeof(Bye) - 1);
            break;
        }

        if (command[0] == '\0')
            continue;

        pid_t pid = fork();

        if (pid == 0)
        {
            char *args[20];
            int i = 0;

            args[i] = strtok(command, " ");

            while (args[i] != NULL && i < 18)
            {
                i++;
                args[i] = strtok(NULL, " ");
            }

            /* Output redirection > */
            for (i = 0; args[i] != NULL; i++)
            {
                if (strcmp(args[i], ">") == 0 && args[i + 1] != NULL)
                {
                    int fd = open(args[i + 1],
                                  O_WRONLY | O_CREAT | O_APPEND, 0644);

                    if (fd < 0)
                        _exit(1);

                    dup2(fd, 1);
                    close(fd);

                    args[i] = NULL;
                    break;
                }
            }

            /* Input redirection < */
            for (i = 0; args[i] != NULL; i++)
            {
                if (strcmp(args[i], "<") == 0 && args[i + 1] != NULL)
                {
                    int fd = open(args[i + 1], O_RDONLY);

                    if (fd < 0)
                        _exit(1);

                    dup2(fd, 0);
                    close(fd);

                    args[i] = NULL;
                    break;
                }
            }

            execvp(args[0], args);
            _exit(127);
        }
        else if (pid > 0)
        {
            int status;
            waitpid(pid, &status, 0);
        }
    }
}
