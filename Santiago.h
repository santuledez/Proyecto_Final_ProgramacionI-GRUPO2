/* ============================================================================
   SIGO-BK - Santiago.h
   Integrante 1: Santiago Ledezma Zumaran
   Productos (Productos.bin), Combos (Combos.bin) y reportes de mas vendidos.
   ============================================================================ */

#ifndef SANTIAGO_H
#define SANTIAGO_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

#include "Estructuras.h" // *** ARCHIVO NUEVO: structs compartidos y nombres de archivos ***
#include "Utilidades.h"  // *** ARCHIVO NUEVO: lectura de datos, pausa y limpieza de pantalla ***

using namespace std;

/* ======================= LECTURA Y BUSQUEDA ============================== */

// Carga TODOS los productos (incluidos los eliminados) en un vector
vector<PRODUCTO> CargarProductos(string NombreArchivo)
{
    vector<PRODUCTO> lista;
    PRODUCTO producto;
    ifstream archivo(NombreArchivo, ios::binary);
    // Si el archivo aun no existe, read falla y el vector queda vacio
    while (archivo.read((char *)&producto, sizeof(PRODUCTO)))
    {
        lista.push_back(producto);
    }
    return lista;
}

// Carga todos los combos en un vector
vector<COMBO> CargarCombos(string NombreArchivo)
{
    vector<COMBO> lista;
    COMBO combo;
    ifstream archivo(NombreArchivo, ios::binary);
    while (archivo.read((char *)&combo, sizeof(COMBO)))
    {
        lista.push_back(combo);
    }
    return lista;
}

// Busca un producto ACTIVO por codigo. Si se pasa un puntero, copia alli los datos
bool BuscarProductoPorCodigo(string NombreArchivoProductos, unsigned int codigoBuscado, PRODUCTO *productoEncontrado = NULL)
{
    vector<PRODUCTO> lista = CargarProductos(NombreArchivoProductos);
    for (int i = 0; i < lista.size(); i++)
    {
        if (lista[i].CodigoProducto == codigoBuscado && !lista[i].Estado)
        {
            if (productoEncontrado != NULL)
            {
                *productoEncontrado = lista[i];
            }
            return true;
        }
    }
    return false;
}

// Busca un combo ACTIVO por codigo
bool BuscarComboPorCodigo(string NombreArchivo, unsigned int codigoBuscado, COMBO *comboEncontrado = NULL)
{
    vector<COMBO> lista = CargarCombos(NombreArchivo);
    for (int i = 0; i < lista.size(); i++)
    {
        if (lista[i].CodigoCombo == codigoBuscado && !lista[i].Estado)
        {
            if (comboEncontrado != NULL)
            {
                *comboEncontrado = lista[i];
            }
            return true;
        }
    }
    return false;
}

// true si el codigo de producto ya se uso (incluye eliminados, para no mezclar historiales)
bool ValidarCodigo(string NombreArchivo, unsigned int codigoBuscado)
{
    vector<PRODUCTO> lista = CargarProductos(NombreArchivo);
    for (int i = 0; i < lista.size(); i++)
    {
        if (lista[i].CodigoProducto == codigoBuscado)
            return true;
    }
    return false;
}

// true si el codigo de combo ya se uso
bool ValidarCodigoCombo(string NombreArchivo, unsigned int codigoBuscado)
{
    vector<COMBO> lista = CargarCombos(NombreArchivo);
    for (int i = 0; i < lista.size(); i++)
    {
        if (lista[i].CodigoCombo == codigoBuscado)
            return true;
    }
    return false;
}

// Cantidad de productos que no estan eliminados
int ContarProductosActivos(string NombreArchivo)
{
    vector<PRODUCTO> lista = CargarProductos(NombreArchivo);
    int activos = 0;
    for (int i = 0; i < lista.size(); i++)
    {
        if (!lista[i].Estado)
            activos++;
    }
    return activos;
}

/* ======================= VALIDACIONES Y ESCRITURA ======================== */

// Entero mayor o igual a cero (para cantidades de stock)
int ValidarCantidad(string mensaje)
{
    return leerEntero(mensaje, 0, 100000);
}

// La disponibilidad depende del inventario y del borrado logico
void ActualizarDisponibilidad(PRODUCTO &producto)
{
    producto.Disponibilidad = (producto.CantidadDisponible > 0 && !producto.Estado);
}

