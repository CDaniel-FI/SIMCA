#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "archivos.h"

/*=========================================
        CREAR ARCHIVO
=========================================*/

void crearArchivo(Zona zonas[])
{
    FILE *archivo;
    int i, j;

    archivo = fopen("zonas.dat", "rb");

    if (archivo != NULL)
    {
        fclose(archivo);
        return;
    }

    archivo = fopen("zonas.dat", "wb");

    if (archivo == NULL)
    {
        printf("\nError al crear el archivo.\n");
        return;
    }

    /* Nombres de las zonas */

    strcpy(zonas[0].nombre, "Centro Historico");
    strcpy(zonas[1].nombre, "Cotocollao");
    strcpy(zonas[2].nombre, "La Carolina");
    strcpy(zonas[3].nombre, "El Bosque");
    strcpy(zonas[4].nombre, "El Condado");

    /* Historial inicial de 29 dias */

    float historialCentro[29] = {
        16,17,15,18,17,16,18,19,17,16,
        18,17,16,18,19,20,18,17,19,18,
        17,18,19,20,18,17,18,19,18
    };

    float historialCotocollao[29] = {
        12,13,14,13,12,13,14,12,13,14,
        13,12,13,14,13,12,13,14,13,12,
        13,14,13,12,13,14,13,12,13
    };

    float historialCarolina[29] = {
        8,9,10,9,8,9,10,9,8,9,
        10,9,8,9,10,9,8,9,10,9,
        8,9,10,9,8,9,10,9,8
    };

    float historialBosque[29] = {
        14,15,14,13,14,15,14,13,14,15,
        14,13,14,15,14,13,14,15,14,13,
        14,15,14,13,14,15,14,13,14
    };

    float historialCondado[29] = {
        11,12,11,10,11,12,11,10,11,12,
        11,10,11,12,11,10,11,12,11,10,
        11,12,11,10,11,12,11,10,11
    };

    for (j = 0; j < 29; j++)
    {
        zonas[0].historial[j] = historialCentro[j];
        zonas[1].historial[j] = historialCotocollao[j];
        zonas[2].historial[j] = historialCarolina[j];
        zonas[3].historial[j] = historialBosque[j];
        zonas[4].historial[j] = historialCondado[j];
    }

    /* Día 30 vacío */

    for (i = 0; i < ZONAS; i++)
    {
        zonas[i].historial[DIAS - 1] = 0;

        zonas[i].temperatura = 0;
        zonas[i].humedad = 0;
        zonas[i].viento = 0;
    }

    fwrite(zonas, sizeof(Zona), ZONAS, archivo);

    fclose(archivo);
}

//CARGA ARCHIVO

void cargarArchivo(Zona zonas[])
{
    FILE *archivo;

    archivo = fopen("zonas.dat", "rb");

    if (archivo == NULL)
    {
        printf("\nError al abrir el archivo.\n");
        return;
    }

    fread(zonas, sizeof(Zona), ZONAS, archivo);

    fclose(archivo);
}

//GUARDA ARCHIVO
void guardarArchivo(Zona zonas[])
{
    FILE *archivo;

    archivo = fopen("zonas.dat", "wb");

    if (archivo == NULL)
    {
        printf("\nError al guardar el archivo.\n");
        return;
    }

    fwrite(zonas, sizeof(Zona), ZONAS, archivo);

    fclose(archivo);
}