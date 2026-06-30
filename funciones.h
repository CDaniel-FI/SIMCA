#ifndef FUNCIONES_H
#define FUNCIONES_H

#define ZONAS 5
#define DIAS 30
#define LIMITE_OMS 15.0

typedef struct
{
    char nombre[30];
    float historial[DIAS];
    float temperatura;
    float humedad;
    float viento;

} Zona;

//FUNCIONES PRINCIPALES

void mostrarMenu(void);

void registrarDatosDia30(Zona zonas[]);

void mostrarInformacion(Zona zonas[]);

float calcularPromedio(float historial[]);

float calcularPrediccion(float historial[]);

int verificarCumplimiento(float prediccion);

void mostrarRecomendaciones(int cumple);

#endif