#include <iostream>
#include <string>
#include <fstream>
#include <iomanip> // Para setw, left, right, setfill
using namespace std;
struct CLIENTE
{
    char CI[10];
    char RazonSocial[15];
    unsigned int Celular;
    int codigoCliente;
};

struct PRODUCTO
{
    unsigned int CodigoProducto;
    char NombreProducto [50];
    int Categoria; //(1. Hamburguesa, 2. Bebida, 3. Papas, 4. Postre, 5. Ensalada)
    int Tamaño; //(1. Pequeño, 2. Mediano, 3. Grande)
    double Precio;
    bool Disponibilidad;
    char Descripcion [1000];
    bool Estado; //(Eliminado) 
};

struct COMBO
{
    unsigned int CodigoCombo;
    char NombreCombo [50];
    PRODUCTO Producto1;
    PRODUCTO Producto2;
    PRODUCTO Producto3;
    double PrecioTotal;
    char Descripcion [1000];
    bool Estado;
};

struct PEDIDIO
{
    unsigned int NumeroPedidio;
    char CI [10];
    int TipoPedidio; //(1. Mesa, 2. Autoservicio, 3. PedidiosYa)
    FECHA Fecha;
    HORA Hora;
    int EstadoPedido; //(1. Pendiente, 2. En Preparacion, 3. Listo, 4. Entregado)
    int CantidadProductos;
    double TotalPedido;
};

struct FECHA
{
    int dia;
    int mes;
    int año;
};

struct HORA
{
    int Horas;
    int Minutos;
};

struct FACTURA
{
    unsigned int NumeroFactura;
    unsigned int NumeroPedidioAsociado;
    FECHA FechaEmision;
    int MetodoPago; //(1. Efectivo, 2. Tarjeta, 3. QR)
    char NIT [10];
};

