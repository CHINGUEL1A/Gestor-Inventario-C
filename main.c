#define _CRT_SECURE_NO_WARNINGS
#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTOS 500
#define MAX_NOMBRE 80
#define MAX_CATEGORIA 60
#define ARCHIVO_DATOS "inventario.csv"

typedef struct {
    int id;
    char nombre[MAX_NOMBRE];
    char categoria[MAX_CATEGORIA];
    int cantidad;
    double precio;
} Producto;

static Producto productos[MAX_PRODUCTOS];
static size_t totalProductos = 0;
static int siguienteId = 1;

static bool leerLinea(const char *mensaje, char *destino, size_t capacidad) {
    if (mensaje != NULL) {
        fputs(mensaje, stdout);
    }
    if (fgets(destino, (int)capacidad, stdin) == NULL) {
        return false;
    }

    size_t longitud = strcspn(destino, "\r\n");
    if (destino[longitud] == '\0') {
        int caracter;
        while ((caracter = getchar()) != '\n' && caracter != EOF) {
            /* Descarta el resto de una entrada demasiado larga. */
        }
    }
    destino[longitud] = '\0';
    return true;
}

static bool leerEntero(const char *mensaje, int minimo, int maximo, int *resultado) {
    char linea[128];
    for (;;) {
        if (!leerLinea(mensaje, linea, sizeof(linea))) {
            return false;
        }

        char *inicio = linea;
        while (isspace((unsigned char)*inicio)) {
            inicio++;
        }
        errno = 0;
        char *fin;
        long valor = strtol(inicio, &fin, 10);
        while (isspace((unsigned char)*fin)) {
            fin++;
        }

        if (inicio == fin || *fin != '\0' || errno == ERANGE ||
            valor < minimo || valor > maximo) {
            printf("Ingresa un número entero entre %d y %d.\n", minimo, maximo);
            continue;
        }
        *resultado = (int)valor;
        return true;
    }
}

static bool leerDecimal(const char *mensaje, double minimo, double *resultado) {
    char linea[128];
    for (;;) {
        if (!leerLinea(mensaje, linea, sizeof(linea))) {
            return false;
        }

        char *inicio = linea;
        while (isspace((unsigned char)*inicio)) {
            inicio++;
        }
        errno = 0;
        char *fin;
        double valor = strtod(inicio, &fin);
        while (isspace((unsigned char)*fin)) {
            fin++;
        }

        if (inicio == fin || *fin != '\0' || errno == ERANGE ||
            !isfinite(valor) || valor < minimo) {
            printf("Ingresa un valor numérico mayor o igual a %.2f.\n", minimo);
            continue;
        }
        *resultado = valor;
        return true;
    }
}

static bool leerTexto(const char *mensaje, char *destino, size_t capacidad) {
    for (;;) {
        if (!leerLinea(mensaje, destino, capacidad)) {
            return false;
        }

        char *inicio = destino;
        while (isspace((unsigned char)*inicio)) {
            inicio++;
        }
        char *fin = inicio + strlen(inicio);
        while (fin > inicio && isspace((unsigned char)fin[-1])) {
            fin--;
        }
        *fin = '\0';
        if (inicio != destino) {
            memmove(destino, inicio, (size_t)(fin - inicio) + 1);
        }

        if (destino[0] == '\0') {
            puts("El campo no puede estar vacío.");
            continue;
        }
        if (strchr(destino, ',') != NULL) {
            puts("No uses comas; el inventario se guarda en formato CSV.");
            continue;
        }
        return true;
    }
}

static bool guardarInventario(void) {
    FILE *archivo = fopen(ARCHIVO_DATOS, "w");
    if (archivo == NULL) {
        perror("No se pudo guardar el inventario");
        return false;
    }

    bool correcto = fprintf(archivo, "id,nombre,categoria,cantidad,precio\n") >= 0;
    for (size_t i = 0; correcto && i < totalProductos; i++) {
        Producto p = productos[i];
        correcto = fprintf(archivo, "%d,%s,%s,%d,%.2f\n",
                           p.id, p.nombre, p.categoria, p.cantidad, p.precio) >= 0;
    }
    if (fclose(archivo) != 0) {
        correcto = false;
    }
    if (!correcto) {
        puts("Ocurrió un error al escribir inventario.csv.");
    }
    return correcto;
}

static void cargarInventario(void) {
    FILE *archivo = fopen(ARCHIVO_DATOS, "r");
    if (archivo == NULL) {
        return; /* La primera ejecución empieza con el inventario vacío. */
    }

    char linea[256];
    while (fgets(linea, sizeof(linea), archivo) != NULL && totalProductos < MAX_PRODUCTOS) {
        Producto p;
        if (sscanf(linea, "%d,%79[^,],%59[^,],%d,%lf",
                   &p.id, p.nombre, p.categoria, &p.cantidad, &p.precio) == 5 &&
            p.id > 0 && p.cantidad >= 0 && isfinite(p.precio) && p.precio >= 0.0) {
            productos[totalProductos++] = p;
            if (p.id >= siguienteId && p.id < 2147483647) {
                siguienteId = p.id + 1;
            }
        }
        /* La cabecera CSV y las filas dañadas se omiten. */
    }
    fclose(archivo);
}

static int buscarIndice(int id) {
    for (size_t i = 0; i < totalProductos; i++) {
        if (productos[i].id == id) {
            return (int)i;
        }
    }
    return -1;
}

