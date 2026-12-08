#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main()
{
    const char welcome[] = "Bienvenue dans le Shell ENSEA.\n";
    const char quit[] = "Pour quitter, tapez 'exit'.\n";
    const char prompt[] = "enseash % ";
    const char Bye[] = "Bye Bye..\n";

    char command[100];
    char result[50];
    ssize_t n;

    write(1, welcome, sizeof(welcome) - 1);
    write(1, quit, sizeof(quit) - 1);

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

        if (strncmp(command, "exit", 5) == 0)
        {
            write(1, Bye, sizeof(Bye) - 1);
            break;
        }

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
            int status;

            waitpid(pid, &status, 0);

            // The child finished normally.
            if (WIFEXITED(status))
            {
                int code = WEXITSTATUS(status);
                snprintf(result, sizeof(result), "exit:%d\n", code);
                write(1, result, strlen(result));
            }
            // The child was killed by a signal.
            else if (WIFSIGNALED(status))
            {
                int signal = WTERMSIG(status);
                snprintf(result, sizeof(result), "signal:%d\n", signal);
                write(1, result, strlen(result));
            }
        }
      
    }

    return 0;
}
