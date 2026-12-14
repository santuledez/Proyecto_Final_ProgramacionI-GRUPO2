#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <iomanip>
#include <cstdlib>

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
    char NombreProducto[50];
    int Categoria; // (1. Hamburguesa, 2. Bebida, 3. Papas, 4. Postre, 5. Ensalada)
    int Tamaño;    // (1. Pequeño, 2. Mediano, 3. Grande)
    double Precio;
    bool Disponibilidad;
    char Descripcion[1000];
    bool Estado; // (Eliminado)
    int CantidadDisponible;
    int CantidadVendida;
};

struct COMBO
{
    unsigned int CodigoCombo;
    char NombreCombo[50];
    // Se guardan solo los codigos de los productos (0 indica que no hay producto en ese espacio)
    unsigned int CodigoProducto1;
    unsigned int CodigoProducto2;
    unsigned int CodigoProducto3;
    double PrecioTotal;
    char Descripcion[1000];
    bool Estado; // (Eliminado)
    bool Disponibilidad;
    int CantidadDisponible;
    int CantidadVendida;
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

struct PEDIDIO
{
    unsigned int NumeroPedidio;
    char CI[10];
    int TipoPedidio; // (1. Mesa, 2. Autoservicio, 3. PedidiosYa)
    FECHA Fecha;
    HORA Hora;
    int EstadoPedido; // (1. Pendiente, 2. En Preparacion, 3. Listo, 4. Entregado)
    int CantidadProductos;
    double TotalPedido;
};

struct FACTURA
{
    unsigned int NumeroFactura;
    unsigned int NumeroPedidioAsociado;
    FECHA FechaEmision;
    int MetodoPago; // (1. Efectivo, 2. Tarjeta, 3. QR)
    char NIT[10];
};

// Busca un producto activo por codigo y devuelve si existe.
// Si se pasa un puntero a PRODUCTO, copia alli los datos encontrados.
bool BuscarProductoPorCodigo(string NombreArchivoProductos, unsigned int codigoBuscado, PRODUCTO *productoEncontrado = NULL)
{
    PRODUCTO producto;
    bool encontrado = false;

    if (codigoBuscado == 0 || NombreArchivoProductos.empty())
    {
        return false;
    }

    ifstream archivo(NombreArchivoProductos, ios::binary);
    if (archivo.good())
    {
        while (archivo.read((char*)&producto, sizeof(PRODUCTO)) && !encontrado)
        {
            if (codigoBuscado == producto.CodigoProducto && !producto.Estado)
            {
                encontrado = true;
                if (productoEncontrado != NULL)
                {
                    *productoEncontrado = producto;
                }
            }
        }
        archivo.close();
    }
    else
    {
        cout << "No es posible abrir el archivo (" << NombreArchivoProductos << ")." << endl;
        system("pause");
    }

    return encontrado;
}

// Comprueba si el codigo de un producto ya existe en el archivo (incluyendo eliminados).
bool ValidarCodigo(string NombreArchivo, unsigned int codigoBuscado)
{
    PRODUCTO producto;
    bool encontrado = false;

    ifstream archivo(NombreArchivo, ios::binary);
    if (archivo.good())
    {
        while (archivo.read((char*)&producto, sizeof(PRODUCTO)) && !encontrado)
        {
            if (codigoBuscado == producto.CodigoProducto)
            {
                encontrado = true;
            }
        }
        archivo.close();
    }
    else
    {
        cout << "No es posible abrir el archivo (" << NombreArchivo << ")." << endl;
        system("pause");
    }

    return encontrado;
}

// Comprueba si el codigo de un combo ya se encuentra registrado en el archivo de combos.
bool ValidarCodigoCombo(string NombreArchivo, unsigned int codigoBuscado)
{
    COMBO combo;
    bool encontrado = false;

    ifstream archivo(NombreArchivo, ios::binary);
    if (archivo.good())
    {
        while (archivo.read((char*)&combo, sizeof(COMBO)) && !encontrado)
        {
            if (codigoBuscado == combo.CodigoCombo)
            {
                encontrado = true;
            }
        }
        archivo.close();
    }

    return encontrado;
}

// Valida que la cantidad sea un entero mayor o igual a cero sin usar <limits>.
int ValidarCantidad(string mensaje)
{
    int cantidad = 0;
    bool datoValido = false;

    while (!datoValido)
    {
        cout << mensaje;

        if (cin >> cantidad)
        {
            if (cantidad >= 0)
            {
                cin.ignore();
                datoValido = true;
            }
            else
            {
                cout << "La cantidad no puede ser negativa." << endl;
                cin.ignore();
            }
        }
        else
        {
            cout << "Ingrese un numero entero valido." << endl;
            cin.clear();
            cin.ignore();
        }
    }

    return cantidad;
}

// La disponibilidad depende del inventario y del estado logico del registro.
void ActualizarDisponibilidad(PRODUCTO &producto)
{
    producto.Disponibilidad = (producto.CantidadDisponible > 0 && !producto.Estado);
}

void ActualizarDisponibilidad(COMBO &combo)
{
    combo.Disponibilidad = (combo.CantidadDisponible > 0 && !combo.Estado);
}

// Llena el inventario de un producto nuevo e inicializa sus ventas.
void LlenarCantidadProducto(PRODUCTO &producto)
{
    producto.CantidadDisponible = ValidarCantidad("Ingrese la cantidad disponible del producto: ");
    producto.CantidadVendida = 0;
    ActualizarDisponibilidad(producto);
}

// Llena el inventario de un combo nuevo e inicializa sus ventas.
void LlenarCantidadCombo(COMBO &combo)
{
    combo.CantidadDisponible = ValidarCantidad("Ingrese la cantidad disponible del combo: ");
    combo.CantidadVendida = 0;
    ActualizarDisponibilidad(combo);
}

// Solicita el codigo de un producto para el combo.
// Si es obligatorio (producto 1), exige un codigo > 0 existente.
// Si es opcional (producto 2 o 3), permite ingresar 0 para omitir ese producto.
unsigned int LeerCodigoProductoCombo(string NombreArchivoProductos, string etiqueta, bool obligatorio, double &precioAportado)
{
    unsigned int codigoIngresado = 0;
    bool codigoAceptado = false;
    PRODUCTO productoAux;

    precioAportado = 0.0;

    while (!codigoAceptado)
    {
        cout << etiqueta;
        if (!(cin >> codigoIngresado))
        {
            cout << "Ingrese un numero de codigo valido." << endl;
            cin.clear();
            cin.ignore();
        }
        else if (codigoIngresado == 0 && !obligatorio)
        {
            // Se ingreso 0 en un espacio opcional: no se anade producto y aporta 0 al precio.
            precioAportado = 0.0;
            codigoAceptado = true;
        }
        else if (codigoIngresado == 0 && obligatorio)
        {
            cout << "El primer producto del combo es obligatorio (codigo mayor que cero)." << endl;
        }
        else if (BuscarProductoPorCodigo(NombreArchivoProductos, codigoIngresado, &productoAux))
        {
            // Producto encontrado: se suma su precio al total del combo.
            precioAportado = productoAux.Precio;
            codigoAceptado = true;
        }
        else
        {
            cout << "No existe un producto activo con el codigo " << codigoIngresado << ". Intente nuevamente." << endl;
        }
    }

    return codigoIngresado;
}

// Calcula el precio total del combo sumando los precios actuales de los productos con codigo > 0.
double CalcularPrecioCombo(string NombreArchivoProductos, const COMBO &combo)
{
    double total = 0.0;
    PRODUCTO productoAux;

    if (combo.CodigoProducto1 != 0 && BuscarProductoPorCodigo(NombreArchivoProductos, combo.CodigoProducto1, &productoAux))
    {
        total = total + productoAux.Precio;
    }

    if (combo.CodigoProducto2 != 0 && BuscarProductoPorCodigo(NombreArchivoProductos, combo.CodigoProducto2, &productoAux))
    {
        total = total + productoAux.Precio;
    }

    if (combo.CodigoProducto3 != 0 && BuscarProductoPorCodigo(NombreArchivoProductos, combo.CodigoProducto3, &productoAux))
    {
        total = total + productoAux.Precio;
    }

    return total;
}

// Muestra en pantalla un producto asociado a un combo (o indica si fue omitido con 0).
void MostrarDetalleProductoEnCombo(string NombreArchivoProductos, unsigned int codigoProducto, int numeroEspacio)
{
    PRODUCTO productoAux;

    if (codigoProducto == 0)
    {
        cout << "\tProducto " << numeroEspacio << ": No asignado (codigo 0)" << endl;
    }
    else if (BuscarProductoPorCodigo(NombreArchivoProductos, codigoProducto, &productoAux))
    {
        cout << "\tProducto " << numeroEspacio << ": [" << productoAux.CodigoProducto << "] "
             << productoAux.NombreProducto << " - Bs. " << fixed << setprecision(2) << productoAux.Precio << endl;
    }
    else
    {
        cout << "\tProducto " << numeroEspacio << ": Codigo " << codigoProducto << " (no encontrado o inactivo)" << endl;
    }
}

// Muestra todos los datos de un combo y el detalle de sus productos codificados.
void MostrarCombo(const COMBO &combo, string NombreArchivoProductos = "")
{
    cout << "\nCOMBO: " << combo.NombreCombo << " (Codigo: " << combo.CodigoCombo << ")" << endl;
    cout << "-----------------------------------" << endl;
    MostrarDetalleProductoEnCombo(NombreArchivoProductos, combo.CodigoProducto1, 1);
    MostrarDetalleProductoEnCombo(NombreArchivoProductos, combo.CodigoProducto2, 2);
    MostrarDetalleProductoEnCombo(NombreArchivoProductos, combo.CodigoProducto3, 3);
    cout << "\tPrecio total: " << fixed << setprecision(2) << combo.PrecioTotal << endl;
    cout << "\tCantidad disponible: " << combo.CantidadDisponible << endl;
    cout << "\tCantidad vendida: " << combo.CantidadVendida << endl;
    cout << "\tDisponibilidad: " << (combo.Disponibilidad ? "Disponible" : "No Disponible") << endl;
    cout << "\tDescripcion: " << combo.Descripcion << endl;
    cout << "-----------------------------------" << endl;
}

PRODUCTO IngresarProducto(string NombreArchivo = "", unsigned int codigoIgnorar = 0)
{
    PRODUCTO producto;
    bool codigoValido = false;

    cout << "\tNUEVO PRODUCTO" << endl;
    cout << "\t==============" << endl;

    while (!codigoValido)
    {
        cout << "Ingrese el codigo del producto (mayor que cero): ";
        if (!(cin >> producto.CodigoProducto))
        {
            cout << "Ingrese un numero entero valido." << endl;
            cin.clear();
            cin.ignore();
        }
        else if (producto.CodigoProducto == 0)
        {
            cout << "El codigo debe ser mayor que cero." << endl;
        }
        else if (!NombreArchivo.empty() && producto.CodigoProducto != codigoIgnorar &&
                 ValidarCodigo(NombreArchivo, producto.CodigoProducto))
        {
            cout << "El codigo del producto ya existe. Ingrese otro." << endl;
        }
        else
        {
            codigoValido = true;
        }
    }
    cin.ignore();

    cout << "\nIngrese el nombre del Producto: ";
    cin.getline(producto.NombreProducto, 50);

    cout << "\n1. Hamburguesa" << endl;
    cout << "2. Bebida" << endl;
    cout << "3. Papas" << endl;
    cout << "4. Postre" << endl;
    cout << "5. Ensalada" << endl;
    cout << "Ingrese la categoria del producto: ";
    cin >> producto.Categoria;

    cout << "\n1. Pequeno" << endl;
    cout << "2. Mediano" << endl;
    cout << "3. Grande" << endl;
    cout << "Ingrese el tamano del producto: ";
    cin >> producto.Tamaño;

    cout << "Ingrese el precio del producto: ";
    cin >> producto.Precio;
    cin.ignore();

    cout << "\nIngrese una descripcion del producto: ";
    cin.getline(producto.Descripcion, 1000);

    producto.Estado = false;
    LlenarCantidadProducto(producto);

    return producto;
}

void AdicionarProducto(string NombreArchivo)
{
    PRODUCTO producto;
    ofstream archivo;
    archivo.open(NombreArchivo, ios::binary | ios::app);
    if (archivo.good())
    {
        producto = IngresarProducto(NombreArchivo);
        archivo.write((char*)&producto, sizeof(PRODUCTO));
        archivo.close();

        cout << "Se ha ingresado el producto correctamente." << endl;
        system("pause");
    }
    else
    {
        cout << "No es posible abrir el archivo (" << NombreArchivo << ")." << endl;
        system("pause");
    }
}

void EliminarProducto(string NombreArchivo)
{
    PRODUCTO producto;
    bool encontrado = false;
    unsigned int codigoBuscado = 0;

    fstream archivo;
    archivo.open(NombreArchivo, ios::in | ios::out | ios::binary);
    if (archivo.good())
    {
        system("cls");
        cout << "\tPRODUCTO PARA ELIMINAR" << endl;
        cout << "\t======================" << endl;
        cout << "Ingrese el código del producto a eliminar: ";
        cin >> codigoBuscado;

        while (archivo.read((char*)&producto, sizeof(PRODUCTO)) && !encontrado)
        {
            if (codigoBuscado == producto.CodigoProducto && !producto.Estado)
            {
                cout << "\nPRODUCTO ENCONTRADO: " << producto.NombreProducto << endl;
                cout << "-----------------------------------" << endl;
                cout << "\tPrecio: " << producto.Precio << endl;
                cout << "\tTamaño: " << producto.Tamaño << endl;
                cout << "\tCategoria: " << producto.Categoria << endl;
                cout << "\tDisponibilidad: " << (producto.Disponibilidad ? "Disponible" : "No Disponible") << endl;
                cout << "\tDescripcion: " << producto.Descripcion << endl;
                cout << "-----------------------------------" << endl;

                archivo.seekp(-static_cast<streamoff>(sizeof(PRODUCTO)), ios::cur);
                producto.Estado = true;
                ActualizarDisponibilidad(producto);
                archivo.write((char*)&producto, sizeof(PRODUCTO));
                cout << "Producto eliminado correctamente." << endl;
                encontrado = true;
            }
        }
        if (!encontrado)
        {
            cout << "Producto no encontrado." << endl;
        }
        system("pause");
        archivo.close();
    }
    else
    {
        cout << "No es posible abrir el archivo (" << NombreArchivo << ")." << endl;
        system("pause");
    }
}

void ModificarProducto(string NombreArchivo)
{
    PRODUCTO producto;
    bool encontrado = false;
    unsigned int codigoBuscado = 0;

    fstream archivo;
    archivo.open(NombreArchivo, ios::in | ios::out | ios::binary);
    if (archivo.good())
    {
        system("cls");
        cout << "PRODUCTO PARA MODIFICAR" << endl;
        cout << "=======================" << endl;
        cout << "Ingrese el código del producto a modificar: ";
        cin >> codigoBuscado;

        while (archivo.read((char*)&producto, sizeof(PRODUCTO)) && !encontrado)
        {
            if (codigoBuscado == producto.CodigoProducto && !producto.Estado)
            {
                cout << "\nPRODUCTO ENCONTRADO: " << producto.NombreProducto << endl;
                cout << "-----------------------------------" << endl;
                cout << "\tPrecio: " << producto.Precio << endl;
                cout << "\tTamaño: " << producto.Tamaño << endl;
                cout << "\tCategoria: " << producto.Categoria << endl;
                cout << "\tDisponibilidad: " << (producto.Disponibilidad ? "Disponible" : "No Disponible") << endl;
                cout << "\tDescripcion: " << producto.Descripcion << endl;
                cout << "-----------------------------------" << endl;

                streampos posicionRegistro = archivo.tellg() - static_cast<streamoff>(sizeof(PRODUCTO));
                unsigned int codigoOriginal = producto.CodigoProducto;
                int ventasAnteriores = producto.CantidadVendida;

                PRODUCTO productoModificado = IngresarProducto(NombreArchivo, codigoOriginal);
                productoModificado.CantidadVendida = ventasAnteriores;
                ActualizarDisponibilidad(productoModificado);

                archivo.clear();
                archivo.seekp(posicionRegistro);
                archivo.write((char*)&productoModificado, sizeof(PRODUCTO));
                archivo.flush();
                cout << "Producto modificado correctamente." << endl;
                encontrado = true;
            }
        }
        if (!encontrado)
        {
            cout << "Producto no encontrado." << endl;
        }
        system("pause");
        archivo.close();
    }
    else
    {
        cout << "No es posible abrir el archivo (" << NombreArchivo << ")." << endl;
        system("pause");
    }
}

// Llena los campos de un COMBO almacenando codigos de producto en vez de estructuras PRODUCTO completas.
COMBO IngresarCombo(string NombreArchivo, string NombreArchivoProductos = "", unsigned int codigoIgnorar = 0)
{
    COMBO combo;
    bool codigoComboValido = false;
    double precio1 = 0.0;
    double precio2 = 0.0;
    double precio3 = 0.0;

    combo.CodigoProducto1 = 0;
    combo.CodigoProducto2 = 0;
    combo.CodigoProducto3 = 0;
    combo.PrecioTotal = 0.0;

    cout << "\tNUEVO COMBO" << endl;
    cout << "\t=========== " << endl;

    // Valida el codigo del combo evitando duplicados y permitiendo conservar el actual al modificar.
    while (!codigoComboValido)
    {
        cout << "Ingrese el codigo del combo (mayor que cero): ";
        if (!(cin >> combo.CodigoCombo))
        {
            cout << "Ingrese un numero entero valido." << endl;
            cin.clear();
            cin.ignore();
        }
        else if (combo.CodigoCombo == 0)
        {
            cout << "El codigo debe ser mayor que cero." << endl;
        }
        else if (codigoIgnorar != 0 && combo.CodigoCombo == codigoIgnorar)
        {
            codigoComboValido = true;
        }
        else if (ValidarCodigoCombo(NombreArchivo, combo.CodigoCombo))
        {
            cout << "El codigo del combo ya existe. Ingrese otro codigo." << endl;
        }
        else
        {
            codigoComboValido = true;
        }
    }
    cin.ignore();

    cout << "\nIngrese el nombre del Combo: ";
    cin.getline(combo.NombreCombo, 50);

    // Ingreso de codigos de productos: el 1 es obligatorio; el 2 y 3 aceptan 0 si el combo tiene menos productos.
    cout << "\nIngrese los codigos de los productos del combo (ingrese 0 si no aplica en producto 2 o 3):" << endl;
    combo.CodigoProducto1 = LeerCodigoProductoCombo(NombreArchivoProductos, "Codigo del Producto 1 (obligatorio): ", true, precio1);
    combo.CodigoProducto2 = LeerCodigoProductoCombo(NombreArchivoProductos, "Codigo del Producto 2 (0 para omitir): ", false, precio2);

    if (combo.CodigoProducto2 == 0)
    {
        // Si no se anade producto 2, tampoco se anade producto 3 para mantener el combo de 1 o 2 productos.
        combo.CodigoProducto3 = 0;
        precio3 = 0.0;
    }
    else
    {
        combo.CodigoProducto3 = LeerCodigoProductoCombo(NombreArchivoProductos, "Codigo del Producto 3 (0 para omitir): ", false, precio3);
    }

    // Suma solo los precios de los productos efectivamente asignados (codigo != 0).
    combo.PrecioTotal = precio1 + precio2 + precio3;

    cin.ignore();
    cout << "\nIngrese una descripcion del combo: ";
    cin.getline(combo.Descripcion, 1000);

    combo.Estado = false;
    LlenarCantidadCombo(combo);

    return combo;
}

// Agrega un nuevo combo al archivo binario de combos.
void AdicionarCombos(string NombreArchivo, string NombreArchivoProductos = "")
{
    COMBO combo;

    combo = IngresarCombo(NombreArchivo, NombreArchivoProductos);

    ofstream archivo(NombreArchivo, ios::binary | ios::app);
    if (archivo.good())
    {
        archivo.write((char*)&combo, sizeof(COMBO));
        archivo.close();

        cout << "Se ha ingresado el combo correctamente." << endl;
        system("pause");
    }
    else
    {
        cout << "No es posible abrir el archivo (" << NombreArchivo << ")." << endl;
        system("pause");
    }
}

// Elimina un combo de manera logica, sin borrar fisicamente el registro.
void EliminarCombos(string NombreArchivo, string NombreArchivoProductos = "")
{
    COMBO combo;
    bool encontrado = false;
    unsigned int codigoBuscado = 0;

    fstream archivo(NombreArchivo, ios::in | ios::out | ios::binary);
    if (archivo.good())
    {
        system("cls");
        cout << "\tCOMBO PARA ELIMINAR" << endl;
        cout << "\t===================" << endl;
        cout << "Ingrese el codigo del combo a eliminar: ";
        cin >> codigoBuscado;

        while (archivo.read((char*)&combo, sizeof(COMBO)) && !encontrado)
        {
            if (codigoBuscado == combo.CodigoCombo && !combo.Estado)
            {
                MostrarCombo(combo, NombreArchivoProductos);

                // Retrocede un registro para sobrescribir su estado logico como eliminado.
                streampos posicionRegistro = archivo.tellg() - static_cast<streamoff>(sizeof(COMBO));
                combo.Estado = true;
                ActualizarDisponibilidad(combo);

                archivo.clear();
                archivo.seekp(posicionRegistro);
                archivo.write((char*)&combo, sizeof(COMBO));
                archivo.flush();

                encontrado = true;
                cout << "Combo eliminado correctamente." << endl;
            }
        }

        if (!encontrado)
        {
            cout << "Combo no encontrado o ya eliminado." << endl;
        }

        archivo.close();
        system("pause");
    }
    else
    {
        cout << "No es posible abrir el archivo (" << NombreArchivo << ")." << endl;
        system("pause");
    }
}

// Modifica los datos de un combo conservando su cantidad historica de ventas.
void ModificarCombos(string NombreArchivo, string NombreArchivoProductos = "")
{
    COMBO combo;
    bool encontrado = false;
    unsigned int codigoBuscado = 0;

    fstream archivo(NombreArchivo, ios::in | ios::out | ios::binary);
    if (archivo.good())
    {
        system("cls");
        cout << "\tCOMBO PARA MODIFICAR" << endl;
        cout << "\t====================" << endl;
        cout << "Ingrese el codigo del combo a modificar: ";
        cin >> codigoBuscado;

        while (archivo.read((char*)&combo, sizeof(COMBO)) && !encontrado)
        {
            if (codigoBuscado == combo.CodigoCombo && !combo.Estado)
            {
                MostrarCombo(combo, NombreArchivoProductos);
                encontrado = true;

                streampos posicionRegistro = archivo.tellg() - static_cast<streamoff>(sizeof(COMBO));
                int ventasAnteriores = combo.CantidadVendida;

                COMBO comboModificado = IngresarCombo(NombreArchivo, NombreArchivoProductos, codigoBuscado);

                // Conserva las ventas acumuladas y recalcula disponibilidad segun el nuevo inventario.
                comboModificado.CantidadVendida = ventasAnteriores;
                ActualizarDisponibilidad(comboModificado);

                archivo.clear();
                archivo.seekp(posicionRegistro);
                archivo.write((char*)&comboModificado, sizeof(COMBO));
                archivo.flush();

                cout << "Combo modificado correctamente." << endl;
            }
        }

        if (!encontrado)
        {
            cout << "Combo no encontrado o ya eliminado." << endl;
        }

        archivo.close();
        system("pause");
    }
    else
    {
        cout << "No es posible abrir el archivo (" << NombreArchivo << ")." << endl;
        system("pause");
    }
}