#include "funciones.h"
#include <stdlib.h>

/* Rutas de archivos */
const char *INVENTARIO_FILE = "inventario.dat";
const char *VENTAS_FILE = "ventas.dat";
const char *CLIENTES_FILE = "clientes.dat";

void leer_linea(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    size_t ln = strlen(buf);
    if (ln > 0 && (buf[ln-1] == '\n' || buf[ln-1] == '\r')) buf[ln-1] = '\0';
}

int es_cadena_vacia(const char *s) {
    if (s == NULL) return 1;
    while (*s != '\0') {
        if (*s != ' ' && *s != '\t' && *s != '\n' && *s != '\r') return 0;
        s++;
    }
    return 1;
}

void a_minusculas(char *dest, const char *src, size_t dest_size) {
    size_t i = 0;
    if (dest_size == 0) return;
    while (src[i] != '\0' && i < dest_size - 1) {
        char c = src[i];
        if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
        dest[i] = c;
        i++;
    }
    dest[i] = '\0';
}

int validar_precio(double precio) { return precio >= 0.0 ? 1 : 0; }
int validar_anio(int anio) { return anio > 0 ? 1 : 0; }
int validar_puertas(int puertas) { return (puertas == 3 || puertas == 5) ? 1 : 0; }

int validar_tipo_combustible(const char *tipo) {
    if (tipo == NULL) return 0;
    char tmp[32];
    a_minusculas(tmp, tipo, sizeof(tmp));
    return (strcmp(tmp, "electrico") == 0 || strcmp(tmp, "gas") == 0);
}

int validar_fecha(const char *fecha) {
    if (fecha == NULL || strlen(fecha) != 10) return 0;
    return (fecha[4] == '-' && fecha[7] == '-');
}

int validar_nombre(const char *nombre) {
    return (nombre != NULL && strlen(nombre) > 0);
}

int asegurar_archivos(void) {
    FILE *f;
    const char *files[] = {INVENTARIO_FILE, VENTAS_FILE, CLIENTES_FILE};
    for(int i=0; i<3; i++) {
        f = fopen(files[i], "ab+");
        if (f != NULL) fclose(f);
    }
    return 1;
}

int agregar_vehiculo(const Vehiculo *v) {
    FILE *f = fopen(INVENTARIO_FILE, "ab");
    if (f == NULL) return 0;
    int res = fwrite(v, sizeof(Vehiculo), 1, f) == 1;
    fclose(f);
    return res;
}

int agregar_vehiculo_interactivo(void) {
    Vehiculo v;
    char buf[128];
    v.id_vehiculo = obtener_siguiente_id_vehiculo();
    printf("ID asignado: %d\nMarca: ", v.id_vehiculo); leer_linea(v.marca, MARCA_LEN);
    printf("Modelo: "); leer_linea(v.modelo, MODELO_LEN);
    do { printf("Anio: "); leer_linea(buf, sizeof(buf)); v.anio = atoi(buf); } while(!validar_anio(v.anio));
    do { printf("Precio: "); leer_linea(buf, sizeof(buf)); v.precio = atof(buf); } while(!validar_precio(v.precio));
    do { printf("Puertas (3/5): "); leer_linea(buf, sizeof(buf)); v.puertas = atoi(buf); } while(!validar_puertas(v.puertas));
    do { printf("Tipo combustible (electrico/gas): "); leer_linea(v.tipo_combustible, sizeof(v.tipo_combustible)); } while(!validar_tipo_combustible(v.tipo_combustible));
    printf("Estado (nuevo/usado): "); leer_linea(v.estado, sizeof(v.estado));
    v.disponible = 1;
    return agregar_vehiculo(&v);
}

int listar_todos(void) {
    FILE *f = fopen(INVENTARIO_FILE, "rb");
    if (f == NULL) return 0;
    Vehiculo v;
    printf("%-4s %-15s %-15s %-6s %-10s\n", "ID", "Marca", "Modelo", "Anio", "Precio");
    while (fread(&v, sizeof(Vehiculo), 1, f) == 1) {
        if (v.disponible) printf("%-4d %-15.15s %-15.15s %-6d %10.2f\n", v.id_vehiculo, v.marca, v.modelo, v.anio, v.precio);
    }
    fclose(f);
    return 1;
}

int buscar_vehiculos(const char *marca_filter, const char *modelo_filter, double pmin, double pmax, int anio, int pta, const char *tipo) {
    FILE *f = fopen(INVENTARIO_FILE, "rb");
    if (f == NULL) return -1;
    Vehiculo v;
    int found = 0;
    while (fread(&v, sizeof(Vehiculo), 1, f) == 1) {
        if (!v.disponible) continue; 
        int ok = 1;
        char m_reg[MARCA_LEN];
        a_minusculas(m_reg, v.marca, sizeof(m_reg));
        
        if (!es_cadena_vacia(marca_filter) && strstr(m_reg, marca_filter) == NULL) ok = 0;
        
        if (ok) {
            printf("ID: %d | %s %s | $%.2f\n", v.id_vehiculo, v.marca, v.modelo, v.precio);
            found++;
        }
    }
    fclose(f);
    return found;
}

int buscar_vehiculos_interactivo(void) {
    char marca[MARCA_LEN];
    printf("Marca a buscar: "); leer_linea(marca, MARCA_LEN);
    return buscar_vehiculos(marca, "", -1, -1, -1, -1, "");
}

