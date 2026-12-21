#include <gtk/gtk.h>
#include <stdlib.h>
#include <string.h>
#include "funciones.h"
#include "interfaz.h"

typedef struct
{
    GtkWidget *ventana;
    GtkWidget *paginas;
    GtkWidget *titulo;
    GtkWidget *nombreNegocio;
    GtkWidget *resumen[6];
    GtkWidget *tablaProductos;
    GtkWidget *tablaClientes;
    GtkWidget *tablaVender;
    GtkWidget *tablaHistorial;
    GtkWidget *cliente;
    GtkWidget *tipo;
    GtkWidget *marca;
    GtkWidget *condicion;
    GtkWidget *precioMax;
    GtkWidget *cantidad;
    GtkWidget *vendedor;
    GtkWidget *aviso;
}Interfaz;

static Interfaz ui;

static const char *ESTILO =
    "window, .fondo { background: #f4f6f8; color: #1f2933; }"
    ".barra { background: #17324d; padding: 14px 18px; }"
    ".barra label { color: #ffffff; font-size: 18px; font-weight: bold; }"
    "stacksidebar list { background: #ffffff; }"
    "stacksidebar row { padding: 12px 14px; }"
    "stacksidebar row label { color: #1f2933; }"
    "stacksidebar row:selected { background: #dcebf7; box-shadow: inset 4px 0 #1f6fb2; }"
    ".encabezado { font-size: 18px; font-weight: bold; color: #17324d; }"
    ".tarjeta { background: #ffffff; border: 1px solid #d5dce3; border-radius: 8px; padding: 16px; }"
    ".numero { font-size: 22px; font-weight: bold; color: #1f6fb2; }"
    ".ayuda { color: #52606d; }"
    "treeview { color: #1f2933; background: #ffffff; }"
    "treeview header button label { color: #3e4c59; }"
    "messagedialog .dialog-vbox { padding: 12px; }"
    "messagedialog .dialog-action-area button { padding: 8px 14px; }"
    "treeview:selected { background: #1f6fb2; color: #ffffff; }"
    "button.principal { background: #1f6fb2; border-color: #1f6fb2; }"
    "button.principal label { color: #ffffff; }"
    "button.principal:hover { background: #185a91; }";

static void actualizarTodo(void);
static void actualizarVender(void);

static void ponerClase(GtkWidget *widget, const char *clase){
    gtk_style_context_add_class(gtk_widget_get_style_context(widget),clase);
}

static void mostrarMensaje(GtkWidget *padre, GtkMessageType clase, const char *mensaje){
    GtkWidget *dialogo = gtk_message_dialog_new(GTK_WINDOW(padre),GTK_DIALOG_MODAL,clase,
                                                GTK_BUTTONS_NONE,"%s",mensaje);
    gtk_dialog_add_button(GTK_DIALOG(dialogo),"Aceptar",GTK_RESPONSE_OK);
    gtk_dialog_run(GTK_DIALOG(dialogo));
    gtk_widget_destroy(dialogo);
}

static int confirmar(const char *mensaje){
    int resp;
    GtkWidget *dialogo = gtk_message_dialog_new(GTK_WINDOW(ui.ventana),GTK_DIALOG_MODAL,
                                                GTK_MESSAGE_QUESTION,GTK_BUTTONS_NONE,"%s",mensaje);
    gtk_dialog_add_buttons(GTK_DIALOG(dialogo),"No",GTK_RESPONSE_NO,"Si",GTK_RESPONSE_YES,NULL);
    gtk_dialog_set_default_response(GTK_DIALOG(dialogo),GTK_RESPONSE_NO);
    resp = gtk_dialog_run(GTK_DIALOG(dialogo));
    gtk_widget_destroy(dialogo);
    return resp == GTK_RESPONSE_YES;
}

static const char *leerEntrada(GtkWidget *entrada){
    return gtk_entry_get_text(GTK_ENTRY(entrada));
}

static GtkWidget *crearEntrada(const char *texto){
    GtkWidget *entrada = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entrada),MAX_LETRAS);
    gtk_entry_set_text(GTK_ENTRY(entrada),texto);
    gtk_entry_set_activates_default(GTK_ENTRY(entrada),TRUE);
    gtk_widget_set_hexpand(entrada,TRUE);
    return entrada;
}

static GtkWidget *crearCondicion(const char *primera, int elegida){
    GtkWidget *combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo),primera);
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo),"Nuevo");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo),"Usado");
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo),elegida);
    return combo;
}

static GtkWidget *crearBoton(GtkWidget *caja, const char *texto, GCallback funcion, int principal){
    GtkWidget *boton = gtk_button_new_with_label(texto);
    if (principal)
    {
        ponerClase(boton,"principal");
    }
    g_signal_connect(boton,"clicked",funcion,NULL);
    gtk_box_pack_start(GTK_BOX(caja),boton,FALSE,FALSE,0);
    return boton;
}

