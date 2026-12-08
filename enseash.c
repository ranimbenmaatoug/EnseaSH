#include<unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>

int main(){
  const char welcome []="Bienvenue dans le Shell ENSEA.\n";
  const char quit []="Pour quitter, tapez 'exit'.\n";
  const char prompt[]="enseash %";
  char command[100];
  char Bye[]="Bye Bye..\n";
  write(1,welcome, sizeof(welcome)-1);
  write(1,quit, sizeof(quit)-1);
  ssize_t n;
  while(1){
    write(1,prompt, sizeof(prompt)-1);
    n=read(0,command,sizeof(command)-1);
    if(n<=0){
      write(1,Bye,sizeof(Bye)-1);
          break;
    }
  
    if (command[n - 1] == '\n')
      command[n - 1] = '\0';
    else
      command[n] = '\0';
    if(strncmp(command,"exit",5)==0){
          write(1,Bye,sizeof(Bye)-1);
          break;
        }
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
