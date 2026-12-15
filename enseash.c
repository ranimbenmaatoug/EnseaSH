#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

int main()
{
    const char welcome[] = "Bienvenue dans le Shell ENSEA.\n";
    const char quit[] = "Pour quitter, tapez 'exit'.\n";
    const char prompt[] = "enseash % ";
    const char Bye[] = "Bye Bye..\n";

    char command[100];
    char result[100];
    ssize_t n;
    struct timespec start, end;

    /*the 1 in write is for standard output stdout*/
    /*the -1 in sizeof is to not count the '\0' IN THE END OF THE STRING*/
    write(1, welcome, sizeof(welcome) - 1);
    write(1, quit, sizeof(quit) - 1);

    while (1)
    {
        write(1, prompt, sizeof(prompt) - 1);

        n = read(0, command, sizeof(command) - 1);
        //for ctrl+d it's an empty command(n=0)
        if (n <= 0)
        {
            write(1, Bye, sizeof(Bye) - 1);
            //The break is to get out of the loop and arrive to return 0 (finish the process)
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

        // Child

    if (pid == 0)
        {
      char *args[20];
      int i = 0;

      args[i] = strtok(command, " ");

      while (args[i] != NULL)
        {
          i++;
          args[i] = strtok(NULL, " ");
        }

      execvp(args[0], args);
      _exit(127);
    }
        // Father
        else if (pid > 0)
        {
            int status;

            clock_gettime(CLOCK_MONOTONIC, &start);
            waitpid(pid, &status, 0);
            clock_gettime(CLOCK_MONOTONIC, &end);

            // Calculation of execution time in seconds
            double duration = (end.tv_sec - start.tv_sec)
                            + (end.tv_nsec - start.tv_nsec) / 1000000000.0;

            // The child finished normally.
            if (WIFEXITED(status))
            {
                // Extraction of the code the child finished with
                int code = WEXITSTATUS(status);

                snprintf(result, sizeof(result),
                         "exit:%d | %.3f s\n", code, duration);

                write(1, result, strlen(result));
            }

            // The child was killed by a signal.
            else if (WIFSIGNALED(status))
            {
                // Extraction of the signal that killed the child
                int signal = WTERMSIG(status);

                snprintf(result, sizeof(result),
                         "signal:%d | %.3f s\n", signal, duration);

                write(1, result, strlen(result));
            }
        }
        else
        {
            const char error[] = "Erreur fork.\n";
            write(2, error, sizeof(error) - 1);
        }
    }

    return 0;
}

