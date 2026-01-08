#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cliente.h"

/* VALIDACIONES */

int leerEnteroCliente(const char *mensaje, int min, int max) {
    int valor;
    char buffer[100];

    while (1) {
        printf("%s", mensaje);
        fgets(buffer, sizeof(buffer), stdin);

        if (sscanf(buffer, "%d", &valor) == 1 && valor >= min && valor <= max) {
            return valor;
        }
        printf("Error: ingrese un número válido (%d - %d)\n", min, max);
    }
}

float leerFloatPositivoCliente(const char *mensaje) {
    float valor;
    char buffer[100];

    while (1) {
        printf("%s", mensaje);
        fgets(buffer, sizeof(buffer), stdin);

        if (sscanf(buffer, "%f", &valor) == 1 && valor > 0) {
            return valor;
        }
        printf("Error: ingrese un valor positivo\n");
    }
}

/*ID ÚNICO */

int idClienteExiste(int id) {
    FILE *f = fopen("clientes.dat", "rb");
    Cliente c;

    if (f == NULL) return 0;

    while (fread(&c, sizeof(Cliente), 1, f)) {
        if (c.id == id) {
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

int leerIdClienteUnico() {
    int id;

    do {
        id = leerEnteroCliente("Ingrese ID del cliente: ", 1, 99999);

        if (idClienteExiste(id)) {
            printf("Ese ID ya existe. Ingrese otro.\n");
        }

    } while (idClienteExiste(id));

    return id;
}

/*AGREGAR CLIENTE*/

void agregarCliente() {
    FILE *f = fopen("clientes.dat", "ab");
    Cliente c;

    if (f == NULL) {
        printf("Error al abrir archivo\n");
        return;
    }

    c.id = leerIdClienteUnico();

    printf("Ingrese nombre del cliente: ");
    fgets(c.nombre, sizeof(c.nombre), stdin);
    c.nombre[strcspn(c.nombre, "\n")] = 0;

    c.presupuesto = leerFloatPositivoCliente("Ingrese presupuesto máximo: ");

    c.anioMin = leerEnteroCliente("Ingrese año mínimo deseado: ", 1990, 2026);
    c.anioMax = leerEnteroCliente("Ingrese año máximo deseado: ", c.anioMin, 2026);

    fwrite(&c, sizeof(Cliente), 1, f);
    fclose(f);

    printf("Cliente guardado correctamente\n");
}