static GtkWidget *crearTabla(GtkWidget *caja, const char *titulos[], int n, int ancha){
    GType tipos[12];
    GtkWidget *tabla, *marco;
    GtkListStore *datos;
    GtkCellRenderer *celda;
    GtkTreeViewColumn *columna;
    tipos[0] = G_TYPE_INT;
    for (int i = 1; i < n; i++)
    {
        tipos[i] = G_TYPE_STRING;
    }
    datos = gtk_list_store_newv(n,tipos);
    tabla = gtk_tree_view_new_with_model(GTK_TREE_MODEL(datos));
    g_object_unref(datos);
    for (int i = 0; i < n; i++)
    {
        celda = gtk_cell_renderer_text_new();
        g_object_set(celda,"ypad",7,"xpad",8,NULL);
        columna = gtk_tree_view_column_new_with_attributes(titulos[i],celda,"text",i,NULL);
        gtk_tree_view_column_set_resizable(columna,TRUE);
        if (i == ancha)
        {
            gtk_tree_view_column_set_expand(columna,TRUE);
            g_object_set(celda,"ellipsize",PANGO_ELLIPSIZE_END,"width-chars",18,NULL);
        }
        gtk_tree_view_append_column(GTK_TREE_VIEW(tabla),columna);
    }
    gtk_tree_view_set_search_column(GTK_TREE_VIEW(tabla),ancha);
    gtk_tree_view_set_grid_lines(GTK_TREE_VIEW(tabla),GTK_TREE_VIEW_GRID_LINES_HORIZONTAL);
    marco = gtk_scrolled_window_new(NULL,NULL);
    gtk_scrolled_window_set_shadow_type(GTK_SCROLLED_WINDOW(marco),GTK_SHADOW_IN);
    gtk_container_add(GTK_CONTAINER(marco),tabla);
    gtk_box_pack_start(GTK_BOX(caja),marco,TRUE,TRUE,0);
    return tabla;
}

static GtkListStore *vaciarTabla(GtkWidget *tabla){
    GtkListStore *datos = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(tabla)));
    gtk_list_store_clear(datos);
    return datos;
}

static int leerSeleccion(GtkWidget *tabla){
    GtkTreeModel *datos;
    GtkTreeIter fila;
    int ID = 0;
    if (gtk_tree_selection_get_selected(gtk_tree_view_get_selection(GTK_TREE_VIEW(tabla)),&datos,&fila))
    {
        gtk_tree_model_get(datos,&fila,0,&ID,-1);
    }
    return ID;
}

static GtkWidget *crearPagina(const char *nombre, const char *titulo, const char *ayuda){
    GtkWidget *caja = gtk_box_new(GTK_ORIENTATION_VERTICAL,12);
    GtkWidget *texto = gtk_label_new(titulo);
    gtk_container_set_border_width(GTK_CONTAINER(caja),18);
    ponerClase(texto,"encabezado");
    gtk_widget_set_halign(texto,GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(caja),texto,FALSE,FALSE,0);
    texto = gtk_label_new(ayuda);
    ponerClase(texto,"ayuda");
    gtk_label_set_xalign(GTK_LABEL(texto),0);
    gtk_label_set_line_wrap(GTK_LABEL(texto),TRUE);
    gtk_box_pack_start(GTK_BOX(caja),texto,FALSE,FALSE,0);
    gtk_stack_add_titled(GTK_STACK(ui.paginas),caja,nombre,titulo);
    return caja;
}

static GtkWidget *crearFormulario(const char *titulo, const char *etiquetas[], GtkWidget *campos[], int n){
    GtkWidget *dialogo, *cuadro, *etiqueta, *boton;
    dialogo = gtk_dialog_new_with_buttons(titulo,GTK_WINDOW(ui.ventana),GTK_DIALOG_MODAL,
                                          "Cancelar",GTK_RESPONSE_CANCEL,NULL);
    boton = gtk_dialog_add_button(GTK_DIALOG(dialogo),"Guardar",GTK_RESPONSE_OK);
    ponerClase(boton,"principal");
    gtk_dialog_set_default_response(GTK_DIALOG(dialogo),GTK_RESPONSE_OK);
    gtk_window_set_default_size(GTK_WINDOW(dialogo),460,-1);
    cuadro = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(cuadro),10);
    gtk_grid_set_column_spacing(GTK_GRID(cuadro),12);
    gtk_container_set_border_width(GTK_CONTAINER(cuadro),16);
    for (int i = 0; i < n; i++)
    {
        etiqueta = gtk_label_new(etiquetas[i]);
        gtk_widget_set_halign(etiqueta,GTK_ALIGN_START);
        gtk_label_set_mnemonic_widget(GTK_LABEL(etiqueta),campos[i]);
        gtk_grid_attach(GTK_GRID(cuadro),etiqueta,0,i,1,1);
        gtk_grid_attach(GTK_GRID(cuadro),campos[i],1,i,1,1);
    }
    gtk_container_add(GTK_CONTAINER(gtk_dialog_get_content_area(GTK_DIALOG(dialogo))),cuadro);
    gtk_widget_show_all(dialogo);
    return dialogo;
}

