/* ============================================================================
   SIGO-BK - Giuliana.h
   Integrante 2: Giuliana Ortiz Velasco
   Responsable de:
     - Clientes (archivo binario Clientes.bin): buscar por CI, adicionar,
       modificar y reporte de clientes con su cantidad de pedidos.
     - Los menus del sistema (principal, productos, combos, pedir y reportes).
     - Limpiar codigo final
   ============================================================================ */

#ifndef GIULIANA_H
#define GIULIANA_H

#include <iostream>
#include <cstdlib>
#include <string>
#include <sstream>
#include <ctime>
#include <fstream>
#include <vector>
#include <iomanip>

#include "Estructuras.h" // *** ARCHIVO NUEVO: structs compartidos (CLIENTE, Pedido...) y nombres de archivos ***
#include "Utilidades.h"  // *** ARCHIVO NUEVO: lectura de datos, pausa y limpieza de pantalla ***
#include "Santiago.h"    // Productos, combos y reportes de ventas
#include "Ignacio.h"     // Pedidos y facturacion

using namespace std;

// Prototipos: le avisan al compilador que estas funciones existen mas abajo
bool MenuPrincipal();
void MenuProductos();
void MenuCombos();
void MenuPedir();
void MenuReportesEstadisticos();
bool IdentificarCliente(string NombreArchivoClientes, CLIENTE &cliente);
void ListadoClientes(string NombreArchivoClientes);

/* ================================ MENUS ================================== */

// Menu principal. Devuelve false cuando el usuario elige SALIR (main deja de repetirlo)
bool MenuPrincipal()
{
    limpiarPantalla();
    cout << "========================================" << endl;
    cout << "       BIENVENIDO A BURGER KING" << endl;
    cout << "========================================" << endl;
    cout << "1. PRODUCTOS" << endl;
    cout << "2. COMBOS" << endl;
    cout << "3. PEDIR" << endl;
    cout << "4. REPORTES ESTADISTICOS" << endl;
    cout << "5. SALIR" << endl;
    cout << "========================================" << endl;

    // leerEntero repite la pregunta hasta que el usuario escriba un numero del 1 al 5
    int opcion = leerEntero("Seleccione una opcion: ", 1, 5);

    switch (opcion)
    {
    case 1:
        MenuProductos();
        return true;
    case 2:
        MenuCombos();
        return true;
    case 3:
        MenuPedir();
        return true;
    case 4:
        MenuReportesEstadisticos();
        return true;
    default: // Solo puede ser 5
        cout << "Salio del sistema." << endl;
        return false;
    }
}

// Submenu 1: se repite hasta que el usuario elige "Volver"
void MenuProductos()
{
    int opcion;
    do
    {
        limpiarPantalla();
        cout << "--- GESTION DE PRODUCTOS ---" << endl;
        cout << "1. Adicionar Producto" << endl;
        cout << "2. Modificar Producto" << endl;
        cout << "3. Eliminar Producto" << endl;
        cout << "4. Stock / Listado Productos" << endl;
        cout << "5. Anadir Stock" << endl;
        cout << "6. Volver al Menu Principal" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 1, 6);

        switch (opcion)
        {
        case 1:
            AdicionarProducto(ARCHIVO_PRODUCTOS);
            break;
        case 2:
            ModificarProducto(ARCHIVO_PRODUCTOS);
            break;
        case 3:
            EliminarProducto(ARCHIVO_PRODUCTOS, ARCHIVO_COMBOS);
            break;
        case 4:
            StockProductos(ARCHIVO_PRODUCTOS);
            break;
        case 5:
            AnadirStock(ARCHIVO_PRODUCTOS);
            break;
        }
        // Cualquier cambio en productos cambia cuantos combos se pueden armar
        SincronizarStockCombos(ARCHIVO_COMBOS, ARCHIVO_PRODUCTOS);
    } while (opcion != 6);
}

// Submenu 2: gestion de combos
void MenuCombos()
{
    int opcion;
    do
    {
        limpiarPantalla();
        cout << "--- GESTIÓN DE COMBOS ---" << endl;
        cout << "1. Adicionar Combo" << endl;
        cout << "2. Modificar Combo" << endl;
        cout << "3. Eliminar Combo" << endl;
        cout << "4. Stock / Listado Combos" << endl;
        cout << "5. Volver al Menu Principal" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 1, 5);

        switch (opcion)
        {
        case 1:
            AdicionarCombos(ARCHIVO_COMBOS, ARCHIVO_PRODUCTOS);
            break;
        case 2:
            ModificarCombos(ARCHIVO_COMBOS, ARCHIVO_PRODUCTOS);
            break;
        case 3:
            EliminarCombos(ARCHIVO_COMBOS, ARCHIVO_PRODUCTOS);
            break;
        case 4:
            StockCombos(ARCHIVO_COMBOS, ARCHIVO_PRODUCTOS);
            break;
        }
    } while (opcion != 5);
}

