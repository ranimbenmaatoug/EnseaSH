#include<unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(){
  const char welcome []="Bienvenue dans le Shell ENSEA.\n";
  const char quit []="Pour quitter, tapez 'exit'.\n";
  const char prompt[]="enseash %\n";
  char command[100];
  write(1,welcome, sizeof(welcome)-1);
  write(1,quit, sizeof(quit)-1);
  ssize_t n;
  while(1){
    write(1,prompt, sizeof(prompt)-1);
    n=read(0,command,sizeof(command)-1);
    if (command[n - 1] == '\n')
      command[n - 1] = '\0';
    else
      command[n] = '\0';
    pid_t pid = fork();
      if (pid == 0)
        {
          execlp(command, command, (char *)NULL);
        }
        else if (pid > 0)
        {
          waitpid(pid, NULL, 0);
        }
  }
  return 0;
}