static void formularioProducto(int ID){
    const char *etiquetas[] = {"Nombre *","Tipo *","Marca","Condicion","Precio de venta *","Cantidad *"};
    GtkWidget *campos[6], *dialogo;
    Producto producto;
    char texto[60];
    const char *error;
    int guardado;
    memset(&producto,0,sizeof(Producto));
    if (ID != 0 && !leerProductoID(&producto,ID))
    {
        mostrarMensaje(ui.ventana,GTK_MESSAGE_ERROR,"Error: no se pudo leer el producto");
        return;
    }
    campos[0] = crearEntrada(producto.nombre);
    campos[1] = crearEntrada(producto.tipo);
    campos[2] = crearEntrada(producto.marca);
    campos[3] = crearCondicion("No aplica",producto.condicion);
    g_snprintf(texto,sizeof(texto),"%.2f",producto.precio);
    campos[4] = crearEntrada(ID != 0 ? texto : "");
    g_snprintf(texto,sizeof(texto),"%d",producto.cantidad);
    campos[5] = crearEntrada(ID != 0 ? texto : "");
    gtk_entry_set_placeholder_text(GTK_ENTRY(campos[1]),"Ej: Ropa, Comida, Camioneta");
    gtk_entry_set_placeholder_text(GTK_ENTRY(campos[2]),"Opcional");
    dialogo = crearFormulario(ID != 0 ? "Editar producto" : "Nuevo producto",etiquetas,campos,6);
    while (gtk_dialog_run(GTK_DIALOG(dialogo)) == GTK_RESPONSE_OK)
    {
        error = NULL;
        leerCadena(producto.nombre,leerEntrada(campos[0]));
        leerCadena(producto.tipo,leerEntrada(campos[1]));
        leerCadena(producto.marca,leerEntrada(campos[2]));
        producto.condicion = gtk_combo_box_get_active(GTK_COMBO_BOX(campos[3]));
        if (strlen(producto.nombre) == 0 || strlen(producto.tipo) == 0)
        {
            error = "Error: el nombre y el tipo no pueden quedar vacios";
        }
        else if (!validarPrecio(leerEntrada(campos[4]),0.01,MAX_PRECIO,&producto.precio))
        {
            error = "Error: el precio debe ser un numero mayor a 0, por ejemplo 14000 o 2.50";
        }
        else if (!validarEnteroRango(leerEntrada(campos[5]),0,MAX_CANTIDAD,&producto.cantidad))
        {
            error = "Error: la cantidad debe ser un numero entero desde 0 hasta 100000";
        }
        if (error != NULL)
        {
            mostrarMensaje(dialogo,GTK_MESSAGE_ERROR,error);
            continue;
        }
        guardado = ID != 0 ? editarProducto(&producto) : crearProducto(&producto);
        if (guardado)
        {
            break;
        }
        mostrarMensaje(dialogo,GTK_MESSAGE_ERROR,"Error: no se pudo guardar en el archivo");
    }
    gtk_widget_destroy(dialogo);
    actualizarTodo();
}

static void formularioCliente(int ID){
    const char *etiquetas[] = {"Nombre *","Edad *","Telefono","Tipo que busca","Marca que prefiere",
                               "Condicion que prefiere","Presupuesto"};
    GtkWidget *campos[7], *dialogo;
    Cliente cliente;
    char texto[60];
    const char *error;
    int guardado;
    memset(&cliente,0,sizeof(Cliente));
    if (ID != 0 && !leerClienteID(&cliente,ID))
    {
        mostrarMensaje(ui.ventana,GTK_MESSAGE_ERROR,"Error: no se pudo leer el cliente");
        return;
    }
    campos[0] = crearEntrada(cliente.nombre);
    g_snprintf(texto,sizeof(texto),"%d",cliente.edad);
    campos[1] = crearEntrada(ID != 0 ? texto : "");
    campos[2] = crearEntrada(cliente.telefono);
    campos[3] = crearEntrada(cliente.tipo);
    campos[4] = crearEntrada(cliente.marca);
    campos[5] = crearCondicion("Cualquiera",cliente.condicion);
    g_snprintf(texto,sizeof(texto),"%.2f",cliente.presupuesto);
    campos[6] = crearEntrada(cliente.presupuesto > 0 ? texto : "");
    gtk_entry_set_placeholder_text(GTK_ENTRY(campos[2]),"Opcional");
    gtk_entry_set_placeholder_text(GTK_ENTRY(campos[3]),"Vacio = cualquiera");
    gtk_entry_set_placeholder_text(GTK_ENTRY(campos[4]),"Vacio = cualquiera");
    gtk_entry_set_placeholder_text(GTK_ENTRY(campos[6]),"Vacio = sin limite");
    dialogo = crearFormulario(ID != 0 ? "Editar cliente" : "Nuevo cliente",etiquetas,campos,7);
    while (gtk_dialog_run(GTK_DIALOG(dialogo)) == GTK_RESPONSE_OK)
    {
        error = NULL;
        leerCadena(cliente.nombre,leerEntrada(campos[0]));
        leerCadena(cliente.telefono,leerEntrada(campos[2]));
        leerCadena(cliente.tipo,leerEntrada(campos[3]));
        leerCadena(cliente.marca,leerEntrada(campos[4]));
        cliente.condicion = gtk_combo_box_get_active(GTK_COMBO_BOX(campos[5]));
        cliente.presupuesto = 0;
        if (strlen(cliente.nombre) == 0)
        {
            error = "Error: el nombre no puede quedar vacio";
        }
        else if (!validarEnteroRango(leerEntrada(campos[1]),1,120,&cliente.edad))
        {
            error = "Error: la edad debe ser un numero entero desde 1 hasta 120";
        }
        else if (strlen(leerEntrada(campos[6])) > 0
                 && !validarPrecio(leerEntrada(campos[6]),0.01,MAX_PRECIO,&cliente.presupuesto))
        {
            error = "Error: el presupuesto debe ser un numero mayor a 0 o quedar vacio";
        }
        if (error != NULL)
        {
            mostrarMensaje(dialogo,GTK_MESSAGE_ERROR,error);
            continue;
        }
        guardado = ID != 0 ? editarCliente(&cliente) : crearCliente(&cliente);
        if (guardado)
        {
            break;
        }
        mostrarMensaje(dialogo,GTK_MESSAGE_ERROR,"Error: no se pudo guardar en el archivo");
    }
    gtk_widget_destroy(dialogo);
    actualizarTodo();
}

