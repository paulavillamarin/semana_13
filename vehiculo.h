#ifndef VEHICULO_H
#define VEHICULO_H

typedef struct {
    int id;
    char marca[30];
    char modelo[30];
    int anio;
    float precio;
} Vehiculo;

void agregarVehiculo();

#endif
