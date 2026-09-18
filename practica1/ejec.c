#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int main(int cant, char *arg[]){

  char proceso_objetivo=*arg[1];
  int tiempo=atoi(arg[2]);
  
  pid_t pidA=fork(); //recibe el folk del hijo A.
  
  //manejo de error. Hacer despues de cada folk.
  if(pidA<0){
    perror("Ha fallado el folk");
    exit(1);
  }
  
  if(pidA==0){ //ejecuta el hijo.
    //codigo para el hijo.
  }
  
  
  
  exit(0);
}
