#!/usr/bin/env bash

#1) Muestre el top N procesos con mayor consumo de memoria (-n 5).

if [ "$1" = "-n" ]; then
	CANTIDAD_PROCESOS=$2

	TOTAL_LINEAS=$((CANTIDAD_PROCESOS + 1))

	ps aux --sort=-%mem | head -n $TOTAL_LINEAS


#2) Muestre solo los procesos que pertenecen al usuario especificado (-u root).

elif [ "$1" = "-u" ]; then
	USUARIO=$2

	ps -u $USUARIO --sort=-%mem

#3) Muestre solo los procesos cuyo comando contenga el patrón indicado. Útil para
# localizar entrenamientos o servicios concretos (ej. python, torchrun, jupyter) (-p bash) 

elif [ "$1" = "-p" ]; then
	PATRON=$2

	ps aux --sort=-%mem | grep "$PATRON"

#4) Guarde los errores del log del sistema en un fichero dado ( -e error.txt)

elif [ "$1" = "-e" ]; then
	dmesg | grep error > $2

#5) Imprima la ayuda del script en caso de que se solicite (-h)

elif [ "$1" = "-h" ]; then
	echo "Uso:"
	echo "./monitor.sh [-n N]: mostrar numero de procesos, donde 'N' es la cantidad de procesos a mostrar."
	echo "./monitor.sh [-u usuario]: para filtrar por el nombre del usuario, donde 'usuario' es el nombre del usuario."
	echo "./monitor.sh [-p patron] para indicar procesos donde aparece la palabra de 'patron'."
	echo "./monitor.sh [-e archivo] para guardar errores en un archivo, donde 'archivo' es nombre del archivo."

else
        ps aux --sort=-%mem | head -n 6
fi