// Misma regla para combos (sobrecarga: mismo nombre, otro tipo de dato)
void ActualizarDisponibilidad(COMBO &combo)
{
    combo.Disponibilidad = (combo.CantidadDisponible > 0 && !combo.Estado);
}

// Sobrescribe en el archivo el registro que tiene el mismo codigo
bool ActualizarRegistroProducto(string NombreArchivo, PRODUCTO &producto)
{
    fstream archivo(NombreArchivo, ios::in | ios::out | ios::binary);
    PRODUCTO actual;
    while (archivo.read((char *)&actual, sizeof(PRODUCTO)))
    {
        if (actual.CodigoProducto == producto.CodigoProducto)
        {
            // Retrocede un registro para escribir encima del que se acaba de leer
            archivo.seekp(-static_cast<streamoff>(sizeof(PRODUCTO)), ios::cur);
            archivo.write((char *)&producto, sizeof(PRODUCTO));
            return archivo.good();
        }
    }
    return false;
}

// Igual que la anterior, pero sobre el archivo de combos
bool ActualizarRegistroCombo(string NombreArchivo, COMBO &combo)
{
    fstream archivo(NombreArchivo, ios::in | ios::out | ios::binary);
    COMBO actual;
    while (archivo.read((char *)&actual, sizeof(COMBO)))
    {
        if (actual.CodigoCombo == combo.CodigoCombo)
        {
            archivo.seekp(-static_cast<streamoff>(sizeof(COMBO)), ios::cur);
            archivo.write((char *)&combo, sizeof(COMBO));
            return archivo.good();
        }
    }
    return false;
}

/* ======================= MOSTRAR PRODUCTOS =============================== */

// Convierte el numero de categoria en texto para mostrarlo
string NombreCategoria(int categoria)
{
    switch (categoria)
    {
    case 1:
        return "Hamburguesa";
    case 2:
        return "Bebida";
    case 3:
        return "Papas";
    case 4:
        return "Postre";
    case 5:
        return "Ensalada";
    default:
        return "Otro";
    }
}

// Convierte el numero de tamano en texto para mostrarlo
string NombreTamano(int tamano)
{
    switch (tamano)
    {
    case 1:
        return "Pequeno";
    case 2:
        return "Mediano";
    case 3:
        return "Grande";
    default:
        return "-";
    }
}

// Tabla con los productos activos
void MostrarTablaProductos(vector<PRODUCTO> &lista)
{
    cout << left << setw(7) << "COD" << setw(24) << "NOMBRE" << setw(13) << "CATEGORIA"
         << setw(9) << "TAMANO" << right << setw(9) << "PRECIO" << setw(7) << "STOCK"
         << setw(7) << "VEND." << "  ESTADO" << endl;
    cout << string(90, '-') << endl;

    for (int i = 0; i < lista.size(); i++)
    {
        PRODUCTO &p = lista[i];
        if (p.Estado)
            continue; // Los eliminados no se muestran

        cout << left << setw(7) << p.CodigoProducto
             << setw(24) << string(p.NombreProducto).substr(0, 23)
             << setw(13) << NombreCategoria(p.Categoria)
             << setw(9) << NombreTamano(p.Tamano)
             << right << setw(9) << fixed << setprecision(2) << p.Precio
             << setw(7) << p.CantidadDisponible
             << setw(7) << p.CantidadVendida
             << "  " << (p.CantidadDisponible > 0 ? "Disponible" : "Agotado") << endl;
    }
}

// Ficha detallada de un producto
void MostrarProducto(PRODUCTO &producto)
{
    cout << "\nPRODUCTO: " << producto.NombreProducto << " (Codigo: " << producto.CodigoProducto << ")" << endl;
    cout << "-----------------------------------" << endl;
    cout << "\tPrecio: Bs. " << fixed << setprecision(2) << producto.Precio << endl;
    cout << "\tTamano: " << NombreTamano(producto.Tamano) << endl;
    cout << "\tCategoria: " << NombreCategoria(producto.Categoria) << endl;
    cout << "\tStock: " << producto.CantidadDisponible << endl;
    cout << "\tDisponibilidad: " << (producto.Disponibilidad ? "Disponible" : "No Disponible") << endl;
    cout << "\tDescripcion: " << producto.Descripcion << endl;
    cout << "-----------------------------------" << endl;
}

