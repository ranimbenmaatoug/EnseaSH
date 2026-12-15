#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "fct.h"
/*
 * Question 6: Execute commands with arguments.
 * Uses strtok() to separate the command from its arguments with the delimeter " "
 * and execvp() to execute the command. 
 */

void Q6(void)
{
    char command[100];
    char prompt[100] = "enseash % ";
    char *args[20];
    ssize_t n;
    int i;
    int status;


    while (1)
    {
        write(1, prompt, sizeof(prompt)-1);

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

        i = 0;
        args[i] = strtok(command, " ");

        while (args[i] != NULL)
        {
            i++;
            args[i] = strtok(NULL, " ");
        }

        pid_t pid = fork();

        if (pid == 0)
        {
            execvp(args[0], args);
            _exit(127);
        }
        else if (pid > 0)
        {
            waitpid(pid,&status,0);
            }

    }
}
