#include <stdio.h>
#include <stdlib.h>

int main(int cant, char *arg[]){

  char letra=*arg[1];
  int numero=atoi(arg[2]);
  
  printf("Tu letra es %c\n", letra);
  printf("Tu numero es %d\n", numero);
  
}
