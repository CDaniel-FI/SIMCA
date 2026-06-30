#include <stdio.h>
#include "validaciones.h"

//VALIDAR NUMEROS ENTEROS

int leerEntero(int minimo, int maximo)
{
    int valor;
    char caracter;

    while (1)
    {
        if (scanf("%d%c", &valor, &caracter) != 2 || caracter != '\n')
        {
            printf("\nEntrada invalida.\n");
            printf("Ingrese un numero entero: ");

            while (getchar() != '\n');
        }
        else if (valor < minimo || valor > maximo)
        {
            printf("\nValor fuera del rango (%d - %d).\n", minimo, maximo);
            printf("Intente nuevamente: ");
        }
        else
        {
            return valor;
        }
    }
}

//VALIDAR DECIMALES

float leerDecimal(float minimo, float maximo)
{
    float valor;
    char caracter;

    while (1)
    {
        if (scanf("%f%c", &valor, &caracter) != 2 || caracter != '\n')
        {
            printf("\nEntrada invalida.\n");
            printf("Ingrese un numero: ");

            while (getchar() != '\n');
        }
        else if (valor < minimo || valor > maximo)
        {
            printf("\nValor fuera del rango (%.2f - %.2f).\n", minimo, maximo);
            printf("Intente nuevamente: ");
        }
        else
        {
            return valor;
        }
    }
}
