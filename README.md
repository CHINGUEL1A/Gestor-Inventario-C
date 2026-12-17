# Gestor de Inventario en C

Aplicación de consola hecha en C para registrar y administrar productos de un pequeño inventario. Los datos se guardan automáticamente en un archivo CSV local para conservarlos entre ejecuciones.

## Funciones

- Registrar productos con nombre, categoría, cantidad y precio.
- Listar los productos y consultar uno por su ID.
- Actualizar los datos de un producto.
- Eliminar productos con confirmación.
- Mostrar un resumen de unidades y valor estimado del inventario.
- Guardar y cargar la información desde inventario.csv.

## Requisitos

- GCC (MinGW-w64 en Windows, o GCC en Linux/macOS).
- Una terminal o consola.

## Compilar y ejecutar en Windows

En la carpeta que contiene main.c, ejecuta:

~~~sh
gcc -std=c11 -Wall -Wextra -pedantic main.c -o gestor-inventario.exe
~~~

Luego inicia el programa:

~~~sh
.\gestor-inventario.exe
~~~

## Compilar y ejecutar en Linux o macOS

~~~sh
gcc -std=c11 -Wall -Wextra -pedantic main.c -o gestor-inventario
./gestor-inventario
~~~

## Archivo de datos

Al agregar o modificar productos, el programa crea o actualiza inventario.csv en la carpeta desde la que se ejecuta. Si el archivo no existe, comienza con una lista vacía. Para mantener el formato CSV sencillo, los nombres y las categorías no aceptan comas.

## Estructura

- main.c: menú, validación de entradas, operaciones del inventario y persistencia CSV.
- inventario.csv: archivo de datos generado al usar el programa; no se incluye hasta la primera ejecución.

Este proyecto es de consola y utiliza la biblioteca estándar de C, sin dependencias externas.
