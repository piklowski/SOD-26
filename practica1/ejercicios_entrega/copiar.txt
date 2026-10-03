#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>

//NO USAR FOPEN() !!!
//write() devuelve la cantidad de bytes escritos. 
//read() devuelve la cantidad de bytes que ha leido.
 
//=======================================================

int main(int cant, char *arg[]){

    //orden de parametros recibidos: [0] el ejecutable, [1] archivo origen, [2] archivo destino.
    
    /*descriptores:
        - 0: entrada estandar (teclado). 
        - 1: salida estandar (pantalla).
        - 2: salida de errores estandar (pantalla).
    */
    
    // write(fd[1]) -> tuberia -> read(fd[0])

    int fd[2];
    char buffer[100];
    int cantidad_escrita;
    int cantidad_leida;
     
    int tuberia=pipe(fd);
    if(tuberia==-1){
        perror("Error de tuberia.");
        exit(1);
    }
    
    pid_t pid=fork();
    if(pid<0){ //manejo de error del folk.
        perror("Ha fallado el fork");
        exit(1); 
    }
    
    
    if(pid==0){
        //codigo de proceso hijo.
        close(fd[1]);//cierra el descriptor extremo porque hijo solo va a leer.
        int fd_destino=creat(arg[2],0666);
        if(fd_destino<0) {
            perror("Error al crear el archivo de destino");
            exit(1);
        }
        
        
        while((cantidad_leida=read(fd[0],buffer,sizeof(buffer)))>0){
            cantidad_escrita=write(fd_destino,buffer,cantidad_leida);
            printf("He leido de tuberia y escrito en el archivo destino %d bytes.\n",cantidad_escrita);
        }
        
        close(fd_destino);
        close(fd[0]);
        exit(0);
    }
    //codigo de proceso padre. 
    
    close(fd[0]);
    int fd_origen = open(arg[1], O_RDONLY);
    if(fd_origen<0){
        perror("Error al abrir el archivo de origen");
        exit(1);
    }
    
    
    while((cantidad_leida=read(fd_origen,buffer,sizeof(buffer)))>0){
        cantidad_escrita=write(fd[1],buffer,cantidad_leida);
        printf("He leido del archivo origen y he escrito en tuberia %d bytes.\n",cantidad_escrita);
    }
    
    close(fd_origen); //cierra la fuente de datos porque ya lo ha leido.
    close(fd[1]); //el padre cierra la escritura, entonces el bucle del hijo puede acabar.
    wait(NULL); //espera hasta que su hijo muera. 

    return 0;
}

//=======================================================
