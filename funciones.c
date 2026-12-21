#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "funciones.h"

int validarEnteroRango(const char *texto, int a, int b, int *num){
    char *fin;
    long val = strtol(texto,&fin,10);
    while (*fin == ' ')
    {
        fin++;
    }
    if (fin == texto || *fin != '\0' || val < a || val > b)
    {
        return 0;
    }
    *num = (int)val;
    return 1;
}

int validarPrecio(const char *texto, double a, double b, double *num){
    int digitos = 0, grupo = 0, decimales = -1;
    double val = 0, peso = 0.1;
    char separador = '\0';
    for (int i = 0; texto[i] != '\0'; i++)
    {
        if (isdigit((unsigned char)texto[i]))
        {
            digitos++;
            grupo++;
        }
        else if ((texto[i] == '.' || texto[i] == ',') && digitos > 0)
        {
            if (separador != '\0' && grupo != 3)
            {
                return 0;
            }
            if (separador == '\0' && strcspn(texto + i + 1,".,") == 3 && grupo > 3)
            {
                return 0;
            }
            grupo = 0;
            if (strcspn(texto + i + 1,".,") == strlen(texto + i + 1) && strlen(texto + i + 1) < 3)
            {
                if (texto[i] == separador)
                {
                    return 0;
                }
                decimales = i;
            }
            else if (separador != '\0' && texto[i] != separador)
            {
                return 0;
            }
            separador = texto[i];
        }
        else
        {
            return 0;
        }
    }
    if (digitos == 0 || digitos > 12 || (separador != '\0' && decimales == -1 && grupo != 3))
    {
        return 0;
    }
    if (decimales != -1 && grupo == 0)
    {
        return 0;
    }
    for (int i = 0; texto[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)texto[i]))
        {
            continue;
        }
        if (decimales != -1 && i > decimales)
        {
            val = val + (texto[i] - '0') * peso;
            peso = peso / 10;
        }
        else
        {
            val = val * 10 + (texto[i] - '0');
        }
    }
    if (val < a || val > b)
    {
        return 0;
    }
    *num = val;
    return 1;
}

void leerCadena(char *cadena, const char *texto){
    size_t len;
    while (*texto == ' ')
    {
        texto++;
    }
    len = strlen(texto);
    if (len > TAM_TEXTO - 1)
    {
        len = TAM_TEXTO - 1;
        while (len > 0 && ((unsigned char)texto[len] & 0xC0) == 0x80)
        {
            len--;
        }
    }
    while (len > 0 && texto[len - 1] == ' ')
    {
        len--;
    }
    memset(cadena,0,TAM_TEXTO);
    memcpy(cadena,texto,len);
}

static void simplificarTexto(char *destino, const char *origen){
    const char *tildes = "\xA1\xA9\xAD\xB3\xBA\xBC\xB1\x81\x89\x8D\x93\x9A\x9C\x91";
    const char *letras = "aeiouunaeiouun";
    const char *pos;
    int j = 0;
    for (int i = 0; origen[i] != '\0' && j < TAM_TEXTO - 1; i++)
    {
        if ((unsigned char)origen[i] == 0xC3 && origen[i + 1] != '\0')
        {
            pos = strchr(tildes,origen[i + 1]);
            if (pos != NULL)
            {
                destino[j] = letras[pos - tildes];
                j++;
                i++;
                continue;
            }
        }
        destino[j] = tolower((unsigned char)origen[i]);
        j++;
    }
    destino[j] = '\0';
}

int contieneTexto(const char *cadena, const char *parte){
    char a[TAM_TEXTO], b[TAM_TEXTO];
    simplificarTexto(a,cadena);
    simplificarTexto(b,parte);
    return strstr(a,b) != NULL;
}

const char *nombreCondicion(int condicion){
    if (condicion == 1)
    {
        return "Nuevo";
    }
    if (condicion == 2)
    {
        return "Usado";
    }
    return "-";
}