/* ======================= CRUD DE PRODUCTOS =============================== */

// Pide el stock inicial de un producto e inicializa sus ventas
void LlenarCantidadProducto(PRODUCTO &producto)
{
    producto.CantidadDisponible = ValidarCantidad("Ingrese la cantidad disponible del producto: ");
    producto.CantidadVendida = 0;
    ActualizarDisponibilidad(producto);
}

// Pide todos los datos. Si codigoFijo != 0 (modificacion) se conserva ese codigo
PRODUCTO IngresarProducto(string NombreArchivo, unsigned int codigoFijo = 0)
{
    PRODUCTO producto = PRODUCTO(); // Todos los campos empiezan en cero

    if (codigoFijo != 0)
    {
        producto.CodigoProducto = codigoFijo;
    }
    else
    {
        bool repetido = true;
        while (repetido)
        {
            producto.CodigoProducto = leerEntero("Ingrese el codigo del producto (mayor que cero): ", 1, 999999999);
            repetido = ValidarCodigo(NombreArchivo, producto.CodigoProducto);
            if (repetido)
                cout << "El codigo del producto ya existe. Ingrese otro." << endl;
        }
    }

    copiarTexto(producto.NombreProducto, 50, leerTextoObligatorio("Ingrese el nombre del producto: "));

    cout << "\n1. Hamburguesa\n2. Bebida\n3. Papas\n4. Postre\n5. Ensalada" << endl;
    producto.Categoria = leerEntero("Ingrese la categoria del producto: ", 1, 5);

    cout << "\n1. Pequeno\n2. Mediano\n3. Grande" << endl;
    producto.Tamano = leerEntero("Ingrese el tamano del producto: ", 1, 3);

    producto.Precio = leerDecimal("Ingrese el precio del producto (Bs.): ", 0.01, 100000);
    copiarTexto(producto.Descripcion, 1000, leerLinea("Ingrese una descripcion del producto: "));

    producto.Estado = false; // Nace activo
    LlenarCantidadProducto(producto);
    return producto;
}

// CREAR: pide los datos y agrega el producto al final de Productos.bin
void AdicionarProducto(string NombreArchivo)
{
    limpiarPantalla();
    cout << "--- NUEVO PRODUCTO ---" << endl;
    PRODUCTO producto = IngresarProducto(NombreArchivo);

    ofstream archivo(NombreArchivo, ios::binary | ios::app); // app = agrega al final
    if (archivo.write((char *)&producto, sizeof(PRODUCTO)))
    {
        cout << "Se ha ingresado el producto correctamente." << endl;
    }
    else
    {
        cout << "No es posible abrir el archivo (" << NombreArchivo << ")." << endl;
    }
    pausar();
}

// ACTUALIZAR: busca por codigo, pide datos nuevos y sobrescribe el registro
void ModificarProducto(string NombreArchivo)
{
    limpiarPantalla();
    cout << "--- MODIFICAR PRODUCTO ---" << endl;
    vector<PRODUCTO> lista = CargarProductos(NombreArchivo);
    MostrarTablaProductos(lista);

    PRODUCTO producto;
    int codigo = leerEntero("\nCodigo del producto a modificar (0 para volver): ", 0, 999999999);
    if (codigo == 0)
        return;

    if (BuscarProductoPorCodigo(NombreArchivo, codigo, &producto))
    {
        MostrarProducto(producto);
        cout << "Ingrese los nuevos datos (el codigo no cambia):" << endl;

        PRODUCTO modificado = IngresarProducto(NombreArchivo, producto.CodigoProducto);
        modificado.CantidadVendida = producto.CantidadVendida; // Conserva las ventas

        if (ActualizarRegistroProducto(NombreArchivo, modificado))
            cout << "Producto modificado correctamente." << endl;
        else
            cout << "No se pudo guardar el cambio." << endl;
    }
    else
    {
        cout << "Producto no encontrado." << endl;
    }
    pausar();
}

