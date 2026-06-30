#include <stdio.h>
#include <stdlib.h>

#include "funciones.h"
#include "validaciones.h"
#include "archivos.h"

int main()
{
    Zona zonas[ZONAS];
    int opcion;

    /* Crear el archivo si no existe */
    crearArchivo(zonas);

    /* Cargar la información almacenada */
    cargarArchivo(zonas);

    do
    {
        mostrarMenu();

        opcion = leerEntero(1, 3);

        switch(opcion)
        {
            case 1:

                registrarDatosDia30(zonas);

                break;

            case 2:

                mostrarInformacion(zonas);

                break;

            case 3:

                printf("\nGracias por utilizar SIMCA.\n");

                break;
        }

    } while(opcion != 3);

    return 0;
}