static void formularioCompra(int ID){
    const char *etiquetas[] = {"Cantidad que ingresa *","Costo por unidad *","Proveedor *"};
    GtkWidget *campos[3], *dialogo;
    Producto producto;
    char titulo[TAM_TEXTO + 30], proveedor[TAM_TEXTO];
    const char *error;
    int cantidad;
    double costo;
    if (!leerProductoID(&producto,ID))
    {
        mostrarMensaje(ui.ventana,GTK_MESSAGE_ERROR,"Error: no se pudo leer el producto");
        return;
    }
    for (int i = 0; i < 3; i++)
    {
        campos[i] = crearEntrada("");
    }
    g_snprintf(titulo,sizeof(titulo),"Registrar compra: %s",producto.nombre);
    dialogo = crearFormulario(titulo,etiquetas,campos,3);
    while (gtk_dialog_run(GTK_DIALOG(dialogo)) == GTK_RESPONSE_OK)
    {
        error = NULL;
        leerCadena(proveedor,leerEntrada(campos[2]));
        if (!validarEnteroRango(leerEntrada(campos[0]),1,MAX_CANTIDAD - producto.cantidad,&cantidad))
        {
            error = "Error: la cantidad debe ser un numero entero mayor a 0 (maximo 100000 en total)";
        }
        else if (!validarPrecio(leerEntrada(campos[1]),0.01,MAX_PRECIO,&costo))
        {
            error = "Error: el costo debe ser un numero mayor a 0, por ejemplo 14000 o 2.50";
        }
        else if (strlen(proveedor) == 0)
        {
            error = "Error: el proveedor no puede quedar vacio";
        }
        if (error != NULL)
        {
            mostrarMensaje(dialogo,GTK_MESSAGE_ERROR,error);
            continue;
        }
        if (registrarCompra(ID,cantidad,costo,proveedor))
        {
            break;
        }
        mostrarMensaje(dialogo,GTK_MESSAGE_ERROR,"Error: no se pudo guardar la compra");
    }
    gtk_widget_destroy(dialogo);
    actualizarTodo();
}

static int pedirSeleccion(GtkWidget *tabla, const char *mensaje){
    int ID = leerSeleccion(tabla);
    if (ID == 0)
    {
        mostrarMensaje(ui.ventana,GTK_MESSAGE_INFO,mensaje);
    }
    return ID;
}

static void clicNuevoProducto(void){
    formularioProducto(0);
}

static void clicEditarProducto(void){
    int ID = pedirSeleccion(ui.tablaProductos,"Primero seleccione un producto de la tabla");
    if (ID != 0)
    {
        formularioProducto(ID);
    }
}

static void clicCompra(void){
    int ID = pedirSeleccion(ui.tablaProductos,"Primero seleccione un producto de la tabla");
    if (ID != 0)
    {
        formularioCompra(ID);
    }
}

static void clicEliminarProducto(void){
    int ID = pedirSeleccion(ui.tablaProductos,"Primero seleccione un producto de la tabla");
    if (ID == 0 || !confirmar("Esta seguro de eliminar el producto?\nSus ventas y compras se mantienen en el historial."))
    {
        return;
    }
    if (!eliminarProducto(ID))
    {
        mostrarMensaje(ui.ventana,GTK_MESSAGE_ERROR,"Error: no se pudo eliminar el producto");
    }
    actualizarTodo();
}

static void clicNuevoCliente(void){
    formularioCliente(0);
}

static void clicEditarCliente(void){
    int ID = pedirSeleccion(ui.tablaClientes,"Primero seleccione un cliente de la tabla");
    if (ID != 0)
    {
        formularioCliente(ID);
    }
}

static void clicEliminarCliente(void){
    int ID = pedirSeleccion(ui.tablaClientes,"Primero seleccione un cliente de la tabla");
    if (ID == 0 || !confirmar("Esta seguro de eliminar el cliente?\nSus ventas se mantienen en el historial."))
    {
        return;
    }
    if (!eliminarCliente(ID))
    {
        mostrarMensaje(ui.ventana,GTK_MESSAGE_ERROR,"Error: no se pudo eliminar el cliente");
    }
    actualizarTodo();
}

static int leerClienteElegido(void){
    const char *ID = gtk_combo_box_get_active_id(GTK_COMBO_BOX(ui.cliente));
    return ID != NULL ? atoi(ID) : 0;
}

static void cambioCliente(void){
    Cliente cliente;
    char texto[60];
    if (!leerClienteID(&cliente,leerClienteElegido()))
    {
        return;
    }
    gtk_entry_set_text(GTK_ENTRY(ui.tipo),cliente.tipo);
    gtk_entry_set_text(GTK_ENTRY(ui.marca),cliente.marca);
    gtk_combo_box_set_active(GTK_COMBO_BOX(ui.condicion),cliente.condicion);
    g_snprintf(texto,sizeof(texto),"%.2f",cliente.presupuesto);
    gtk_entry_set_text(GTK_ENTRY(ui.precioMax),cliente.presupuesto > 0 ? texto : "");
    actualizarVender();
}

static void clicVenderCliente(void){
    char texto[20];
    int ID = pedirSeleccion(ui.tablaClientes,"Primero seleccione un cliente de la tabla");
    if (ID == 0)
    {
        return;
    }
    g_snprintf(texto,sizeof(texto),"%d",ID);
    gtk_combo_box_set_active_id(GTK_COMBO_BOX(ui.cliente),texto);
    cambioCliente();
    gtk_stack_set_visible_child_name(GTK_STACK(ui.paginas),"vender");
}

