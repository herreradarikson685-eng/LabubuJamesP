#include "funciones.h"

#include <stdio.h>
#include <ctype.h>

int main(void) {
    /* CREACIÓN SEGURA DE ARCHIVOS ANTES DE OPERAR */
    if (!asegurar_archivos()) {
        printf("Error crítico: No se pudieron crear los archivos de la base de datos.\n");
        return 1;
    }

    char optbuf[16];
    while (1) {
        printf("\nSGIC - Ruedas de Oro (version basica)\n");
        printf("1) Agregar vehiculo (interactivo)\n");
        printf("2) Listar inventario\n");
        printf("3) Buscar vehiculos (interactivo)\n");
        printf("4) Registrar cliente (interactivo)\n");
        printf("5) Registrar venta (interactivo)\n");
        printf("6) Listar ventas\n");
        printf("7) Listar clientes\n");
        printf("8) Salir\n");
        printf("Elija una opcion: ");
        leer_linea(optbuf, sizeof(optbuf));
        int opt = 0;
        if (sscanf(optbuf, "%d", &opt) != 1) opt = 0;

        switch (opt) {
            case 1:
                if (agregar_vehiculo_interactivo()) printf("Vehiculo agregado.\n");
                else printf("Error al agregar vehiculo.\n");
                break;
            case 2:
                listar_todos();
                break;
            case 3:
                buscar_vehiculos_interactivo();
                break;
            case 4:
                if (agregar_cliente_interactivo()) printf("Cliente registrado.\n");
                else printf("Error al registrar cliente.\n");
                break;
            case 5:
                if (registrar_venta_interactivo()) printf("Venta registrada.\n");
                else printf("Error al registrar venta.\n");
                break;
            case 6:
                listar_ventas();
                break;
            case 7:
                listar_clientes();
                break;
            case 8:
                printf("Saliendo.\n");
                return 0;
            default:
                printf("Opcion no valida.\n");
        }
    }
    return 0;
}