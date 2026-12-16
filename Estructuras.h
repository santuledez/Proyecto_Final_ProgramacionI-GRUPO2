/* ############################################################################
   ##                     *** ARCHIVO NUEVO: Estructuras.h ***               ##
   ############################################################################
   POR QUE EXISTE:
   Antes cada modulo declaraba sus propias estructuras (CLIENTE y structCliente,
   PRODUCTO y Producto, PEDIDIO, PEDIDO y Pedido, DETALLEPEDIDO, DETALLEOFICIAL
   y DetallePedido). Eso causa errores de redefinicion y datos que no se
   entienden entre si. Aqui hay UNA sola definicion de cada una.

   COMO FUNCIONA:
   Las lineas #ifndef / #define / #endif son "guardas de inclusion": aunque varios
   archivos hagan #include "Estructuras.h", el compilador lo procesa una sola vez.

   ORDEN: primero van las estructuras que no dependen de nadie y despues las que
   usan a otras (Pedido usa DetallePedido).
   ############################################################################ */
#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#include <string>
#include <vector>
#include <ctime>

using namespace std;

// ---------------- NOMBRES DE LOS ARCHIVOS (se cambian solo aqui) ------------
const string ARCHIVO_PRODUCTOS = "Productos.bin";
const string ARCHIVO_COMBOS = "Combos.bin";
const string ARCHIVO_CLIENTES = "Clientes.bin";
const string ARCHIVO_PEDIDOS = "Pedidos.bin";
const string ARCHIVO_GANANCIAS = "GananciasTotales.bin";
const string ARCHIVO_PRODUCTOS_VENDIDOS = "ProductosMasVendidos.bin";
const string ARCHIVO_COMBOS_VENDIDOS = "CombosMasVendidos.bin";
const string ARCHIVO_CONTADOR = "ContadorFacturas.txt";   // NUEVO: ultimo numero de factura
const string ARCHIVO_HISTORIAL = "HistorialFacturas.txt"; // NUEVO: todas las facturas juntas

// Tipos de item que puede tener un pedido
const int TIPO_PRODUCTO = 1;
const int TIPO_COMBO = 2;

// ---------------- CLIENTE (modulo de Giuliana) ------------------------------
struct CLIENTE
{
    int codigoCliente;    // Codigo unico, se genera solo y NUNCA cambia
    char CI[15];          // Carnet de identidad (o NIT)
    char RazonSocial[50]; // Nombre para la factura
    unsigned int Celular;
};

// ---------------- PRODUCTO (modulo de Santiago) -----------------------------
struct PRODUCTO
{
    unsigned int CodigoProducto;
    char NombreProducto[50];
    int Categoria; // 1.Hamburguesa 2.Bebida 3.Papas 4.Postre 5.Ensalada
    int Tamano;    // 1.Pequeno 2.Mediano 3.Grande (sin enie: compiladores antiguos)
    double Precio;
    bool Disponibilidad; // true si hay stock y no esta eliminado
    char Descripcion[1000];
    bool Estado;            // true = eliminado (borrado logico)
    int CantidadDisponible; // Stock
    int CantidadVendida;
};

// ---------------- COMBO (modulo de Santiago) --------------------------------
struct COMBO
{
    unsigned int CodigoCombo;
    char NombreCombo[50];
    // Solo se guardan los CODIGOS de los productos (0 = espacio vacio)
    unsigned int CodigoProducto1;
    unsigned int CodigoProducto2;
    unsigned int CodigoProducto3;
    double PrecioTotal; // Precio del combo (menor que la suma por separado)
    char Descripcion[1000];
    bool Estado; // true = eliminado
    bool Disponibilidad;
    int CantidadDisponible; // Se CALCULA con el stock de sus productos
    int CantidadVendida;
};

// ---------------- DETALLE Y PEDIDO (modulo de Ignacio) ----------------------
// Una linea del pedido: un producto o un combo, con su cantidad
struct DetallePedido
{
    int tipo;            // TIPO_PRODUCTO o TIPO_COMBO
    unsigned int codigo; // Codigo del producto o del combo
    string nombre;
    double precio; // Precio unitario al momento de vender
    int cantidad;
    double subtotal;             // precio * cantidad
    unsigned int componentes[3]; // Productos que consume UNA unidad (sirve para el stock)
};

struct Pedido
{
    int numero;
    int numeroFactura;
    string modalidad;  // "Mesa", "Autoservicio" o "Telefonico"
    int mesa;          // Solo para pedidos en mesa
    string telefono;   // Solo para pedidos telefonicos
    int codigoCliente; // Relacion con Clientes.bin
    string ci;
    string cliente;
    unsigned int celular;
    vector<DetallePedido> detalles;
    double total;
    time_t fechaHora; // Fecha y hora del sistema (<ctime>)
};

// ---------------- REPORTES --------------------------------------------------
// Un renglon de "mas vendidos"
struct ESTADISTICA
{
    unsigned int Codigo;
    char Nombre[50];
    int CantidadSuelta;   // Vendidos individualmente
    int CantidadEnCombos; // Vendidos dentro de un combo
    int CantidadTotal;    // Criterio para ordenar
    double Recaudado;     // Dinero de las ventas directas
};

struct GANANCIAS
{
    int CantidadPedidos;
    double TotalRecaudado;
    time_t FechaCalculo;
};

#endif