// Submenu 3: pantalla interactiva del pedido en curso.
// El pedido se arma en memoria (variable "pedido") y solo se guarda al enviarlo.
void MenuPedir()
{
    Pedido pedido;

    // Primero se elige el tipo de pedido (mesa, autoservicio o telefonico)
    if (!crearPedido(pedido))
    {
        return; // Eligio volver: no se crea nada
    }

    while (true)
    {
        limpiarPantalla();
        mostrarPedido(pedido); // Siempre se muestra el pedido actualizado sobre las opciones
        cout << "------------------------------" << endl;
        cout << "1. Adicionar" << endl;
        cout << "2. Remover" << endl;
        cout << "3. Cancelar Pedido" << endl;
        cout << "4. Enviar Pedido Listo" << endl;
        int opcion = leerEntero("Seleccione una opcion: ", 1, 4);

        if (opcion == 1)
        {
            seleccionarProductos(pedido);
        }
        else if (opcion == 2)
        {
            removerDelPedido(pedido);
        }
        else if (opcion == 3)
        {
            cout << "Pedido cancelado. No se guardo nada." << endl;
            pausar();
            return; // Al salir de la funcion el pedido en memoria se pierde
        }
        else if (pedido.detalles.empty())
        {
            cout << "Agregue al menos un item antes de enviar." << endl;
            pausar();
        }
        else
        {
            // Enviar Pedido Listo: 1) identificar al cliente por CI
            CLIENTE cliente;
            if (IdentificarCliente(ARCHIVO_CLIENTES, cliente))
            {
                // 2) los datos del cliente pasan al pedido
                pedido.codigoCliente = cliente.codigoCliente;
                pedido.ci = cliente.CI;
                pedido.cliente = cliente.RazonSocial;
                pedido.celular = cliente.Celular;

                // 3) guarda el pedido, descuenta stock y emite la factura (modulo de Ignacio)
                if (enviarPedido(pedido))
                {
                    return; // Vuelve al menu principal
                }
            }
        }
    }
}

// Submenu 4: todos los reportes parten del historial Pedidos.bin
void MenuReportesEstadisticos()
{
    int opcion;
    vector<Pedido> listaPedidos = cargarPedidos();
    do
    {
        limpiarPantalla();
        cout << "--- REPORTES ESTADÍSTICOS ---" << endl;
        cout << "1. Productos Mas Vendidos" << endl;
        cout << "2. Combos Mas Vendidos" << endl;
        cout << "3. Ganancias Totales" << endl;
        cout << "4. Reporte de Clientes y Cantidad de Pedidos Realizados" << endl;
        cout << "5. Volver al Menu Principal" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 1, 5);

        switch (opcion)
        {
        case 1:
            ProductosMasVendidos(listaPedidos, ARCHIVO_PRODUCTOS, ARCHIVO_PRODUCTOS_VENDIDOS);
            break;
        case 2:
            CombosMasVendidos(listaPedidos, ARCHIVO_COMBOS_VENDIDOS);
            break;
        case 3:
            calcularGananciasTotales();
            break;
        case 4:
            ListadoClientes(ARCHIVO_CLIENTES);
            break;
        }
    } while (opcion != 5);
}

/* ============================== CLIENTES ================================= */

// Carga todos los clientes de Clientes.bin en un vector
vector<CLIENTE> CargarClientes(string NombreArchivoClientes)
{
    vector<CLIENTE> lista;
    CLIENTE cliente;
    ifstream archivo(NombreArchivoClientes.c_str(), ios::binary);
    // Si el archivo todavia no existe, read falla de inmediato y la lista queda vacia
    while (archivo.read((char *)&cliente, sizeof(CLIENTE)))
    {
        lista.push_back(cliente);
    }
    return lista;
}

// Busca un cliente por CI. Si lo encuentra, copia sus datos en "cliente"
bool BuscarClientePorCI(string NombreArchivoClientes, string ci, CLIENTE &cliente)
{
    vector<CLIENTE> lista = CargarClientes(NombreArchivoClientes);
    for (int i = 0; i < lista.size(); i++)
    {
        // CI es un arreglo char: se convierte a string para poder compararlo con ==
        if (string(lista[i].CI) == ci)
        {
            cliente = lista[i];
            return true;
        }
    }
    return false;
}