static void mostrarTabla(void) {
    if (totalProductos == 0) {
        puts("\nEl inventario está vacío.\n");
        return;
    }

    printf("\n%-6s %-25s %-18s %10s %12s\n",
           "ID", "PRODUCTO", "CATEGORÍA", "CANTIDAD", "PRECIO");
    puts("-------------------------------------------------------------------------");
    for (size_t i = 0; i < totalProductos; i++) {
        Producto p = productos[i];
        printf("%-6d %-25.25s %-18.18s %10d %12.2f\n",
               p.id, p.nombre, p.categoria, p.cantidad, p.precio);
    }
    putchar('\n');
}

static void agregarProducto(void) {
    if (totalProductos >= MAX_PRODUCTOS) {
        printf("Se alcanzó el límite de %d productos.\n", MAX_PRODUCTOS);
        return;
    }

    Producto p;
    p.id = siguienteId;
    if (!leerTexto("Nombre del producto: ", p.nombre, sizeof(p.nombre)) ||
        !leerTexto("Categoría: ", p.categoria, sizeof(p.categoria)) ||
        !leerEntero("Cantidad inicial: ", 0, 1000000, &p.cantidad) ||
        !leerDecimal("Precio por unidad: ", 0.0, &p.precio)) {
        return;
    }

    productos[totalProductos++] = p;
    if (siguienteId < 2147483647) {
        siguienteId++;
    }
    if (guardarInventario()) {
        printf("Producto agregado con ID %d.\n", p.id);
    }
}

static void consultarProducto(void) {
    int id;
    if (!leerEntero("ID que deseas consultar: ", 1, 2147483647, &id)) {
        return;
    }
    int indice = buscarIndice(id);
    if (indice < 0) {
        printf("No existe un producto con ID %d.\n", id);
        return;
    }
    Producto p = productos[indice];
    printf("\nID: %d\nNombre: %s\nCategoría: %s\nCantidad: %d\nPrecio: %.2f\n\n",
           p.id, p.nombre, p.categoria, p.cantidad, p.precio);
}

static void actualizarProducto(void) {
    int id;
    if (!leerEntero("ID del producto que deseas editar: ", 1, 2147483647, &id)) {
        return;
    }
    int indice = buscarIndice(id);
    if (indice < 0) {
        printf("No existe un producto con ID %d.\n", id);
        return;
    }

    Producto nuevo = productos[indice];
    puts("Ingresa los datos actualizados:");
    if (!leerTexto("Nombre: ", nuevo.nombre, sizeof(nuevo.nombre)) ||
        !leerTexto("Categoría: ", nuevo.categoria, sizeof(nuevo.categoria)) ||
        !leerEntero("Cantidad: ", 0, 1000000, &nuevo.cantidad) ||
        !leerDecimal("Precio por unidad: ", 0.0, &nuevo.precio)) {
        return;
    }

    productos[indice] = nuevo;
    if (guardarInventario()) {
        puts("Producto actualizado.");
    }
}

static void eliminarProducto(void) {
    int id;
    if (!leerEntero("ID del producto que deseas eliminar: ", 1, 2147483647, &id)) {
        return;
    }
    int indice = buscarIndice(id);
    if (indice < 0) {
        printf("No existe un producto con ID %d.\n", id);
        return;
    }

    char respuesta[16];
    if (!leerLinea("¿Confirmas la eliminación? (s/n): ", respuesta, sizeof(respuesta))) {
        return;
    }
    if (tolower((unsigned char)respuesta[0]) != 's') {
        puts("Operación cancelada.");
        return;
    }

    for (size_t i = (size_t)indice; i + 1 < totalProductos; i++) {
        productos[i] = productos[i + 1];
    }
    totalProductos--;
    if (guardarInventario()) {
        puts("Producto eliminado.");
    }
}

static void mostrarResumen(void) {
    long long unidades = 0;
    double valorTotal = 0.0;
    for (size_t i = 0; i < totalProductos; i++) {
        unidades += productos[i].cantidad;
        valorTotal += (double)productos[i].cantidad * productos[i].precio;
    }
    printf("\nProductos registrados: %zu\n", totalProductos);
    printf("Unidades en inventario: %lld\n", unidades);
    printf("Valor estimado del inventario: %.2f\n\n", valorTotal);
}

static void mostrarMenu(void) {
    puts("\n=================================");
    puts("       GESTOR DE INVENTARIO");
    puts("=================================");
    puts("1. Agregar producto");
    puts("2. Listar productos");
    puts("3. Consultar por ID");
    puts("4. Actualizar producto");
    puts("5. Eliminar producto");
    puts("6. Ver resumen del inventario");
    puts("0. Guardar y salir");
}

int main(void) {
    cargarInventario();
    printf("Inventario cargado: %zu producto(s).\n", totalProductos);

    int opcion;
    for (;;) {
        mostrarMenu();
        if (!leerEntero("Opción: ", 0, 6, &opcion)) {
            putchar('\n');
            break;
        }

        switch (opcion) {
            case 1: agregarProducto(); break;
            case 2: mostrarTabla(); break;
            case 3: consultarProducto(); break;
            case 4: actualizarProducto(); break;
            case 5: eliminarProducto(); break;
            case 6: mostrarResumen(); break;
            case 0:
                guardarInventario();
                puts("Inventario guardado. ¡Hasta luego!");
                return 0;
            default: break;
        }
    }

    guardarInventario();
    return 0;
}