// BORRAR: no quita el registro, solo lo marca con Estado = true
void EliminarProducto(string NombreArchivo, string NombreArchivoCombos)
{
    limpiarPantalla();
    cout << "--- ELIMINAR PRODUCTO ---" << endl;
    vector<PRODUCTO> lista = CargarProductos(NombreArchivo);
    MostrarTablaProductos(lista);

    PRODUCTO producto;
    int codigo = leerEntero("\nCodigo del producto a eliminar (0 para volver): ", 0, 999999999);
    if (codigo == 0)
        return;

    if (BuscarProductoPorCodigo(NombreArchivo, codigo, &producto))
    {
        MostrarProducto(producto);

        // Avisa si hay combos que dependen de este producto
        vector<COMBO> combos = CargarCombos(NombreArchivoCombos);
        for (int i = 0; i < combos.size(); i++)
        {
            if (!combos[i].Estado && (combos[i].CodigoProducto1 == producto.CodigoProducto || combos[i].CodigoProducto2 == producto.CodigoProducto || combos[i].CodigoProducto3 == producto.CodigoProducto))
            {
                cout << "AVISO: el combo \"" << combos[i].NombreCombo << "\" quedara sin stock." << endl;
            }
        }

        if (leerEntero("Confirmar eliminacion? (1=Si, 0=No): ", 0, 1) == 1)
        {
            producto.Estado = true; // Borrado logico
            ActualizarDisponibilidad(producto);
            if (ActualizarRegistroProducto(NombreArchivo, producto))
            {
                cout << "Producto eliminado correctamente." << endl;
            }
        }
    }
    else
    {
        cout << "Producto no encontrado." << endl;
    }
    pausar();
}

// Stock / listado de productos
void StockProductos(string NombreArchivo)
{
    vector<PRODUCTO> lista = CargarProductos(NombreArchivo);
    limpiarPantalla();
    cout << "--- STOCK / LISTADO DE PRODUCTOS ---" << endl;
    if (ContarProductosActivos(NombreArchivo) == 0)
    {
        cout << "No hay productos registrados." << endl;
    }
    else
    {
        MostrarTablaProductos(lista);
    }
    pausar();
}

// Suma unidades al stock de un producto existente
void AnadirStock(string NombreArchivo)
{
    vector<PRODUCTO> lista = CargarProductos(NombreArchivo);
    limpiarPantalla();
    cout << "--- ANADIR STOCK ---" << endl;
    MostrarTablaProductos(lista);

    PRODUCTO producto;
    int codigo = leerEntero("\nCodigo del producto (0 para volver): ", 0, 999999999);
    if (codigo == 0)
    {
        return;
    }

    if (BuscarProductoPorCodigo(NombreArchivo, codigo, &producto))
    {
        cout << "Stock actual de " << producto.NombreProducto << ": " << producto.CantidadDisponible << endl;
        producto.CantidadDisponible += ValidarCantidad("Unidades a anadir: ");
        ActualizarDisponibilidad(producto);
        if (ActualizarRegistroProducto(NombreArchivo, producto))
        {
            cout << "Nuevo stock: " << producto.CantidadDisponible << endl;
        }
    }
    else
    {
        cout << "Producto no encontrado." << endl;
    }
    pausar();
}

/* ============================== COMBOS =================================== */

// Cuantos combos se pueden armar con el stock de la lista de productos recibida
int CalcularStockCombo(COMBO &combo, vector<PRODUCTO> &productos)
{
    unsigned int codigos[3] = {combo.CodigoProducto1, combo.CodigoProducto2, combo.CodigoProducto3};
    int stock = -1; // -1 = todavia no se calculo

    for (int i = 0; i < 3; i++)
    {
        // Cuantas veces aparece este producto en el combo (ej.: 2 hamburguesas)
        if (codigos[i] != 0)
        {
            int veces = 0;
            for (int k = 0; k < 3; k++)
            {
                if (codigos[k] == codigos[i])
                {
                    veces++;
                }
            }

            int posibles = 0; // Si el producto no existe o fue eliminado queda en 0
            for (int j = 0; j < productos.size(); j++)
            {
                if (productos[j].CodigoProducto == codigos[i] && productos[j].Estado == false)
                {
                    posibles = productos[j].CantidadDisponible / veces;
                }
            }

            if (stock == -1 || posibles < stock)
            {
                stock = posibles;
            }
        }
    }

    if (stock < 0)
    {
        return 0;
    }
    else
    {
        return stock;
    }
}

