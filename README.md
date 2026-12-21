# Sistema para emprendimientos

Programa en C con ventana (GTK 3) para manejar los productos, clientes, compras y ventas de cualquier
emprendimiento: ropa, comida, tecnologia, vehiculos, etc. El nombre del negocio se cambia desde **Inicio**.

![Buscar y vender](capturas/buscar.png)

## Que hace

- **Inicio:** resumen del negocio.
- **Productos:** crear, editar, eliminar y registrar compras (aumentan la cantidad).
- **Clientes:** datos, lo que buscan y su presupuesto.
- **Buscar y vender:** productos disponibles segun tipo, marca, condicion y precio maximo; registra la venta.
- **Historial:** todas las ventas y compras.

## Archivos

| Archivo | Contenido |
| --- | --- |
| `main.c` | Solo inicia el programa |
| `funciones.h` | Constantes, estructuras y prototipos |
| `funciones.c` | Validaciones, busqueda, ventas y archivos binarios |
| `interfaz.c`, `interfaz.h` | Ventana, tablas y formularios |

Los datos se guardan en `negocio.dat`, `productos.dat`, `clientes.dat` y `movimientos.dat`, en la carpeta
desde donde se abre el programa. No se suben a GitHub porque pueden tener datos de clientes.
Si se cambia una estructura de `funciones.h`, hay que borrar los `.dat` anteriores.

Cada registro se ubica por su ID con `fseek`. Al eliminar, el registro no se borra: se marca con
`activo = 0`, asi los ID no cambian y el historial sigue completo.

## Usar en Windows sin instalar nada

1. En GitHub: **Code > Download ZIP**, y extraer todo el ZIP.
2. Abrir la carpeta `ejecutable` y dar doble clic en `ejecutable.exe` (Windows 10 u 11 de 64 bits).

El `.exe` necesita los archivos `.dll` y la carpeta `share` que estan a su lado: para compartirlo hay que
enviar la carpeta `ejecutable` completa. Si Windows muestra un aviso, es porque el programa no tiene firma
digital. Las licencias de las bibliotecas estan en `ejecutable/licencias`.

## Compilar

**Windows (MSYS2, terminal UCRT64):**

```
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gtk3 mingw-w64-ucrt-x86_64-pkgconf make
make
./programa
```

**Linux (Ubuntu/Debian):**

```
sudo apt install gcc make pkg-config libgtk-3-dev
make
./programa
```

## Caso de prueba (concesionaria)

1. En **Productos** crear estos productos (condicion Usado, cantidad 1):

| Nombre | Tipo | Marca | Precio |
| --- | --- | --- | --- |
| D-Max 2015 | Camioneta | Chevrolet | 16500 |
| Luv 2010 | Camioneta | Chevrolet | 12900 |
| Luv 2008 | Camioneta | Chevrolet | 9800 |
| Hilux 2009 | Camioneta | Toyota | 13500 |

2. En **Clientes** crear a Ruben: 56 anios, busca Camioneta, marca Chevrolet, condicion Usado, presupuesto 14000.
3. Seleccionarlo y presionar **Buscar productos para el cliente**: aparecen Luv 2008 y Luv 2010.
4. Elegir una, escribir el vendedor (Jose) y presionar **Registrar venta**. Queda en **Historial**.

Quitando el precio maximo se ven todas las camionetas Chevrolet usadas, incluida la D-Max.

![Historial](capturas/historial.png)
