#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>

//NO USAR FOPEN() !!!

int main(){
  int fd=open("prueba3.txt",O_CREAT|O_RDWR, 0644);
  
  char cadena[]="Hola";
  int cantw=write(fd,cadena,sizeof(cadena)); //write() devuelve la cantidad de bytes escritos. 
  lseek(fd,0,SEEK_SET);
  char buffer[10];
  int cantr=read(fd,buffer,sizeof(buffer)); //read devuelve la cantidad de bytes que ha leido.
  printf("He leido %d caracteres y son %s\n",cantr,buffer);
  
  close(fd);
  
}

/*  pipe(fd); - devuelve -1 si ha fallado y > 0 si esta bien.
    fd[0] - lectura;
    fd[1] - escritura;
    
    int cantr=read(fd[0],buffer,sizeof(...));
    int cantw=write(fd[1],buffer,10)
    
    
    ejercicio3.
    
    int main(){
      int fd[2];
      pipe(fd);
      
      if(fork==0){
        codigo de hijo.
        close(fd[1]);
        buffer[100];
        read(fd[0],buffer,sizeof(buffer);
        
        ciclo de while hasta que sea 0. 
        
      }
      codigo de padre. 
    }
    
*/