// Codigo unico de cliente: el mayor que existe + 1 (nunca se repite ni cambia)
int GenerarCodigoCliente(string NombreArchivoClientes)
{
    vector<CLIENTE> lista = CargarClientes(NombreArchivoClientes);
    int mayor = 0;
    for (int i = 0; i < lista.size(); i++)
    {
        if (lista[i].codigoCliente > mayor)
        {
            mayor = lista[i].codigoCliente;
        }
    }
    return mayor + 1;
}

// Un CI valido tiene de 4 a 14 caracteres y ningun espacio (el arreglo guarda hasta 14 + '\0')
bool ValidarCI(string ci)
{
    return ci.size() >= 4 && ci.size() <= 14 && ci.find(' ') == string::npos;
}

// Muestra los datos de un cliente
void MostrarCliente(CLIENTE &cliente)
{
    cout << "\n========== CLIENTE ENCONTRADO ==========" << endl;
    cout << "Codigo: " << cliente.codigoCliente << endl;
    cout << "CI: " << cliente.CI << endl;
    cout << "Razon social: " << cliente.RazonSocial << endl;
    cout << "Celular: " << cliente.Celular << endl;
}

// Registra un cliente nuevo y le asigna su codigo unico, vinculado a su CI
bool AdicionarCliente(string NombreArchivoClientes, string ci, CLIENTE &cliente)
{
    cliente = CLIENTE(); // Todos los campos empiezan en cero
    cliente.codigoCliente = GenerarCodigoCliente(NombreArchivoClientes);
    copiarTexto(cliente.CI, 15, ci);
    copiarTexto(cliente.RazonSocial, 50, leerTextoObligatorio("Ingrese la razon social del cliente: "));
    cliente.Celular = leerEntero("Ingrese el numero de celular del cliente: ", 1000000, 999999999);

    ofstream archivo(NombreArchivoClientes, ios::binary | ios::app); // app = agrega al final
    if (!archivo.write((char *)&cliente, sizeof(CLIENTE)))
    {
        cout << "No es posible guardar en " << NombreArchivoClientes << "." << endl;
        return false;
    }
    cout << "Cliente registrado con el codigo " << cliente.codigoCliente << "." << endl;
    return true;
}

// Modifica CI, razon social y celular de un cliente y actualiza Clientes.bin.
// Con ENTER en blanco se conserva el dato actual.
void ModificarInfoCliente(string NombreArchivoClientes, CLIENTE &cliente)
{
    cout << "\n(Presione ENTER para conservar el dato actual)" << endl;

    // --- Nuevo CI: no puede pertenecer a otro cliente ---
    bool listo = false;
    while (!listo)
    {
        string ci = leerLinea("Nuevo CI: ");
        CLIENTE otro;
        if (ci.empty())
        {
            listo = true;
        }
        else if (!ValidarCI(ci))
        {
            cout << "CI no valido (4 a 14 caracteres, sin espacios)." << endl;
        }
        else if (BuscarClientePorCI(NombreArchivoClientes, ci, otro) && otro.codigoCliente != cliente.codigoCliente)
        {
            cout << "Ese CI pertenece a otro cliente." << endl;
        }
        else
        {
            copiarTexto(cliente.CI, 15, ci);
            listo = true;
        }
    }

    // --- Nueva razon social ---
    string razon = leerLinea("Nueva razon social: ");
    bool tieneTexto = false;

    for (int i = 0; i < razon.length(); i++)
    {
        if (razon[i] != ' ')
        {
            tieneTexto = true;
        }
    }

    if (tieneTexto == true)
    {
        copiarTexto(cliente.RazonSocial, 50, razon);
    }

    // --- Nuevo celular ---
    listo = false;
    while (!listo)
    {
        string linea = leerLinea("Nuevo celular: ");
        int celular = 0;
        if (linea.empty())
        {
            listo = true;
        }
        else if (convertirAEntero(linea, celular) && celular >= 1000000 && celular <= 999999999)
        {
            cliente.Celular = celular;
            listo = true;
        }
        else
        {
            cout << "Celular no valido." << endl;
        }
    }

    // --- Sobrescribe el registro: lee hasta encontrar el codigo, retrocede y escribe ---
    fstream archivo(NombreArchivoClientes, ios::binary | ios::in | ios::out);
    CLIENTE actual;
    bool actualizado = false;
    while (!actualizado && archivo.read((char *)&actual, sizeof(CLIENTE)))
    {
        if (actual.codigoCliente == cliente.codigoCliente)
        {
            archivo.seekp(-static_cast<streamoff>(sizeof(CLIENTE)), ios::cur);
            archivo.write((char *)&cliente, sizeof(CLIENTE));
            actualizado = true;
        }
    }

    if (actualizado)
    {
        cout << "\nDatos del cliente modificados correctamente." << endl;
    }
    else
    {
        cout << "\nNo se pudo actualizar el archivo de clientes." << endl;
    }
}

