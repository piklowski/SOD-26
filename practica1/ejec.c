#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int cant, char *arg[]){

  char proceso_objetivo=*arg[1];
  int tiempo=atoi(arg[2]);
  
  pid_t pid_ejec=getpid();
  printf("Soy el proceso ejec: mi pid es %d\n", pid_ejec); //ejecuta ejec.
  
  pid_t pidA=fork();
  if(pidA<0){ //manejo de error del folk.
    perror("Ha fallado el folk");
    exit(1);
  }
  
  if(pidA==0){ //ejecuta A.
    pid_t pidA=getpid();
    pid_t pid_padre=getppid();
    pid_t pid_abuelo=pid_ejec;
    printf("Soy el proceso A: mi pid es %d. Mi padre es %d\n", pidA, pid_padre);
    
    pid_t pidB=fork();
    if(pidB<0){ //manejo de error del folk.
      perror("Ha fallado el folk");
      exit(1);
    }
    
    if(pidB==0){ //ejecuta B.
      pid_t pidB=getpid();
      pid_t pid_padre=getppid();
      pid_t pid_abuelo=pid_ejec;
      printf("Soy el proceso B: mi pid es %d. Mi padre es %d. Mi abuelo es %d\n", pidB, pid_padre, pid_abuelo);
      
      pid_t pidX=fork();
      if(pidX<0){ //manejo de error del folk.
        perror("Ha fallado el folk");
        exit(1);
      }
      
      if(pidX==0){ //ejecuta X.
      pid_t pidX=getpid();
      pid_t pid_padre=getppid();
      pid_t pid_abuelo=pidA;
      pid_t pid_bisabuelo=pid_ejec;
      printf("Soy el proceso X: mi pid es %d. Mi padre es %d. Mi abuelo es %d. Mi bisabuelo es %d\n", pidX, pid_padre, pid_abuelo, pid_bisabuelo);
      
      printf("Soy X (%d) y muero\n", getpid());
      exit(0);
      }
      
      
      pid_t pidY=fork();
      if(pidY<0){ //manejo de error del folk.
        perror("Ha fallado el folk");
        exit(1);
      }
      
      if(pidY==0){ //ejecuta Y.
        pid_t pidY=getpid();
        pid_t pid_padre=getppid();
        pid_t pid_abuelo=pidA;
        pid_t pid_bisabuelo=pid_ejec;
        printf("Soy el proceso Y: mi pid es %d. Mi padre es %d. Mi abuelo es %d. Mi bisabuelo es %d\n", pidY, pid_padre, pid_abuelo, pid_bisabuelo);
      
      printf("Soy Y (%d) y muero\n", getpid());
      exit(0);
      }
      
      
      pid_t pidZ=fork();
      if(pidZ<0){ //manejo de error del folk.
        perror("Ha fallado el folk");
        exit(1);
      }
      
      if(pidZ==0){ //ejecuta Z.
        pid_t pidZ=getpid();
        pid_t pid_padre=getppid();
        pid_t pid_abuelo=pidA;
        pid_t pid_bisabuelo=pid_ejec;
        printf("Soy el proceso Z: mi pid es %d. Mi padre es %d. Mi abuelo es %d. Mi bisabuelo es %d\n", pidZ, pid_padre, pid_abuelo, pid_bisabuelo);
     
        printf("Soy Z (%d) y muero\n", getpid());
        exit(0);
       }
       
      wait(NULL);
      wait(NULL);
      wait(NULL);
      
      printf("Soy B (%d) y muero\n", getpid());
      exit(0);
    
    }
    wait(NULL);
    printf("Soy A (%d) y muero\n", getpid());
    exit(0);
    
  }
  wait(NULL);
  printf("Soy ejec (%d) y muero\n", getpid());
  exit(0);
}