// Precio "por separado": suma de los precios actuales de sus productos
double CalcularPrecioCombo(string NombreArchivoProductos, COMBO &combo)
{
    unsigned int codigos[3] = {combo.CodigoProducto1, combo.CodigoProducto2, combo.CodigoProducto3};
    double total = 0.0;
    PRODUCTO producto;
    for (int i = 0; i < 3; i++)
    {
        if (codigos[i] != 0 && BuscarProductoPorCodigo(NombreArchivoProductos, codigos[i], &producto))
        {
            total += producto.Precio;
        }
    }
    return total;
}

// Recalcula el stock de todos los combos y lo guarda en Combos.bin
void SincronizarStockCombos(string NombreArchivo, string NombreArchivoProductos)
{
    vector<COMBO> combos = CargarCombos(NombreArchivo);
    if (combos.empty())
    {
        return;
    }

    vector<PRODUCTO> productos = CargarProductos(NombreArchivoProductos);
    ofstream archivo(NombreArchivo.c_str(), ios::binary | ios::trunc); // Reescribe el archivo
    for (size_t i = 0; i < combos.size(); i++)
    {
        combos[i].CantidadDisponible = CalcularStockCombo(combos[i], productos);
        ActualizarDisponibilidad(combos[i]);
        archivo.write((char *)&combos[i], sizeof(COMBO));
    }
}

// Pide el codigo de un producto del combo. 0 solo se acepta si no es obligatorio
unsigned int LeerCodigoProductoCombo(string NombreArchivoProductos, string etiqueta, bool obligatorio)
{
    while (true)
    {
        int codigo = leerEntero(etiqueta, 0, 999999999);
        if (codigo == 0 && !obligatorio)
        {
            return 0;
        }

        if (codigo == 0)
        {
            cout << "Este producto es obligatorio." << endl;
        }
        else if (BuscarProductoPorCodigo(NombreArchivoProductos, codigo))
        {
            return codigo;
        }
        else
        {
            cout << "No existe un producto activo con ese codigo." << endl;
        }
    }
}

// Muestra un producto del combo
void MostrarDetalleProductoEnCombo(string NombreArchivoProductos, unsigned int codigoProducto, int numeroEspacio)
{
    PRODUCTO producto;
    if (codigoProducto == 0)
    {
        return;
    } // Espacio vacio: no se muestra

    cout << "\tProducto " << numeroEspacio << ": ";
    if (BuscarProductoPorCodigo(NombreArchivoProductos, codigoProducto, &producto))
    {
        cout << "[" << producto.CodigoProducto << "] " << producto.NombreProducto
             << " - Bs. " << fixed << setprecision(2) << producto.Precio
             << " (stock " << producto.CantidadDisponible << ")" << endl;
    }
    else
    {
        cout << "Codigo " << codigoProducto << " (eliminado)" << endl;
    }
}

// Muestra los datos de un combo
void MostrarCombo(COMBO &combo, string NombreArchivoProductos)
{
    double normal = CalcularPrecioCombo(NombreArchivoProductos, combo);

    cout << "\nCOMBO: " << combo.NombreCombo << " (Codigo: " << combo.CodigoCombo << ")" << endl;
    cout << "-----------------------------------" << endl;
    MostrarDetalleProductoEnCombo(NombreArchivoProductos, combo.CodigoProducto1, 1);
    MostrarDetalleProductoEnCombo(NombreArchivoProductos, combo.CodigoProducto2, 2);
    MostrarDetalleProductoEnCombo(NombreArchivoProductos, combo.CodigoProducto3, 3);
    cout << fixed << setprecision(2);
    cout << "\tPrecio por separado: Bs. " << normal << endl;
    cout << "\tPrecio del combo:    Bs. " << combo.PrecioTotal << endl;
    if (combo.PrecioTotal < normal)
    {
        cout << "\tAhorro:              Bs. " << normal - combo.PrecioTotal << endl;
    }
    else
    {
        cout << "\tAVISO: revise el precio, ya no es mas barato que por separado." << endl;
    }
    cout << "\tStock (segun productos): " << combo.CantidadDisponible << endl;
    cout << "\tCantidad vendida: " << combo.CantidadVendida << endl;
    cout << "\tDisponibilidad: " << (combo.Disponibilidad ? "Disponible" : "No Disponible") << endl;
    cout << "\tDescripcion: " << combo.Descripcion << endl;
    cout << "-----------------------------------" << endl;
}

