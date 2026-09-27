#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>


//==========================================================

int main(){

  int *memoria_compartida=NULL;
  int suma;
  float media;
  
  int shmid = shmget(IPC_PRIVATE, 10 * sizeof(int), IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("Error en shmget");
        exit(1);
    }
    
  memoria_compartida=(int*) shmat(shmid, NULL, 0);

  pid_t pid=fork();
  if(pid<0) {
      perror("Ha fallado el fork");
      exit(1);
  }
  
  if(pid==0){
      //proceso hijo.
      srand(time(NULL));
      printf("Soy el hijo (%d): los numeros generados son: ", getpid());
      
      for(int i=0; i<10; i++){
          memoria_compartida[i] = rand() % 100;
          printf("%d", memoria_compartida[i]);
          
          if(i<9){
              printf(", ");
          }        
      }
      printf("\n");
      shmdt(memoria_compartida);
      exit(0);
  }
  
  //proceso padre. 
  wait(NULL); //espera hasta que el proceso hijo muera. 
  
  suma=0;
  printf("Soy el padre (%d). Los numeros generados son: ", getpid());
  
  for(int i=0;i<10;i++){
      printf("%d", memoria_compartida[i]);
      suma=suma+memoria_compartida[i];
      
      if(i<9){
          printf(", ");
      }
  }
  
  media=(float) suma/10;
  printf(". La media es %.2f\n",media);
  shmdt(memoria_compartida);
  shmctl(shmid, IPC_RMID, NULL);
  
  
  return 0;
}

//==========================================================
