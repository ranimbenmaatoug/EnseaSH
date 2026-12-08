#include<unistd.h>
int main(){
  const char welcome []="Bienvenue dans le Shell ENSEA.\n";
  const char quit []="Pour quitter, tapez 'exit'.\n";
  const char prompt[]="enseash %\n";
  write(1,welcome, sizeof(welcome)-1);
  write(1,quit, sizeof(quit)-1);
  write(1,prompt, sizeof(prompt)-1);
  return 0;
}
