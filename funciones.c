#include <stdio.h>
#include "funciones.h"
#include "validaciones.h"
#include "archivos.h"

//MENÚ

void mostrarMenu()
{
    printf("\n=============================================\n");
    printf("                SIMCA\n");
    printf("Sistema Inteligente de Monitoreo de la Calidad del Aire\n");
    printf("=============================================\n");
    printf("1. Registrar datos del dia 30\n");
    printf("2. Mostrar informacion\n");
    printf("3. Salir\n");
    printf("=============================================\n");
    printf("Seleccione una opcion: ");
}

//RESGITRO DATOS DIA 30

void registrarDatosDia30(Zona zonas[])
{
    int opcion;
    int i;

    printf("\nSeleccione la zona:\n");

    for(i = 0; i < ZONAS; i++)
    {
        printf("%d. %s\n", i + 1, zonas[i].nombre);
    }

    printf("Opcion: ");
    opcion = leerEntero(1, ZONAS);

    opcion--;

    /* Desplazar el historial */

    for(i = 0; i < DIAS - 1; i++)
    {
        zonas[opcion].historial[i] = zonas[opcion].historial[i + 1];
    }

    printf("\nNivel de contaminacion (ug/m3): ");
    zonas[opcion].historial[DIAS - 1] = leerDecimal(0, 500);

    printf("Temperatura (C): ");
    zonas[opcion].temperatura = leerDecimal(-10, 60);

    printf("Humedad (%%): ");
    zonas[opcion].humedad = leerDecimal(0, 100);

    printf("Velocidad del viento (km/h): ");
    zonas[opcion].viento = leerDecimal(0, 200);

    guardarArchivo(zonas);

    printf("\nDatos registrados correctamente.\n");
}

//PROMEDIO

float calcularPromedio(float historial[])
{
    float suma = 0;

    int i;

    for(i = 0; i < DIAS; i++)
    {
        suma += historial[i];
    }

    return suma / DIAS;
}

//PREDICCION CALCULAR

float calcularPrediccion(float historial[])
{
    return (historial[29] * 0.5f) +
           (historial[28] * 0.3f) +
           (historial[27] * 0.2f);
}

//VERIFICAR CUMPLIMIENTO

int verificarCumplimiento(float prediccion)
{
    if(prediccion <= LIMITE_OMS)
    {
        return 1;
    }

    return 0;
}

// RECOMENDACIONESS

void mostrarRecomendaciones(int cumple)
{
    printf("\nRecomendaciones:\n");

    if(cumple)
    {
        printf("1. Mantener el monitoreo constante de la calidad del aire.\n");
        printf("2. Promover el uso del transporte publico y medios sostenibles.\n");
        printf("3. Continuar aplicando medidas de control ambiental.\n");
    }
    else
    {
        printf("1. Reducir el uso de vehiculos particulares.\n");
        printf("2. Controlar las emisiones industriales.\n");
        printf("3. Evitar actividades fisicas prolongadas al aire libre.\n");
    }
}

//INFORMACION GENERAL

void mostrarInformacion(Zona zonas[])
{
    int i;
    float promedio;
    float prediccion;
    int cumple;

    printf("\n=============================================\n");
    printf("      INFORMACION DE LAS ZONAS\n");
    printf("=============================================\n");

    for(i = 0; i < ZONAS; i++)
    {
        printf("\nZona: %s\n", zonas[i].nombre);

        if(zonas[i].historial[DIAS - 1] == 0)
        {
            printf("Aun no se han registrado los datos del dia 30.\n");
            printf("---------------------------------------------\n");
            continue;
        }

        promedio = calcularPromedio(zonas[i].historial);

        prediccion = calcularPrediccion(zonas[i].historial);

        cumple = verificarCumplimiento(prediccion);

        printf("Promedio historico: %.2f ug/m3\n", promedio);
        printf("Prediccion: %.2f ug/m3\n", prediccion);
        printf("Temperatura: %.2f C\n", zonas[i].temperatura);
        printf("Humedad: %.2f %%\n", zonas[i].humedad);
        printf("Velocidad del viento: %.2f km/h\n", zonas[i].viento);

        if(cumple)
        {
            printf("Resultado: CUMPLE con el limite de la OMS.\n");
        }
        else
        {
            printf("Resultado: NO CUMPLE con el limite de la OMS.\n");
        }

        mostrarRecomendaciones(cumple);

        printf("---------------------------------------------\n");
    }
}