// Pide todos los datos de un combo (minimo 2 productos, el 3ro es opcional)
COMBO IngresarCombo(string NombreArchivo, string NombreArchivoProductos, unsigned int codigoFijo = 0)
{
    COMBO combo = COMBO();
    vector<PRODUCTO> lista = CargarProductos(NombreArchivo);

    if (codigoFijo != 0)
    {
        combo.CodigoCombo = codigoFijo;
    }
    else
    {
        bool repetido = true;
        while (repetido)
        {
            combo.CodigoCombo = leerEntero("Ingrese el codigo del combo (mayor que cero): ", 1, 999999999);
            repetido = ValidarCodigoCombo(NombreArchivo, combo.CodigoCombo);
            if (repetido)
            {
                cout << "El codigo del combo ya existe. Ingrese otro." << endl;
            }
        }
    }

    copiarTexto(combo.NombreCombo, 50, leerTextoObligatorio("Ingrese el nombre del combo: "));

    cout << "\nPRODUCTOS DISPONIBLES:" << endl;
    MostrarTablaProductos(lista);
    combo.CodigoProducto1 = LeerCodigoProductoCombo(NombreArchivoProductos, "Codigo del Producto 1: ", true);
    combo.CodigoProducto2 = LeerCodigoProductoCombo(NombreArchivoProductos, "Codigo del Producto 2: ", true);
    combo.CodigoProducto3 = LeerCodigoProductoCombo(NombreArchivoProductos, "Codigo del Producto 3 (0 para omitir): ", false);

    double normal = CalcularPrecioCombo(NombreArchivoProductos, combo);
    cout << "Precio por separado: Bs. " << fixed << setprecision(2) << normal << endl;

    // Validacion: el combo debe ser mas barato que comprar por separado
    combo.PrecioTotal = leerDecimal("Precio del combo (Bs.): ", 0.01, 10000000);
    while (combo.PrecioTotal >= normal)
    {
        cout << "El combo debe costar menos que Bs. " << normal << "." << endl;
        combo.PrecioTotal = leerDecimal("Precio del combo (Bs.): ", 0.01, 10000000);
    }

    copiarTexto(combo.Descripcion, 1000, leerLinea("Ingrese una descripcion del combo: "));
    combo.Estado = false;
    combo.CantidadVendida = 0;
    combo.CantidadDisponible = CalcularStockCombo(combo, lista);
    ActualizarDisponibilidad(combo);
    return combo;
}

// CREAR: registra un combo nuevo en Combos.bin
void AdicionarCombos(string NombreArchivo, string NombreArchivoProductos)
{
    limpiarPantalla();
    cout << "--- NUEVO COMBO ---" << endl;
    if (ContarProductosActivos(NombreArchivoProductos) == 0)
    {
        cout << "Primero debe registrar productos." << endl;
        pausar();
        return;
    }

    COMBO combo = IngresarCombo(NombreArchivo, NombreArchivoProductos);
    ofstream archivo(NombreArchivo, ios::binary | ios::app);
    if (archivo.write((char *)&combo, sizeof(COMBO)))
        cout << "Se ha ingresado el combo. Stock calculado: " << combo.CantidadDisponible << endl;
    else
        cout << "No es posible abrir el archivo (" << NombreArchivo << ")." << endl;
    pausar();
}

// ACTUALIZAR: cambia los datos de un combo y conserva sus ventas
void ModificarCombos(string NombreArchivo, string NombreArchivoProductos)
{
    limpiarPantalla();
    cout << "--- MODIFICAR COMBO ---" << endl;
    int codigo = leerEntero("Codigo del combo a modificar (0 para volver): ", 0, 999999999);
    if (codigo == 0)
    {
        return;
    }

    COMBO combo;
    if (!BuscarComboPorCodigo(NombreArchivo, codigo, &combo))
    {
        cout << "Combo no encontrado o eliminado." << endl;
    }
    else if (ContarProductosActivos(NombreArchivoProductos) == 0)
    {
        cout << "No hay productos activos para armar el combo." << endl;
    }
    else
    {
        MostrarCombo(combo, NombreArchivoProductos);
        cout << "Ingrese los nuevos datos (el codigo no cambia):" << endl;

        COMBO modificado = IngresarCombo(NombreArchivo, NombreArchivoProductos, combo.CodigoCombo);
        modificado.CantidadVendida = combo.CantidadVendida; // Conserva las ventas

        if (ActualizarRegistroCombo(NombreArchivo, modificado))
        {
            cout << "Combo modificado correctamente." << endl;
        }
    }
    pausar();
}

