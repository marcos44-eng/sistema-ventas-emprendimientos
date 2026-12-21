#ifndef FUNCIONES_H
#define FUNCIONES_H
#include <stddef.h>
#define TAM_TEXTO 200
#define MAX_LETRAS 45
#define MAX_PRECIO 9999999
#define MAX_CANTIDAD 100000
#define MOV_COMPRA 1
#define MOV_VENTA 2

typedef struct
{
    char nombre[TAM_TEXTO];
}Negocio;

typedef struct
{
    int ID;
    char nombre[TAM_TEXTO];
    char tipo[TAM_TEXTO];
    char marca[TAM_TEXTO];
    int condicion;
    double precio;
    int cantidad;
    int activo;
}Producto;

typedef struct
{
    int ID;
    char nombre[TAM_TEXTO];
    int edad;
    char telefono[TAM_TEXTO];
    char tipo[TAM_TEXTO];
    char marca[TAM_TEXTO];
    int condicion;
    double presupuesto;
    int activo;
}Cliente;

typedef struct
{
    int ID;
    int clase;
    int idProducto;
    int idCliente;
    int cantidad;
    double precio;
    double total;
    char persona[TAM_TEXTO];
    char fecha[20];
}Movimiento;

typedef struct
{
    char tipo[TAM_TEXTO];
    char marca[TAM_TEXTO];
    int condicion;
    double precioMax;
}Filtro;

int validarEnteroRango(const char *texto, int a, int b, int *num);
int validarPrecio(const char *texto, double a, double b, double *num);
void leerCadena(char *cadena, const char *texto);
int contieneTexto(const char *cadena, const char *parte);
const char *nombreCondicion(int condicion);

int guardarNegocio(Negocio *negocio);
int leerNegocio(Negocio *negocio);

int crearProducto(Producto *producto);
int editarProducto(Producto *producto);
int eliminarProducto(int ID);
int leerProductoID(Producto *producto, int ID);
Producto *leerTodosLosProductos(int *contP);
Producto *buscarProductos(Filtro *filtro, int *contP);

int crearCliente(Cliente *cliente);
int editarCliente(Cliente *cliente);
int eliminarCliente(int ID);
int leerClienteID(Cliente *cliente, int ID);
Cliente *leerTodosLosClientes(int *contC);

int registrarCompra(int idProducto, int cantidad, double costo, const char *proveedor);
int registrarVenta(int idProducto, int idCliente, int cantidad, const char *vendedor);
Movimiento *leerTodosLosMovimientos(int *contM);
#endif
