#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "fct.h"

/*
 * Question 5: Measure the execution time of a command.
 * Uses clock_gettime() to measure the time before and after
 * command execution, then displays the duration in seconds.
 */

void Q5(void)
{
    char command[100];
    char prompt[100] = "enseash % ";
    ssize_t n;
    int status;
    struct timespec start, end;
    double duration;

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
            
//use strcmp to compare two strings if they are equal the strcmp return zero
        if (strcmp(command, "exit") == 0)
            break;

        if (command[0] == '\0')
            continue;
//to get the time when the child starts
        clock_gettime(CLOCK_MONOTONIC, &start);

        pid_t pid = fork();

        if (pid == 0)
        {
            execlp(command, command, (char *)NULL);
            _exit(127);
        }
        else if (pid > 0)
        {
            waitpid(pid, &status, 0);
            //To get the time when the child finishes 

            clock_gettime(CLOCK_MONOTONIC, &end);

            duration = (end.tv_sec - start.tv_sec)
                     + (end.tv_nsec - start.tv_nsec) / 1000000000.0;

            if (WIFEXITED(status))
                snprintf(prompt, sizeof(prompt),
                         "enseash [exit:%d | %.3f s] %% ",
                         WEXITSTATUS(status), duration);

            else if (WIFSIGNALED(status))
                snprintf(prompt, sizeof(prompt),
                         "enseash [sign:%d | %.3f s] %% ",
                         WTERMSIG(status), duration);
        }
    }
}