int registrar_venta(int id_vehiculo, const char *nombre_cliente, double monto, const char *fecha) {
    FILE *f = fopen(INVENTARIO_FILE, "r+b");
    if (!f) return 0;
    Vehiculo v;
    int found = 0;
    while (fread(&v, sizeof(Vehiculo), 1, f) == 1) {
        if (v.id_vehiculo == id_vehiculo && v.disponible) {
            v.disponible = 0;
            fseek(f, -(long)sizeof(Vehiculo), SEEK_CUR);
            fwrite(&v, sizeof(Vehiculo), 1, f);
            found = 1;
            break;
        }
    }
    fclose(f);
    if (!found) return 0;
    
    FILE *fv = fopen(VENTAS_FILE, "ab");
    if (!fv) return 0;
    Venta vt;
    vt.id_venta = obtener_siguiente_id_venta();
    vt.id_vehiculo_vendido = id_vehiculo;
    vt.monto_final = monto;
    strncpy(vt.nombre_cliente, nombre_cliente, NOMBRE_LEN-1);
    strncpy(vt.fecha, fecha, FECHA_LEN-1);
    fwrite(&vt, sizeof(Venta), 1, fv);
    fclose(fv);
    return 1;
}

int registrar_venta_interactivo(void) {
    char idb[10], nombre[NOMBRE_LEN], fecha[FECHA_LEN], montob[20];
    printf("ID vehiculo: "); leer_linea(idb, 10);
    printf("Nombre cliente: "); leer_linea(nombre, NOMBRE_LEN);
    printf("Monto: "); leer_linea(montob, 20);
    printf("Fecha (YYYY-MM-DD): "); leer_linea(fecha, FECHA_LEN);
    return registrar_venta(atoi(idb), nombre, atof(montob), fecha);
}

int obtener_siguiente_id_vehiculo(void) {
    FILE *f = fopen(INVENTARIO_FILE, "rb");
    if (!f) return 1;
    Vehiculo v; int max = 0;
    while(fread(&v, sizeof(Vehiculo), 1, f)) if(v.id_vehiculo > max) max = v.id_vehiculo;
    fclose(f); return max + 1;
}

int obtener_siguiente_id_venta(void) {
    FILE *f = fopen(VENTAS_FILE, "rb");
    if (!f) return 1;
    Venta v; int max = 0;
    while(fread(&v, sizeof(Venta), 1, f)) if(v.id_venta > max) max = v.id_venta;
    fclose(f); return max + 1;
}

int obtener_siguiente_id_cliente(void) {
    FILE *f = fopen(CLIENTES_FILE, "rb");
    if (!f) return 1;
    Cliente c; int max = 0;
    while(fread(&c, sizeof(Cliente), 1, f)) if(c.id_cliente > max) max = c.id_cliente;
    fclose(f); return max + 1;
}

int agregar_cliente(const Cliente *c) {
    FILE *f = fopen(CLIENTES_FILE, "ab");
    if (!f) return 0;
    int res = fwrite(c, sizeof(Cliente), 1, f) == 1;
    fclose(f); return res;
}

int agregar_cliente_interactivo(void) {
    Cliente c;
    char buf[10];
    c.id_cliente = obtener_siguiente_id_cliente();
    do { printf("Nombre: "); leer_linea(c.nombre, NOMBRE_LEN); } while(!validar_nombre(c.nombre));
    printf("Edad: "); leer_linea(buf, 10); c.edad = atoi(buf);
    printf("Cedula: "); leer_linea(c.cedula, 32);
    printf("Telefono: "); leer_linea(c.telefono, 32);
    int res = agregar_cliente(&c);
    if (res) {
        printf("Cliente registrado con exito.\n");
        printf("Iniciando busqueda de vehiculos para este cliente...\n");
        buscar_vehiculos_interactivo();
        char resp[8];
        printf("Desea realizar la venta ahora? (s/n): ");
        leer_linea(resp, sizeof(resp));
        if (resp[0] == 's' || resp[0] == 'S') {
            if (registrar_venta_con_cliente(c.nombre)) {
                printf("Venta registrada para cliente %s.\n", c.nombre);
            } else {
                printf("Error al registrar la venta.\n");
            }
        }
    }
    return res;
}

int registrar_venta_con_cliente(const char *nombre) {
    if (nombre == NULL || strlen(nombre) == 0) return 0;
    printf("Buscar o listar vehiculos disponibles para elegir uno.\n");
    buscar_vehiculos_interactivo();
    char idb[16], montob[32], fecha[FECHA_LEN];
    printf("ID vehiculo a vender: "); leer_linea(idb, sizeof(idb));
    printf("Monto final: "); leer_linea(montob, sizeof(montob));
    printf("Fecha (YYYY-MM-DD): "); leer_linea(fecha, FECHA_LEN);
    return registrar_venta(atoi(idb), nombre, atof(montob), fecha);
}

int listar_clientes(void) {
    FILE *f = fopen(CLIENTES_FILE, "rb");
    if (!f) return 0;
    Cliente c;
    while(fread(&c, sizeof(Cliente), 1, f)) printf("ID: %d | Nombre: %s\n", c.id_cliente, c.nombre);
    fclose(f); return 1;
}

int listar_ventas(void) {
    FILE *f = fopen(VENTAS_FILE, "rb");
    if (!f) return 0;
    Venta v;
    while(fread(&v, sizeof(Venta), 1, f)) printf("Venta ID: %d | Vehiculo ID: %d | Cliente: %s\n", v.id_venta, v.id_vehiculo_vendido, v.nombre_cliente);
    fclose(f); return 1;
}