// BORRAR: borrado logico de un combo
void EliminarCombos(string NombreArchivo, string NombreArchivoProductos)
{
    limpiarPantalla();
    cout << "--- ELIMINAR COMBO ---" << endl;
    int codigo = leerEntero("Codigo del combo a eliminar (0 para volver): ", 0, 999999999);
    if (codigo == 0)
    {
        return;
    }

    COMBO combo;
    if (BuscarComboPorCodigo(NombreArchivo, codigo, &combo))
    {
        MostrarCombo(combo, NombreArchivoProductos);
        if (leerEntero("Confirmar eliminacion? (1=Si, 0=No): ", 0, 1) == 1)
        {
            combo.Estado = true; // Borrado logico
            ActualizarDisponibilidad(combo);
            if (ActualizarRegistroCombo(NombreArchivo, combo))
            {
                cout << "Combo eliminado correctamente." << endl;
            }
        }
    }
    else
    {
        cout << "Combo no encontrado o ya eliminado." << endl;
    }
    pausar();
}

// Stock / listado de combos (se recalcula antes de mostrar)
void StockCombos(string NombreArchivo, string NombreArchivoProductos)
{
    limpiarPantalla();
    cout << "--- STOCK / LISTADO DE COMBOS ---" << endl;
    SincronizarStockCombos(NombreArchivo, NombreArchivoProductos);

    vector<COMBO> combos = CargarCombos(NombreArchivo);
    int mostrados = 0;
    for (int i = 0; i < combos.size(); i++)
    {
        if (!combos[i].Estado)
        {
            MostrarCombo(combos[i], NombreArchivoProductos);
            mostrados++;
        }
    }
    if (mostrados == 0)
    {
        cout << "No hay combos registrados." << endl;
    }
    pausar();
}

/* ====================== REPORTES DE MAS VENDIDOS ========================= */

// Posicion del codigo dentro de la lista, o -1 si no esta
int PosicionEstadistica(vector<ESTADISTICA> &lista, unsigned int codigo)
{
    for (int i = 0; i < lista.size(); i++)
    {
        if (lista[i].Codigo == codigo)
            return i;
    }
    return -1;
}

// METODO BURBUJA: compara vecinos y los intercambia; ordena de MAYOR a MENOR
void OrdenarBurbuja(vector<ESTADISTICA> &lista)
{
    int n = lista.size();
    for (int i = 0; i < n - 1; i++) // Numero de pasadas
    {
        for (int j = 0; j < n - 1 - i; j++) // Los ultimos i ya estan ordenados
        {
            if (lista[j].CantidadTotal < lista[j + 1].CantidadTotal)
            {
                ESTADISTICA auxiliar = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = auxiliar;
            }
        }
    }
}

// Guarda el reporte ya ordenado en un archivo binario (reemplaza el anterior)
bool GuardarEstadisticas(string NombreArchivo, vector<ESTADISTICA> &lista)
{
    ofstream archivo(NombreArchivo.c_str(), ios::binary | ios::trunc);
    for (int i = 0; i < lista.size(); i++)
    {
        archivo.write((char *)&lista[i], sizeof(ESTADISTICA));
    }
    return archivo.good();
}

