#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <string.h>

#define PORT 9999

void procesar(int socket_cliente){
    
    //variables auxiliares para captar el nombre del archivo.
    char archivo[256];
    char protocolo[100];
    char metodo[100];
    
    char buffer[2048];//aqui se guarda el mensaje que manda el cliente.
    char mensaje[2048];//aqui se guarda el contenido que se envia al cliente.
    int fd_archivo;
    int control_read;
    int cantidad_leida;
    int cantidad_escrita;
    char *respuesta="HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=UTF-8\r\nConnection: close\r\n\r\n"; //mensaje de confirmacion.
    char *error404="HTTP/1.1 404 Not Found\r\n\r\n"; //mensaje de error por si el archivo no existe. 
    
    //leemos el mensaje que manda el cliente para saber que el servidor debe hacer.
    control_read=read(socket_cliente, buffer, sizeof(buffer)-1);
    if(control_read==-1){
        perror("Error al leer mensaje del cliente.");
        exit(1);
    }
    
    //terminamos la cadena. 
    buffer[control_read] = '\0';
    
    //obtenemos el nombre del archivo.
    sscanf(buffer, "%s /%s %s", metodo, archivo, protocolo);
    
    
    //abrimos el archivo para la lectura. 
    fd_archivo=open(archivo,O_RDONLY);
    
    printf("El cliente ha pedido el archivo: '%s'\n", archivo);
    
    //si el archivo no existe:
    if(fd_archivo==-1){
        printf("ERROR: No se pudo abrir '%s'. Enviando error 404.\n", archivo);
        write(socket_cliente, error404, strlen(error404));
        close(socket_cliente);
        exit(0);
    }
    
    printf("EXITO: Archivo abierto correctamente. Enviando HTML...\n");
    
    //avisamos al cliente si ha salido bien.
    write(socket_cliente, respuesta, strlen(respuesta));
    
    while((cantidad_leida=read(fd_archivo, mensaje,sizeof(mensaje)))>0){
        cantidad_escrita=write(socket_cliente,mensaje,cantidad_leida);
    }
    
    printf("Archivo enviado por completo.\n");
    close(fd_archivo);
    close(socket_cliente);
}




int main(){

    //definimos las variables.
    int conector;
    int conector_cliente;
    struct sockaddr_in server_address; 
    socklen_t addrlen = sizeof(server_address);
    int tamano_cola = 5; //numero de peticiones permitidos en la cola. 
    int control_bind=0;
    int control_listen=0;


    //creamos un socket. devuelve un descriptor de archivo. 
    conector = socket(AF_INET,SOCK_STREAM,0);
    if(conector==-1){
        perror("Error al crear el socket.");
        exit(1);
    }

    //configuacion de la estructura de direccion del servidor.
    server_address.sin_family=AF_INET;
    server_address.sin_port=htons(PORT); //puerto en formato red.
    server_address.sin_addr.s_addr=INADDR_ANY;
    
    //lo conectamos a un puerto.
    control_bind=bind(conector,(struct sockaddr*)&server_address, addrlen);
    if(control_bind==-1){
        perror("Error al conectarse al puerto.");
        exit(1);
    }

    //esperamos a las peticiones. 
    control_listen=listen(conector, tamano_cola);
    if(control_listen==-1){
        perror("Error en la esepera de peticiones.");
        exit(1);
    }
    
    while(1){
    
        //aceptamos la solicitud.
        conector_cliente=accept(conector,(struct sockaddr*)&server_address, &addrlen);
        if(conector_cliente==-1){
            perror("Error al aceptar la solicitud del cliente.");
            exit(1);
        }
        
        //creamos un hijo para manejar la peticion del cliente. 
        pid_t proceso=fork();
        if(proceso==0){
        
            //codigo hijo (atender al cliente).
            close(conector);
            
            //funcion para procesar la peticion del cliente.
            procesar(conector_cliente);
            
            exit(0);
        }
        
        //codigo padre.
        close(conector_cliente);
    
    } 

    return 0;
}

//puerto es identificador de procesos activos. redirige la informacion que llega al proceso. recibe toda la informacion y la distribuye. esta esperando un puntero de sockaddr (& direccion de memoria).
