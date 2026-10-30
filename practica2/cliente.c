#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdlib.h>

#define PORT 9999

int main(int cant, char *arg[]){

    //control de la ejecucion.
    if(cant!=3){
        printf("Ejecucion incorrecta. Intentar: ./cliente <ip_servidor> <nombre_archivo>\n");
        return -1;
    }
    
    const char *ip=arg[1]; //captamos la ip que pasamos por parametro.
    const char *pagina=arg[2];

    //definimos las variables.
    struct sockaddr_in server_address; 
    socklen_t addrlen = sizeof(server_address);
    int conector;
    char mensaje[256];
    char buffer[100];
    int cantidad_leida=0;
    int cantidad_escrita=0;
    int control_connect=0;
    
    //creamos un socket para el cliente.
    conector=socket(AF_INET, SOCK_STREAM, 0);
    if(conector==-1){
        perror("Error al crear socket del cliente.");
        exit(1);
    }
    
    //configuracion.
    server_address.sin_family=AF_INET;
    server_address.sin_port=htons(PORT); //puerto en formato red.
    server_address.sin_addr.s_addr=inet_addr(ip);
    
    
    //conectamos al servidor.
    control_connect=connect(conector,(struct sockaddr*)&server_address,addrlen);
    if(control_connect==-1){
        perror("Error al conectarse al servidor.");
        exit(1);
    }

    //cuerpo de la peticion. Utilizamos una funcion para poder extraer el nombre del archivo del mensaje.
    snprintf(mensaje, sizeof(mensaje), "GET /%s HTTP/1.1\r\n", pagina);
    write(conector, mensaje, strlen(mensaje));
    
    
    //espera lo que devuelve el servidor.
    while((cantidad_leida=read(conector,buffer,sizeof(buffer)))>0){
        cantidad_escrita=write(1,buffer,cantidad_leida);
    }

    //printf(lo que devuelve el servidor.)
    
    //cerramos el descriptor de archivo.
    close(conector);
    return 0;
}
