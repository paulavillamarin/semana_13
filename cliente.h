#ifndef CLIENTE_H
#define CLIENTE_H

typedef struct {
    int id;
    char nombre[40];
    float presupuesto;
    int anioMin;
    int anioMax;
} Cliente;

void agregarCliente();

#endif