static void clicLimpiar(void){
    gtk_entry_set_text(GTK_ENTRY(ui.tipo),"");
    gtk_entry_set_text(GTK_ENTRY(ui.marca),"");
    gtk_entry_set_text(GTK_ENTRY(ui.precioMax),"");
    gtk_combo_box_set_active(GTK_COMBO_BOX(ui.condicion),0);
    actualizarVender();
}

static void clicVender(void){
    Producto producto;
    Cliente cliente;
    char vendedor[TAM_TEXTO], mensaje[TAM_TEXTO * 3];
    int cantidad, ID, idCliente = leerClienteElegido();
    double total;
    if (!leerClienteID(&cliente,idCliente))
    {
        mostrarMensaje(ui.ventana,GTK_MESSAGE_INFO,"Primero elija un cliente");
        return;
    }
    ID = pedirSeleccion(ui.tablaVender,"Primero seleccione un producto de la tabla");
    if (ID == 0 || !leerProductoID(&producto,ID))
    {
        return;
    }
    if (!validarEnteroRango(leerEntrada(ui.cantidad),1,producto.cantidad,&cantidad))
    {
        g_snprintf(mensaje,sizeof(mensaje),"Error: la cantidad debe ser un numero entero desde 1 hasta %d",producto.cantidad);
        mostrarMensaje(ui.ventana,GTK_MESSAGE_ERROR,mensaje);
        return;
    }
    leerCadena(vendedor,leerEntrada(ui.vendedor));
    if (strlen(vendedor) == 0)
    {
        mostrarMensaje(ui.ventana,GTK_MESSAGE_ERROR,"Error: el vendedor no puede quedar vacio");
        return;
    }
    total = producto.precio * cantidad;
    g_snprintf(mensaje,sizeof(mensaje),"Vender %d x %s a %s\nTotal: $%.2f%s\n\nDesea registrar la venta?",
               cantidad,producto.nombre,cliente.nombre,total,
               cliente.presupuesto > 0 && total > cliente.presupuesto + 0.001 ? "\nAtencion: supera el presupuesto del cliente" : "");
    if (!confirmar(mensaje))
    {
        return;
    }
    if (!registrarVenta(ID,idCliente,cantidad,vendedor))
    {
        mostrarMensaje(ui.ventana,GTK_MESSAGE_ERROR,"Error: no se pudo guardar la venta");
        return;
    }
    gtk_entry_set_text(GTK_ENTRY(ui.cantidad),"1");
    actualizarTodo();
    mostrarMensaje(ui.ventana,GTK_MESSAGE_INFO,"Venta registrada");
}

static void ponerNombreNegocio(void){
    Negocio negocio;
    if (!leerNegocio(&negocio))
    {
        leerCadena(negocio.nombre,"Mi emprendimiento");
    }
    gtk_label_set_text(GTK_LABEL(ui.titulo),negocio.nombre);
    gtk_window_set_title(GTK_WINDOW(ui.ventana),negocio.nombre);
    gtk_entry_set_text(GTK_ENTRY(ui.nombreNegocio),negocio.nombre);
}

static void clicGuardarNegocio(void){
    Negocio negocio;
    leerCadena(negocio.nombre,leerEntrada(ui.nombreNegocio));
    if (strlen(negocio.nombre) == 0)
    {
        mostrarMensaje(ui.ventana,GTK_MESSAGE_ERROR,"Error: el nombre no puede quedar vacio");
        return;
    }
    if (!guardarNegocio(&negocio))
    {
        mostrarMensaje(ui.ventana,GTK_MESSAGE_ERROR,"Error: no se pudo guardar en el archivo");
        return;
    }
    ponerNombreNegocio();
}

static void agregarFilaProducto(GtkListStore *datos, Producto *producto){
    GtkTreeIter fila;
    char precio[40], cantidad[20];
    g_snprintf(precio,sizeof(precio),"$%.2f",producto->precio);
    g_snprintf(cantidad,sizeof(cantidad),"%d",producto->cantidad);
    gtk_list_store_append(datos,&fila);
    gtk_list_store_set(datos,&fila,0,producto->ID,
                                   1,producto->nombre,
                                   2,producto->tipo,
                                   3,producto->marca,
                                   4,nombreCondicion(producto->condicion),
                                   5,precio,
                                   6,cantidad,-1);
}

static int actualizarProductos(int *agotados){
    int contP, activos = 0;
    Producto *productos = leerTodosLosProductos(&contP);
    GtkListStore *datos = vaciarTabla(ui.tablaProductos);
    *agotados = 0;
    for (int i = 0; i < contP; i++)
    {
        if ((productos + i)->activo)
        {
            agregarFilaProducto(datos,productos + i);
            activos++;
            if ((productos + i)->cantidad == 0)
            {
                (*agotados)++;
            }
        }
    }
    free(productos);
    return activos;
}

