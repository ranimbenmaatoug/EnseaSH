/*In this question, we display the message of welcoming and quitting in the stdout (standard output) with the function write*/


#include<unistd.h>
#include "fct.h"
void Q1(){
  const char welcome []="Bienvenue dans le Shell ENSEA.\n";
  const char quit []="Pour quitter, tapez 'exit'.\n";
  const char prompt[]="enseash %\n";
  /*the -1 in sizeof is to not count the '\0' IN THE END OF THE STRING*/
  write(1,welcome, sizeof(welcome)-1);
  write(1,quit, sizeof(quit)-1);
  write(1,prompt, sizeof(prompt)-1);
}
