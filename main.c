#include <stdio.h>
#include "vehiculo.h"
#include "cliente.h"

int main() {
    int opcion;

    do {
        printf("\n INVENTARIO CONCESIONARIA RUEDAS DE ORO\n");
        printf("1. Agregar vehículo\n");
        printf("2. Agregar cliente\n");
        printf("3. Salir\n");
        printf("Seleccione opción: ");
        scanf("%d", &opcion);
        getchar(); // limpiar buffer

        switch (opcion) {
            case 1:
                agregarVehiculo();
                break;
            case 2:
                agregarCliente();
                break;
            case 3:
                printf("Saliendo del sistema.\n");
                break;
            default:
                printf(" Opción inválida\n");
        }

    } while (opcion != 3);

    return 0;
}