static int actualizarClientes(void){
    int contC, activos = 0;
    char elegido[20], ID[20], nombre[TAM_TEXTO + 30], edad[20], presupuesto[40];
    Cliente *clientes = leerTodosLosClientes(&contC);
    Cliente *c;
    GtkTreeIter fila;
    GtkListStore *datos = vaciarTabla(ui.tablaClientes);
    g_snprintf(elegido,sizeof(elegido),"%d",leerClienteElegido());
    g_signal_handlers_block_by_func(ui.cliente,(gpointer)cambioCliente,NULL);
    gtk_combo_box_text_remove_all(GTK_COMBO_BOX_TEXT(ui.cliente));
    for (int i = 0; i < contC; i++)
    {
        c = (clientes + i);
        if (!c->activo)
        {
            continue;
        }
        activos++;
        g_snprintf(ID,sizeof(ID),"%d",c->ID);
        g_snprintf(nombre,sizeof(nombre),"%d - %s",c->ID,c->nombre);
        gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(ui.cliente),ID,nombre);
        g_snprintf(edad,sizeof(edad),"%d",c->edad);
        g_snprintf(presupuesto,sizeof(presupuesto),"$%.2f",c->presupuesto);
        gtk_list_store_append(datos,&fila);
        gtk_list_store_set(datos,&fila,0,c->ID,
                                       1,c->nombre,
                                       2,edad,
                                       3,c->telefono,
                                       4,strlen(c->tipo) > 0 ? c->tipo : "Cualquiera",
                                       5,strlen(c->marca) > 0 ? c->marca : "Cualquiera",
                                       6,c->condicion != 0 ? nombreCondicion(c->condicion) : "Cualquiera",
                                       7,c->presupuesto > 0 ? presupuesto : "Sin limite",-1);
    }
    gtk_combo_box_set_active_id(GTK_COMBO_BOX(ui.cliente),elegido);
    g_signal_handlers_unblock_by_func(ui.cliente,(gpointer)cambioCliente,NULL);
    free(clientes);
    return activos;
}

static void actualizarVender(void){
    Filtro filtro;
    Producto *productos;
    char mensaje[100];
    int contP;
    GtkListStore *datos = vaciarTabla(ui.tablaVender);
    leerCadena(filtro.tipo,leerEntrada(ui.tipo));
    leerCadena(filtro.marca,leerEntrada(ui.marca));
    filtro.condicion = gtk_combo_box_get_active(GTK_COMBO_BOX(ui.condicion));
    filtro.precioMax = 0;
    if (strlen(leerEntrada(ui.precioMax)) > 0
        && !validarPrecio(leerEntrada(ui.precioMax),0.01,MAX_PRECIO,&filtro.precioMax))
    {
        gtk_label_set_text(GTK_LABEL(ui.aviso),"Error: el precio maximo debe ser un numero mayor a 0");
        return;
    }
    productos = buscarProductos(&filtro,&contP);
    for (int i = 0; i < contP; i++)
    {
        agregarFilaProducto(datos,productos + i);
    }
    free(productos);
    if (contP == 0)
    {
        gtk_label_set_text(GTK_LABEL(ui.aviso),"No hay productos disponibles con esos datos. Pruebe quitando la marca o subiendo el precio.");
        return;
    }
    g_snprintf(mensaje,sizeof(mensaje),"Productos disponibles: %d (del mas barato al mas caro)",contP);
    gtk_label_set_text(GTK_LABEL(ui.aviso),mensaje);
}

static void actualizarHistorial(int *ventas, double *vendido, double *comprado){
    int contM;
    char cantidad[20], precio[40], total[40];
    Movimiento *movimientos = leerTodosLosMovimientos(&contM);
    Movimiento *m;
    Producto producto;
    Cliente cliente;
    GtkTreeIter fila;
    GtkListStore *datos = vaciarTabla(ui.tablaHistorial);
    *ventas = 0;
    *vendido = 0;
    *comprado = 0;
    for (int i = contM - 1; i >= 0; i--)
    {
        m = (movimientos + i);
        if (!leerProductoID(&producto,m->idProducto))
        {
            leerCadena(producto.nombre,"-");
        }
        if (!leerClienteID(&cliente,m->idCliente))
        {
            leerCadena(cliente.nombre,"-");
        }
        if (m->clase == MOV_VENTA)
        {
            (*ventas)++;
            *vendido = *vendido + m->total;
        }
        else
        {
            *comprado = *comprado + m->total;
        }
        g_snprintf(cantidad,sizeof(cantidad),"%d",m->cantidad);
        g_snprintf(precio,sizeof(precio),"$%.2f",m->precio);
        g_snprintf(total,sizeof(total),"$%.2f",m->total);
        gtk_list_store_append(datos,&fila);
        gtk_list_store_set(datos,&fila,0,m->ID,
                                       1,m->fecha,
                                       2,m->clase == MOV_VENTA ? "Venta" : "Compra",
                                       3,producto.nombre,
                                       4,cantidad,
                                       5,precio,
                                       6,total,
                                       7,cliente.nombre,
                                       8,m->persona,-1);
    }
    free(movimientos);
}

static void actualizarTodo(void){
    int productos, agotados, clientes, ventas;
    double vendido, comprado;
    char texto[60];
    productos = actualizarProductos(&agotados);
    clientes = actualizarClientes();
    actualizarVender();
    actualizarHistorial(&ventas,&vendido,&comprado);
    g_snprintf(texto,sizeof(texto),"%d",productos);
    gtk_label_set_text(GTK_LABEL(ui.resumen[0]),texto);
    g_snprintf(texto,sizeof(texto),"%d",agotados);
    gtk_label_set_text(GTK_LABEL(ui.resumen[1]),texto);
    g_snprintf(texto,sizeof(texto),"%d",clientes);
    gtk_label_set_text(GTK_LABEL(ui.resumen[2]),texto);
    g_snprintf(texto,sizeof(texto),"%d",ventas);
    gtk_label_set_text(GTK_LABEL(ui.resumen[3]),texto);
    g_snprintf(texto,sizeof(texto),"$%.2f",vendido);
    gtk_label_set_text(GTK_LABEL(ui.resumen[4]),texto);
    g_snprintf(texto,sizeof(texto),"$%.2f",comprado);
    gtk_label_set_text(GTK_LABEL(ui.resumen[5]),texto);
}

