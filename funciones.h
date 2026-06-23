#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>
#include <string.h>

#define MARCA_LEN 50
#define MODELO_LEN 50
#define NOMBRE_LEN 100
#define FECHA_LEN 11

typedef struct {
    int id_vehiculo;
    char marca[MARCA_LEN];
    char modelo[MODELO_LEN];
    int anio;
    double precio;
    int puertas; /* 3 o 5 */
    char tipo_combustible[10]; /* "electrico" o "gas" */
    char estado[10]; /* "nuevo" o "usado" */
    int disponible; /* 1 = disponible, 0 = vendido */
} Vehiculo;

typedef struct {
    int id_venta;
    char nombre_cliente[NOMBRE_LEN];
    int id_vehiculo_vendido;
    double monto_final;
    char fecha[FECHA_LEN]; /* YYYY-MM-DD */
} Venta;

typedef struct {
    int id_cliente;
    char nombre[NOMBRE_LEN];
    int edad;
    char cedula[32];
    char telefono[32];
} Cliente;

/* Inicialización de archivos (crea si no existen) */
int inicializar_archivos(void);

/* Agrega un vehículo (usa id en v->id_vehiculo) */
int agregar_vehiculo(const Vehiculo *v);

/* Listar todos los vehículos (imprime en stdout) */
int listar_todos(void);

/* Buscar vehículos con filtros; parámetros opcionales: pasar cadena vacía para ignorar; pasar precio_min < 0 para ignorar, precio_max < 0 para ignorar; pasar anio <= 0 para ignorar; puertas <= 0 para ignorar. Retorna número de coincidencias o -1 en error. */
int buscar_vehiculos(const char *marca_filter, const char *modelo_filter, double precio_min, double precio_max, int anio_filter, int puertas_filter, const char *tipo_combustible_filter);

/* Registrar venta: retorna 1 si éxito, 0 si no (ej. vehículo no encontrado o ya vendido). fecha debe ser formato "YYYY-MM-DD". */
int registrar_venta(int id_vehiculo, const char *nombre_cliente, double monto_final, const char *fecha);

/* Helpers: obtener siguiente id para vehículo/venta (1-based) */
int obtener_siguiente_id_vehiculo(void);
int obtener_siguiente_id_venta(void);

int obtener_siguiente_id_cliente(void);

int agregar_cliente(const Cliente *c);
int agregar_cliente_interactivo(void);
int listar_clientes(void);
int cliente_tiene_venta(const char *nombre);

/* Asegurar creacion de archivos antes de usar */
int asegurar_archivos(void);

/* Listar ventas */
int listar_ventas(void);

/* Validaciones de entrada */
int validar_precio(double precio);
int validar_anio(int anio);
int validar_puertas(int puertas);
int validar_tipo_combustible(const char *tipo);
int validar_fecha(const char *fecha);
int validar_nombre(const char *nombre);

/* Funciones interactivas públicas (realizan lecturas por stdin y operaciones con FILE) */
void leer_linea(char *buf, int size);
int agregar_vehiculo_interactivo(void);
int buscar_vehiculos_interactivo(void);
int registrar_venta_interactivo(void);
int registrar_venta_con_cliente(const char *nombre);

#endif