// Paso "identificar cliente" de Enviar Pedido Listo.
// Devuelve true si el cliente quedo listo para usarse en el pedido,
// o false si el usuario prefiere volver al pedido.
bool IdentificarCliente(string NombreArchivoClientes, CLIENTE &cliente)
{
    limpiarPantalla();
    cout << "--- DATOS DEL CLIENTE ---" << endl;

    string ci = leerLinea("Ingrese el CI del cliente (0 para volver al pedido): ");
    while (ci != "0" && !ValidarCI(ci))
    {
        cout << "CI no valido (4 a 14 caracteres, sin espacios)." << endl;
        ci = leerLinea("Ingrese el CI del cliente (0 para volver al pedido): ");
    }
    if (ci == "0")
    {
        return false;
    }

    // Si NO existe: se registra y se le asigna un codigo unico vinculado a su CI
    if (!BuscarClientePorCI(NombreArchivoClientes, ci, cliente))
    {
        cout << "Cliente no encontrado. Registrelo:" << endl;
        return AdicionarCliente(NombreArchivoClientes, ci, cliente);
    }

    // Si SI existe: se muestran sus datos y se elige que hacer
    MostrarCliente(cliente);
    cout << "\n1. Usar los datos del cliente" << endl;
    cout << "2. Modificar Datos del Cliente y usarlos en su pedido" << endl;
    if (leerEntero("Seleccione una opcion: ", 1, 2) == 2)
    {
        ModificarInfoCliente(NombreArchivoClientes, cliente);
    }
    return true;
}

// Reporte: cada cliente registrado con la cantidad de pedidos que hizo.
// Relaciona Clientes.bin con Pedidos.bin mediante el codigo de cliente.
void ListadoClientes(string NombreArchivoClientes)
{
    limpiarPantalla();
    cout << "--- REPORTE DE CLIENTES Y PEDIDOS REALIZADOS ---" << endl;

    vector<CLIENTE> clientes = CargarClientes(NombreArchivoClientes);
    vector<Pedido> pedidos = cargarPedidos(); // Historial completo (modulo de Ignacio)

    if (clientes.empty())
    {
        cout << "\nNo hay clientes registrados." << endl;
        pausar();
        return;
    }

    int pedidosRelacionados = 0; // Pedidos que pertenecen a algun cliente registrado
    for (size_t i = 0; i < clientes.size(); i++)
    {
        // Se recorre todo el historial contando los pedidos de este cliente
        int cantidad = 0;
        double gastado = 0;
        for (size_t j = 0; j < pedidos.size(); j++)
        {
            if (pedidos[j].codigoCliente == clientes[i].codigoCliente)
            {
                cantidad++;
                gastado += pedidos[j].total;
            }
        }
        pedidosRelacionados += cantidad;

        cout << "\n==================================" << endl;
        cout << "Cliente numero: " << i + 1 << endl;
        cout << "Codigo: " << clientes[i].codigoCliente << endl;
        cout << "CI: " << clientes[i].CI << endl;
        cout << "Razon social: " << clientes[i].RazonSocial << endl;
        cout << "Celular: " << clientes[i].Celular << endl;
        cout << "Pedidos realizados: " << cantidad << endl;
        cout << "Total gastado: Bs. " << fixed << setprecision(2) << gastado << endl;
        cout << "==================================" << endl;
    }

    cout << "\nClientes registrados: " << clientes.size() << endl;
    cout << "Pedidos en el historial: " << pedidos.size() << endl;

    // Verificacion de la relacion: todo pedido debe pertenecer a un cliente registrado
    if (pedidosRelacionados != (int)pedidos.size())
    {
        cout << "AVISO: " << (int)pedidos.size() - pedidosRelacionados
             << " pedido(s) no estan relacionados a un cliente registrado." << endl;
    }

    // Opcion extra: ver el detalle de los pedidos de un cliente
    int codigo = leerEntero("\nCodigo de cliente para ver su historial (0 para volver): ", 0, 999999999);
    if (codigo != 0)
    {
        consultarPedidos(codigo);
        pausar();
    }
}

#endif
