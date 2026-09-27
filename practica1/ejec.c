#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>


void handler(int senal) {
    // No requiere codigo interno
}

int main(int cant, char *arg[]) {

    char proceso_objetivo = arg[1][0];
    int tiempo = atoi(arg[2]);

    pid_t pid_ejec = getpid();
    printf("Soy el proceso ejec: mi pid es %d\n", pid_ejec);

    pid_t pidA = fork();
    if(pidA<0){
        perror("Ha fallado el fork");
        exit(1);
    }

    if(pidA==0){ //proceso A.
        pid_t pidA_real = getpid();
        pid_t pid_padre_A = getppid();
        printf("Soy el proceso A: mi pid es %d. Mi padre es %d\n", pidA_real, pid_padre_A);

        pid_t pidB = fork();
        if(pidB<0) {
            perror("Ha fallado el fork");
            exit(1);
        }

        if(pidB==0){ //proceso B.
            pid_t pidB_real = getpid();
            pid_t pid_padre_B = getppid();
            pid_t pid_abuelo_B = pid_ejec;
            printf("Soy el proceso B: mi pid es %d. Mi padre es %d. Mi abuelo es %d\n", 
              pidB_real, pid_padre_B, pid_abuelo_B);

            pid_t pidX = fork();
            if(pidX<0){
                perror("Ha fallado el fork");
                exit(1);
            }

            if(pidX== 0){ //proceso X.
                pid_t pidX_real = getpid();
                pid_t pid_padre_X = getppid();
                pid_t pid_abuelo_X = pidA_real;
                pid_t pid_bisabuelo_X = pid_ejec;
                printf("Soy el proceso X: mi pid es %d. Mi padre es %d. Mi abuelo es %d. Mi bisbuelo es %d\n", 
                  pidX_real, pid_padre_X, pid_abuelo_X, pid_bisabuelo_X);

                signal(SIGUSR1, handler);
                pause(); // Espera la senal enviada por Z

                if(proceso_objetivo == 'X'){
                    printf("Soy el proceso X con pid %d, he recibido la senal.\n", getpid());
                    if(fork() == 0){
                        execlp("ls", "ls", NULL);
                        exit(0);
                    }
                    wait(NULL);
                }

                printf("Soy X (%d) y muero\n", getpid());
                exit(0);
            }

            pid_t pidY = fork();
            if(pidY < 0){
                perror("Ha fallado el fork");
                exit(1);
            }

            if(pidY == 0){ //proceso Y
                pid_t pidY_real = getpid();
                pid_t pid_padre_Y = getppid();
                pid_t pid_abuelo_Y = pidA_real;
                pid_t pid_bisabuelo_Y = pid_ejec;
                printf("Soy el proceso Y: mi pid es %d. Mi padre es %d. Mi abuelo es %d. Mi bisabuelo es %d\n", 
                  pidY_real, pid_padre_Y, pid_abuelo_Y, pid_bisabuelo_Y);

                signal(SIGUSR1, handler);
                pause(); // Espera la senal enviada por Z

                if(proceso_objetivo == 'Y'){
                    printf("Soy el proceso Y con pid %d, he recibido la senal.\n", getpid());
                    if (fork() == 0) {
                        execlp("ls", "ls", NULL);
                        exit(0);
                    }
                    wait(NULL);
                }

                printf("Soy Y (%d) y muero\n", getpid());
                exit(0);
            }

            pid_t pidZ = fork();
            if(pidZ < 0){
                perror("Ha fallado el fork");
                exit(1);
            }

            if(pidZ == 0){ //proceso Z.
                pid_t pidZ_real = getpid();
                pid_t pid_padre_Z = getppid();
                pid_t pid_abuelo_Z = pidA_real;
                pid_t pid_bisabuelo_Z = pid_ejec;
                printf("Soy el proceso Z: mi pid es %d. Mi padre es %d. Mi abuelo es %d. Mi bisabuelo es %d\n", 
                  pidZ_real, pid_padre_Z, pid_abuelo_Z, pid_bisabuelo_Z);


                signal(SIGALRM, handler);
                alarm(tiempo); //espera la cantidad de tiempo que introducimos en la ejecucion.
                pause();

                pid_t pid_objetivo = 0;
                if(proceso_objetivo == 'A'){
                    pid_objetivo = pidA_real;
                }
                
                else if(proceso_objetivo == 'B'){
                    pid_objetivo = pidB_real;
                }
                
                else if(proceso_objetivo == 'X'){
                    pid_objetivo = pidX;
                }
                
                else if(proceso_objetivo == 'Y'){
                    pid_objetivo = pidY;
                }


                if(pid_objetivo != 0){
                    kill(pid_objetivo, SIGUSR1);
                }

                //enviar senal a los otros hijos para desbloquearlos si no eran el objetivo introducido. 
                if(proceso_objetivo != 'Y'){
                    kill(pidY, SIGUSR1);
                }
                if(proceso_objetivo != 'X'){
                    kill(pidX, SIGUSR1);
                }

                printf("Soy Z (%d) y muero\n", getpid());
                exit(0);
            }

            //proceso B.
            signal(SIGUSR1, handler);
            if(proceso_objetivo == 'B'){
                pause();
                printf("Soy el proceso B con pid %d, he recibido la senal.\n", getpid());
                if (fork() == 0) {
                    execlp("pstree", "pstree", NULL);
                    exit(0);
                }
                wait(NULL);
            }

            //espera a sus 3 hijos hasta que mueran. 
            wait(NULL);
            wait(NULL);
            wait(NULL);

            printf("Soy B (%d) y muero\n", getpid());
            exit(0);
        }

        //proceso A.
        signal(SIGUSR1, handler);
        if(proceso_objetivo == 'A'){
            pause();
            printf("Soy el proceso A con pid %d, he recibido la senal.\n", getpid());
            if (fork() == 0) {
                execlp("pstree", "pstree", NULL);
                exit(0);
            }
            wait(NULL);
        }

        //espera a su hijo B hasta que muera. 
        wait(NULL);

        printf("Soy A (%d) y muero\n", getpid());
        exit(0);
    }

    //proceso ejec.
    wait(NULL);
    printf("Soy ejec (%d) y muero\n", getpid());

    return 0;
}
