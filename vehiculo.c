#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vehiculo.h"

/* ================= VALIDACIONES ================= */

int leerEntero(const char *mensaje, int min, int max) {
    int valor;
    char buffer[100];

    while (1) {
        printf("%s", mensaje);
        fgets(buffer, sizeof(buffer), stdin);

        if (sscanf(buffer, "%d", &valor) == 1 && valor >= min && valor <= max) {
            return valor;
        }
        printf("❌ Error: ingrese un número válido (%d - %d)\n", min, max);
    }
}

float leerFloatPositivo(const char *mensaje) {
    float valor;
    char buffer[100];

    while (1) {
        printf("%s", mensaje);
        fgets(buffer, sizeof(buffer), stdin);

        if (sscanf(buffer, "%f", &valor) == 1 && valor > 0) {
            return valor;
        }
        printf("❌ Error: ingrese un valor positivo\n");
    }
}

/* ================= ID ÚNICO ================= */

int idVehiculoExiste(int id) {
    FILE *f = fopen("vehiculos.dat", "rb");
    Vehiculo v;

    if (f == NULL) return 0;

    while (fread(&v, sizeof(Vehiculo), 1, f)) {
        if (v.id == id) {
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

int leerIdVehiculoUnico() {
    int id;

    do {
        id = leerEntero("Ingrese ID del vehículo: ", 1, 99999);

        if (idVehiculoExiste(id)) {
            printf("Ese ID ya existe. Intente otro.\n");
        }

    } while (idVehiculoExiste(id));

    return id;
}

/* ================= AGREGAR VEHÍCULO ================= */

void agregarVehiculo() {
    FILE *f = fopen("vehiculos.dat", "ab");
    Vehiculo v;

    if (f == NULL) {
        printf("Error al abrir archivo\n");
        return;
    }

    v.id = leerIdVehiculoUnico();

    printf("Ingrese marca: ");
    fgets(v.marca, sizeof(v.marca), stdin);
    v.marca[strcspn(v.marca, "\n")] = 0;

    printf("Ingrese modelo: ");
    fgets(v.modelo, sizeof(v.modelo), stdin);
    v.modelo[strcspn(v.modelo, "\n")] = 0;

    v.anio = leerEntero("Ingrese año: ", 1990, 2026);
    v.precio = leerFloatPositivo("Ingrese precio: ");

    fwrite(&v, sizeof(Vehiculo), 1, f);
    fclose(f);

    printf("Vehículo guardado correctamente\n");
}