static int contarRegistros(const char *archivo, size_t tam){
    FILE *f;
    long bytes;
    f = fopen(archivo,"rb");
    if (f == NULL)
    {
        return 0;
    }
    fseek(f,0,SEEK_END);
    bytes = ftell(f);
    fclose(f);
    return bytes / (long)tam;
}

static int agregarRegistro(const char *archivo, const void *dato, size_t tam){
    FILE *f;
    int n;
    f = fopen(archivo,"ab");
    if (f == NULL)
    {
        return 0;
    }
    n = fwrite(dato,tam,1,f);
    if (fclose(f) != 0)
    {
        return 0;
    }
    return n;
}

static int cambiarRegistro(const char *archivo, const void *dato, size_t tam, int ID){
    FILE *f;
    int n;
    if (ID < 1 || ID > contarRegistros(archivo,tam))
    {
        return 0;
    }
    f = fopen(archivo,"r+b");
    if (f == NULL)
    {
        return 0;
    }
    fseek(f,(long)(ID - 1) * (long)tam,SEEK_SET);
    n = fwrite(dato,tam,1,f);
    if (fclose(f) != 0)
    {
        return 0;
    }
    return n;
}

static int leerRegistroID(const char *archivo, void *dato, size_t tam, int ID){
    FILE *f;
    int n;
    if (ID < 1)
    {
        return 0;
    }
    f = fopen(archivo,"rb");
    if (f == NULL)
    {
        return 0;
    }
    fseek(f,(long)(ID - 1) * (long)tam,SEEK_SET);
    n = fread(dato,tam,1,f);
    fclose(f);
    return n;
}

static void *leerRegistros(const char *archivo, size_t tam, int *cont){
    FILE *f;
    void *datos;
    int n = contarRegistros(archivo,tam);
    *cont = 0;
    if (n == 0)
    {
        return NULL;
    }
    datos = malloc(n * tam);
    if (datos == NULL)
    {
        return NULL;
    }
    f = fopen(archivo,"rb");
    if (f == NULL)
    {
        free(datos);
        return NULL;
    }
    *cont = fread(datos,tam,n,f);
    fclose(f);
    return datos;
}

int guardarNegocio(Negocio *negocio){
    FILE *f;
    int n;
    f = fopen("negocio.dat","wb");
    if (f == NULL)
    {
        return 0;
    }
    n = fwrite(negocio,sizeof(Negocio),1,f);
    if (fclose(f) != 0)
    {
        return 0;
    }
    return n;
}

int leerNegocio(Negocio *negocio){
    return leerRegistroID("negocio.dat",negocio,sizeof(Negocio),1);
}

int crearProducto(Producto *producto){
    producto->ID = contarRegistros("productos.dat",sizeof(Producto)) + 1;
    producto->activo = 1;
    return agregarRegistro("productos.dat",producto,sizeof(Producto));
}

int editarProducto(Producto *producto){
    return cambiarRegistro("productos.dat",producto,sizeof(Producto),producto->ID);
}

int eliminarProducto(int ID){
    Producto producto;
    if (!leerProductoID(&producto,ID))
    {
        return 0;
    }
    producto.activo = 0;
    return editarProducto(&producto);
}

int leerProductoID(Producto *producto, int ID){
    return leerRegistroID("productos.dat",producto,sizeof(Producto),ID);
}

Producto *leerTodosLosProductos(int *contP){
    return leerRegistros("productos.dat",sizeof(Producto),contP);
}

Producto *buscarProductos(Filtro *filtro, int *contP){
    int n, enc = 0;
    Producto *productos = leerTodosLosProductos(&n);
    Producto *p, aux;
    for (int i = 0; i < n; i++)
    {
        p = (productos + i);
        if (p->activo && p->cantidad > 0
            && contieneTexto(p->tipo,filtro->tipo)
            && contieneTexto(p->marca,filtro->marca)
            && (filtro->condicion == 0 || p->condicion == filtro->condicion)
            && (filtro->precioMax == 0 || p->precio <= filtro->precioMax))
        {
            *(productos + enc) = *p;
            enc++;
        }
    }
    for (int i = 0; i < enc - 1; i++)
    {
        for (int j = 0; j < enc - 1 - i; j++)
        {
            if ((productos + j)->precio > (productos + j + 1)->precio)
            {
                aux = *(productos + j);
                *(productos + j) = *(productos + j + 1);
                *(productos + j + 1) = aux;
            }
        }
    }
    *contP = enc;
    return productos;
}