// Recibe el historial de pedidos (leido de Pedidos.bin)
void ProductosMasVendidos(vector<Pedido> &pedidos, string NombreArchivoProductos, string NombreArchivoSalida)
{
    limpiarPantalla();
    cout << "--- PRODUCTOS MAS VENDIDOS ---" << endl;
    vector<PRODUCTO> productos = CargarProductos(NombreArchivoProductos);
    vector<ESTADISTICA> lista;

    // 1) Acumular cantidades recorriendo cada linea de cada pedido
    for (int i = 0; i < pedidos.size(); i++)
    {
        for (int j = 0; j < pedidos[i].detalles.size(); j++)
        {
            DetallePedido &d = pedidos[i].detalles[j];
            for (int k = 0; k < 3; k++)
            {
                if (d.componentes[k] == 0)
                    continue;

                int pos = PosicionEstadistica(lista, d.componentes[k]);
                if (pos == -1) // Primera vez que aparece: se crea su renglon
                {
                    ESTADISTICA nueva = ESTADISTICA();
                    nueva.Codigo = d.componentes[k];
                    copiarTexto(nueva.Nombre, 50, "(desconocido)");
                    for (int x = 0; x < productos.size(); x++)
                    {
                        if (productos[x].CodigoProducto == nueva.Codigo)
                        {
                            copiarTexto(nueva.Nombre, 50, productos[x].NombreProducto);
                        }
                    }
                    lista.push_back(nueva);
                    pos = lista.size() - 1;
                }

                if (d.tipo == TIPO_PRODUCTO)
                {
                    lista[pos].CantidadSuelta += d.cantidad;
                    lista[pos].Recaudado += d.subtotal;
                }
                else
                {
                    lista[pos].CantidadEnCombos += d.cantidad;
                }
                lista[pos].CantidadTotal += d.cantidad;
            }
        }
    }

    // 2) Ordenar y 3) guardar
    OrdenarBurbuja(lista);
    if (!GuardarEstadisticas(NombreArchivoSalida, lista))
    {
        cout << "No se pudo guardar " << NombreArchivoSalida << endl;
    }
    // 4) Mostrar
    if (lista.empty())
    {
        cout << "Todavia no hay ventas." << endl;
    }
    else
    {
        cout << left << setw(5) << "N" << setw(7) << "COD" << setw(26) << "PRODUCTO" << right << setw(8) << "SUELTOS" << setw(11) << "EN COMBOS" << setw(7) << "TOTAL" << endl;
        for (int i = 0; i < lista.size(); i++)
        {
            cout << left << setw(5) << i + 1 << setw(7) << lista[i].Codigo << setw(26) << string(lista[i].Nombre).substr(0, 25) << right << setw(8) << lista[i].CantidadSuelta << setw(11) << lista[i].CantidadEnCombos << setw(7) << lista[i].CantidadTotal << endl;
        }
    }
    pausar();
}

// Acumula los combos vendidos, los ordena con Burbuja, los guarda y los muestra
void CombosMasVendidos(vector<Pedido> &pedidos, string NombreArchivoSalida)
{
    limpiarPantalla();
    cout << "--- COMBOS MAS VENDIDOS ---" << endl;
    vector<ESTADISTICA> lista;

    for (int i = 0; i < pedidos.size(); i++)
    {
        for (int j = 0; j < pedidos[i].detalles.size(); j++)
        {
            if (pedidos[i].detalles[j].tipo == TIPO_COMBO)
            {
                int pos = PosicionEstadistica(lista, pedidos[i].detalles[j].codigo);

                if (pos == -1)
                {
                    ESTADISTICA nueva;
                    nueva.Codigo = pedidos[i].detalles[j].codigo;
                    copiarTexto(nueva.Nombre, 50, pedidos[i].detalles[j].nombre);
                    nueva.CantidadTotal = 0;
                    nueva.Recaudado = 0.0;

                    lista.push_back(nueva);
                    pos = lista.size() - 1;
                }

                lista[pos].CantidadTotal += pedidos[i].detalles[j].cantidad;
                lista[pos].Recaudado += pedidos[i].detalles[j].subtotal;
            }
        }
    }

    OrdenarBurbuja(lista);
    if (!GuardarEstadisticas(NombreArchivoSalida, lista))
    {
        cout << "No se pudo guardar " << NombreArchivoSalida << endl;
    }

    if (lista.empty())
    {
        cout << "Todavia no se vendieron combos." << endl;
    }
    else
    {
        cout << left << setw(5) << "N" << setw(7) << "COD" << setw(30) << "COMBO" << right << setw(9) << "CANTIDAD" << setw(13) << "RECAUDADO" << endl;
        for (size_t i = 0; i < lista.size(); i++)
        {
            cout << left << setw(5) << i + 1 << setw(7) << lista[i].Codigo << setw(30) << string(lista[i].Nombre).substr(0, 29) << right << setw(9) << lista[i].CantidadTotal << setw(13) << fixed << setprecision(2) << lista[i].Recaudado << endl;
        }
    }
    pausar();
}

#endif