static void paginaInicio(void){
    const char *titulos[] = {"Productos","Productos agotados","Clientes","Ventas realizadas","Total vendido","Total comprado"};
    GtkWidget *caja = crearPagina("inicio","Inicio","Resumen del negocio.");
    GtkWidget *cuadro = gtk_grid_new(), *tarjeta, *texto, *linea;
    gtk_grid_set_row_spacing(GTK_GRID(cuadro),12);
    gtk_grid_set_column_spacing(GTK_GRID(cuadro),12);
    gtk_grid_set_column_homogeneous(GTK_GRID(cuadro),TRUE);
    for (int i = 0; i < 6; i++)
    {
        tarjeta = gtk_box_new(GTK_ORIENTATION_VERTICAL,6);
        ponerClase(tarjeta,"tarjeta");
        gtk_widget_set_hexpand(tarjeta,TRUE);
        texto = gtk_label_new(titulos[i]);
        gtk_label_set_xalign(GTK_LABEL(texto),0);
        gtk_box_pack_start(GTK_BOX(tarjeta),texto,FALSE,FALSE,0);
        ui.resumen[i] = gtk_label_new("0");
        gtk_label_set_xalign(GTK_LABEL(ui.resumen[i]),0);
        ponerClase(ui.resumen[i],"numero");
        gtk_box_pack_start(GTK_BOX(tarjeta),ui.resumen[i],FALSE,FALSE,0);
        gtk_grid_attach(GTK_GRID(cuadro),tarjeta,i % 3,i / 3,1,1);
    }
    gtk_box_pack_start(GTK_BOX(caja),cuadro,FALSE,FALSE,0);
    linea = gtk_box_new(GTK_ORIENTATION_HORIZONTAL,8);
    gtk_box_pack_start(GTK_BOX(linea),gtk_label_new("Nombre del negocio"),FALSE,FALSE,0);
    ui.nombreNegocio = crearEntrada("");
    gtk_box_pack_start(GTK_BOX(linea),ui.nombreNegocio,TRUE,TRUE,0);
    crearBoton(linea,"Guardar nombre",G_CALLBACK(clicGuardarNegocio),0);
    gtk_box_pack_start(GTK_BOX(caja),linea,FALSE,FALSE,8);
}

static void paginaProductos(void){
    const char *titulos[] = {"ID","Nombre","Tipo","Marca","Condicion","Precio","Cantidad"};
    GtkWidget *caja = crearPagina("productos","Productos","Todo lo que vende el negocio y cuanto queda de cada cosa.");
    GtkWidget *linea = gtk_box_new(GTK_ORIENTATION_HORIZONTAL,8);
    crearBoton(linea,"Nuevo producto",G_CALLBACK(clicNuevoProducto),1);
    crearBoton(linea,"Editar",G_CALLBACK(clicEditarProducto),0);
    crearBoton(linea,"Registrar compra",G_CALLBACK(clicCompra),0);
    crearBoton(linea,"Eliminar",G_CALLBACK(clicEliminarProducto),0);
    gtk_box_pack_start(GTK_BOX(caja),linea,FALSE,FALSE,0);
    ui.tablaProductos = crearTabla(caja,titulos,7,1);
}

static void paginaClientes(void){
    const char *titulos[] = {"ID","Nombre","Edad","Telefono","Busca","Marca","Condicion","Presupuesto"};
    GtkWidget *caja = crearPagina("clientes","Clientes","Las personas que compran, lo que buscan y cuanto pueden pagar.");
    GtkWidget *linea = gtk_box_new(GTK_ORIENTATION_HORIZONTAL,8);
    crearBoton(linea,"Nuevo cliente",G_CALLBACK(clicNuevoCliente),1);
    crearBoton(linea,"Editar",G_CALLBACK(clicEditarCliente),0);
    crearBoton(linea,"Buscar productos para el cliente",G_CALLBACK(clicVenderCliente),0);
    crearBoton(linea,"Eliminar",G_CALLBACK(clicEliminarCliente),0);
    gtk_box_pack_start(GTK_BOX(caja),linea,FALSE,FALSE,0);
    ui.tablaClientes = crearTabla(caja,titulos,8,1);
}

static void agregarCampo(GtkWidget *cuadro, const char *texto, GtkWidget *campo, int columna, int fila){
    GtkWidget *etiqueta = gtk_label_new(texto);
    gtk_widget_set_halign(etiqueta,GTK_ALIGN_START);
    gtk_widget_set_hexpand(campo,TRUE);
    gtk_label_set_mnemonic_widget(GTK_LABEL(etiqueta),campo);
    gtk_grid_attach(GTK_GRID(cuadro),etiqueta,columna,fila,1,1);
    gtk_grid_attach(GTK_GRID(cuadro),campo,columna,fila + 1,1,1);
}