int crearCliente(Cliente *cliente){
    cliente->ID = contarRegistros("clientes.dat",sizeof(Cliente)) + 1;
    cliente->activo = 1;
    return agregarRegistro("clientes.dat",cliente,sizeof(Cliente));
}

int editarCliente(Cliente *cliente){
    return cambiarRegistro("clientes.dat",cliente,sizeof(Cliente),cliente->ID);
}

int eliminarCliente(int ID){
    Cliente cliente;
    if (!leerClienteID(&cliente,ID))
    {
        return 0;
    }
    cliente.activo = 0;
    return editarCliente(&cliente);
}

int leerClienteID(Cliente *cliente, int ID){
    return leerRegistroID("clientes.dat",cliente,sizeof(Cliente),ID);
}

Cliente *leerTodosLosClientes(int *contC){
    return leerRegistros("clientes.dat",sizeof(Cliente),contC);
}

static int guardarMovimiento(Movimiento *movimiento){
    time_t ahora = time(NULL);
    movimiento->ID = contarRegistros("movimientos.dat",sizeof(Movimiento)) + 1;
    movimiento->total = movimiento->precio * movimiento->cantidad;
    strftime(movimiento->fecha,sizeof(movimiento->fecha),"%d/%m/%Y %H:%M",localtime(&ahora));
    return agregarRegistro("movimientos.dat",movimiento,sizeof(Movimiento));
}

int registrarCompra(int idProducto, int cantidad, double costo, const char *proveedor){
    Producto producto;
    Movimiento movimiento;
    memset(&movimiento,0,sizeof(Movimiento));
    if (!leerProductoID(&producto,idProducto) || !producto.activo
        || cantidad < 1 || cantidad > MAX_CANTIDAD - producto.cantidad)
    {
        return 0;
    }
    producto.cantidad = producto.cantidad + cantidad;
    if (!editarProducto(&producto))
    {
        return 0;
    }
    movimiento.clase = MOV_COMPRA;
    movimiento.idProducto = idProducto;
    movimiento.cantidad = cantidad;
    movimiento.precio = costo;
    leerCadena(movimiento.persona,proveedor);
    if (!guardarMovimiento(&movimiento))
    {
        producto.cantidad = producto.cantidad - cantidad;
        editarProducto(&producto);
        return 0;
    }
    return 1;
}

int registrarVenta(int idProducto, int idCliente, int cantidad, const char *vendedor){
    Producto producto;
    Cliente cliente;
    Movimiento movimiento;
    memset(&movimiento,0,sizeof(Movimiento));
    if (!leerProductoID(&producto,idProducto) || !producto.activo
        || !leerClienteID(&cliente,idCliente) || !cliente.activo
        || cantidad < 1 || cantidad > producto.cantidad)
    {
        return 0;
    }
    producto.cantidad = producto.cantidad - cantidad;
    if (!editarProducto(&producto))
    {
        return 0;
    }
    movimiento.clase = MOV_VENTA;
    movimiento.idProducto = idProducto;
    movimiento.idCliente = idCliente;
    movimiento.cantidad = cantidad;
    movimiento.precio = producto.precio;
    leerCadena(movimiento.persona,vendedor);
    if (!guardarMovimiento(&movimiento))
    {
        producto.cantidad = producto.cantidad + cantidad;
        editarProducto(&producto);
        return 0;
    }
    return 1;
}

Movimiento *leerTodosLosMovimientos(int *contM){
    return leerRegistros("movimientos.dat",sizeof(Movimiento),contM);
}
