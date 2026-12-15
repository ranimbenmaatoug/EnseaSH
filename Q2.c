/*
 * Question 2: Command execution.
 * Reads a command entered by the user, executes it using fork() to create a child that excutes the command
 * and execlp(), waits for the child process to finish, then
 * returns to the prompt to read the next command.
 */
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

void Q2(void)
{
    char command[100];
    ssize_t n;

    while (1)
    {
        const char prompt[] = "enseash % ";
        write(1, prompt, sizeof(prompt) - 1);

        n = read(0, command, sizeof(command) - 1);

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