static void paginaVender(void){
    const char *titulos[] = {"ID","Nombre","Tipo","Marca","Condicion","Precio","Cantidad"};
    GtkWidget *caja = crearPagina("vender","Buscar y vender","Elija un cliente para usar sus gustos y presupuesto, o cambie los datos y presione Buscar.");
    GtkWidget *cuadro = gtk_grid_new(), *linea;
    gtk_grid_set_row_spacing(GTK_GRID(cuadro),4);
    gtk_grid_set_column_spacing(GTK_GRID(cuadro),10);
    ui.cliente = gtk_combo_box_text_new();
    ui.tipo = crearEntrada("");
    ui.marca = crearEntrada("");
    ui.condicion = crearCondicion("Cualquiera",0);
    ui.precioMax = crearEntrada("");
    gtk_entry_set_width_chars(GTK_ENTRY(ui.tipo),10);
    gtk_entry_set_width_chars(GTK_ENTRY(ui.marca),10);
    gtk_entry_set_width_chars(GTK_ENTRY(ui.precioMax),10);
    g_signal_connect(ui.cliente,"changed",G_CALLBACK(cambioCliente),NULL);
    g_signal_connect(ui.tipo,"activate",G_CALLBACK(actualizarVender),NULL);
    g_signal_connect(ui.marca,"activate",G_CALLBACK(actualizarVender),NULL);
    g_signal_connect(ui.precioMax,"activate",G_CALLBACK(actualizarVender),NULL);
    agregarCampo(cuadro,"Cliente",ui.cliente,0,0);
    agregarCampo(cuadro,"Tipo",ui.tipo,1,0);
    agregarCampo(cuadro,"Marca",ui.marca,2,0);
    agregarCampo(cuadro,"Condicion",ui.condicion,3,0);
    agregarCampo(cuadro,"Precio maximo",ui.precioMax,4,0);
    gtk_box_pack_start(GTK_BOX(caja),cuadro,FALSE,FALSE,0);
    linea = gtk_box_new(GTK_ORIENTATION_HORIZONTAL,8);
    crearBoton(linea,"Buscar",G_CALLBACK(actualizarVender),0);
    crearBoton(linea,"Limpiar",G_CALLBACK(clicLimpiar),0);
    ui.aviso = gtk_label_new("");
    ponerClase(ui.aviso,"ayuda");
    gtk_label_set_line_wrap(GTK_LABEL(ui.aviso),TRUE);
    gtk_box_pack_start(GTK_BOX(linea),ui.aviso,FALSE,FALSE,4);
    gtk_box_pack_start(GTK_BOX(caja),linea,FALSE,FALSE,0);
    ui.tablaVender = crearTabla(caja,titulos,7,1);
    linea = gtk_box_new(GTK_ORIENTATION_HORIZONTAL,8);
    gtk_box_pack_start(GTK_BOX(linea),gtk_label_new("Cantidad"),FALSE,FALSE,0);
    ui.cantidad = crearEntrada("1");
    gtk_entry_set_width_chars(GTK_ENTRY(ui.cantidad),6);
    gtk_widget_set_hexpand(ui.cantidad,FALSE);
    gtk_box_pack_start(GTK_BOX(linea),ui.cantidad,FALSE,FALSE,0);
    gtk_box_pack_start(GTK_BOX(linea),gtk_label_new("Vendedor"),FALSE,FALSE,0);
    ui.vendedor = crearEntrada("");
    gtk_box_pack_start(GTK_BOX(linea),ui.vendedor,TRUE,TRUE,0);
    crearBoton(linea,"Registrar venta",G_CALLBACK(clicVender),1);
    gtk_box_pack_start(GTK_BOX(caja),linea,FALSE,FALSE,0);
}

static void paginaHistorial(void){
    const char *titulos[] = {"ID","Fecha","Movimiento","Producto","Cantidad","Precio","Total","Cliente","Vendedor o proveedor"};
    GtkWidget *caja = crearPagina("historial","Historial","Todas las ventas y compras, primero las mas recientes.");
    ui.tablaHistorial = crearTabla(caja,titulos,9,3);
}

static void aplicarEstilo(void){
    GtkCssProvider *css = gtk_css_provider_new();
    gtk_css_provider_load_from_data(css,ESTILO,-1,NULL);
    gtk_style_context_add_provider_for_screen(gdk_screen_get_default(),GTK_STYLE_PROVIDER(css),
                                              GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(css);
}

void iniciarInterfaz(int *argc, char ***argv){
    GtkWidget *caja, *barra, *cuerpo, *menu;
    gtk_disable_setlocale();
    gtk_init(argc,argv);
    aplicarEstilo();
    ui.ventana = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(ui.ventana),1080,640);
    g_signal_connect(ui.ventana,"destroy",G_CALLBACK(gtk_main_quit),NULL);
    caja = gtk_box_new(GTK_ORIENTATION_VERTICAL,0);
    barra = gtk_box_new(GTK_ORIENTATION_HORIZONTAL,0);
    ponerClase(barra,"barra");
    ui.titulo = gtk_label_new("");
    gtk_box_pack_start(GTK_BOX(barra),ui.titulo,FALSE,FALSE,0);
    gtk_box_pack_start(GTK_BOX(caja),barra,FALSE,FALSE,0);
    cuerpo = gtk_box_new(GTK_ORIENTATION_HORIZONTAL,0);
    ui.paginas = gtk_stack_new();
    menu = gtk_stack_sidebar_new();
    gtk_widget_set_size_request(menu,170,-1);
    gtk_stack_sidebar_set_stack(GTK_STACK_SIDEBAR(menu),GTK_STACK(ui.paginas));
    gtk_box_pack_start(GTK_BOX(cuerpo),menu,FALSE,FALSE,0);
    gtk_box_pack_start(GTK_BOX(cuerpo),ui.paginas,TRUE,TRUE,0);
    gtk_box_pack_start(GTK_BOX(caja),cuerpo,TRUE,TRUE,0);
    gtk_container_add(GTK_CONTAINER(ui.ventana),caja);
    paginaInicio();
    paginaProductos();
    paginaClientes();
    paginaVender();
    paginaHistorial();
    ponerNombreNegocio();
    actualizarTodo();
    gtk_widget_show_all(ui.ventana);
    gtk_main();
}
