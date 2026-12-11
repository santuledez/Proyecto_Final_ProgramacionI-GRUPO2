#include <iostream>
#include <string>
#include <fstream>
#include <iomanip> // Para setw, left, right, setfill
#include <limits>  // Para limpiar el buffer cuando se ingresan datos incorrectos.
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
    int CantidadDisponible;
    int CantidadVendida;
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
    bool Estado; //(Eliminado)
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
    char CI [10];
    int TipoPedidio; //(1. Mesa, 2. Autoservicio, 3. PedidiosYa)
    FECHA Fecha;
    HORA Hora;
    int EstadoPedido; //(1. Pendiente, 2. En Preparacion, 3. Listo, 4. Entregado)
    int CantidadProductos;
    double TotalPedido;
};

struct FACTURA
{
    unsigned int NumeroFactura;
    unsigned int NumeroPedidioAsociado;
    FECHA FechaEmision;
    int MetodoPago; //(1. Efectivo, 2. Tarjeta, 3. QR)
    char NIT [10];
};

bool ValidarCodigo(string NombreArchivo, unsigned int codigoBuscado)
{
    PRODUCTO producto;
    bool encontrado = false;

    // Se abre el archivo de productos en modo binario para buscar el codigo.
    ifstream archivo(NombreArchivo, ios::binary);
    if (archivo.good())
    {
        while (archivo.read((char*)&producto, sizeof(PRODUCTO)))
        {
            if (codigoBuscado == producto.CodigoProducto)
            {
                encontrado = true;
                break;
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

// Comprueba si el codigo de un combo ya se encuentra registrado.
// Esta funcion lee registros COMBO, no PRODUCTO.
bool ValidarCodigoCombo(string NombreArchivo, unsigned int codigoBuscado)
{
    COMBO combo;
    bool encontrado = false;

    ifstream archivo(NombreArchivo, ios::binary);
    if (archivo.good())
    {
        while (archivo.read((char*)&combo, sizeof(COMBO)))
        {
            // Se comprueban tambien los registros eliminados para evitar codigos repetidos.
            if (codigoBuscado == combo.CodigoCombo)
            {
                encontrado = true;
                break;
            }
        }
        archivo.close();
    }

    // Si el archivo aun no existe, no hay codigos registrados.
    return encontrado;
}

// Valida que la cantidad sea un entero mayor o igual a cero.
// Se utiliza para el inventario inicial de productos y combos.
int ValidarCantidad(string mensaje)
{
    int cantidad;

    while (true)
    {
        cout << mensaje;

        if (cin >> cantidad)
        {
            if (cantidad >= 0)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return cantidad;
            }

            cout << "La cantidad no puede ser negativa." << endl;
        }
        else
        {
            cout << "Ingrese un numero entero valido." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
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

PRODUCTO IngresarProducto(string NombreArchivo = "", unsigned int codigoIgnorar = 0)
{
    PRODUCTO producto;
    cout << "\tNUEVO PRODUCTO" << endl;
    cout << "\t==============" << endl;
    do
    {
        cout << "Ingrese el codigo del producto (mayor que cero): ";
        cin >> producto.CodigoProducto;
        if (producto.CodigoProducto == 0)
        {
            cout << "El codigo debe ser mayor que cero." << endl;
        }
    } while (producto.CodigoProducto == 0);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Si se proporciona un archivo, se verifica que el codigo no este registrado.
    // codigoIgnorar permite conservar el codigo actual cuando se modifica un producto.
    if (!NombreArchivo.empty() && producto.CodigoProducto != codigoIgnorar &&
        ValidarCodigo(NombreArchivo, producto.CodigoProducto))
    {
        cout << "El codigo del producto ya existe." << endl;
        system("pause");
        return IngresarProducto(NombreArchivo, codigoIgnorar);
    }
    else
    {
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
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nIngrese una descripcion del producto: ";
        cin.getline(producto.Descripcion, 1000);

        producto.Estado = false;
        LlenarCantidadProducto(producto);

        return producto;
    }
}

void AdicionarProducto(string NombreArchivo)
{
    PRODUCTO producto;
    // 1. Abrir el archivo binario
    ofstream archivo;
    archivo.open(NombreArchivo, ios::binary|ios::app);
    if (archivo.good())
    {
        producto = IngresarProducto(NombreArchivo);

        // 2. Guardar los datos
        archivo.write((char*)&producto, sizeof(PRODUCTO));

        // 3. Cerrar el archivo binario
        archivo.close();

        cout << "Se ha ingresado el producto correctamente." << endl;
        system("pause");
    }
    else
    {
        cout << "No es posible abrir el archivo (" << NombreArchivo << ")."  << endl;
        system("pause");
    }    
}


void EliminarProducto(string NombreArchivo)
{
    PRODUCTO producto;
    bool encontrado = false;
    unsigned int codigoBuscado = 0;
    
    // 1. Abrir el archivo para lectura y escritura utilizar el fstream y los parámetros ios::in | ios::out 
    fstream archivo;
    archivo.open(NombreArchivo, ios::in | ios::out | ios::binary);
    if (archivo.good())
    {
        // 2. Buscar el producto a eliminar
        system("cls");
        cout << "\tPRODUCTO PARA ELIMINAR" << endl;
        cout << "\t======================" << endl;
        cout << "Ingrese el código del producto a eliminar: ";
        cin >> codigoBuscado;
        while (archivo.read((char*)&producto, sizeof(PRODUCTO)))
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
                encontrado = true;
                // Mover el puntero de escritura al inicio del registro encontrado
                archivo.seekp(-static_cast<streamoff>(sizeof(PRODUCTO)), ios::cur);
                // Estado = true indica que el producto fue eliminado logicamente.
                producto.Estado = true;
                ActualizarDisponibilidad(producto);
                // Escribir los nuevos datos en el archivo binario
                archivo.write((char*)&producto, sizeof(PRODUCTO));
                cout << "Producto eliminado correctamente." << endl;
                encontrado = true;
                break;
            }
        }
        if (!encontrado)
        {
            cout << "Producto no encontrado." << endl;
        }
        system("pause");
        // 3. Cerrar el archivo
        archivo.close();
    }
    else
    {
        cout << "No es posible abrir el archivo (" << NombreArchivo << ")."  << endl;
        system("pause");
    }
}

void ModificarProducto(string NombreArchivo)
{
    PRODUCTO producto;
    bool encontrado = false;
    unsigned int codigoBuscado = 0;
    
    // 1. Abrir el archivo para lectura y escritura utilizar el fstream y los parámetros ios::in | ios::out 
    fstream archivo;
    archivo.open(NombreArchivo, ios::in | ios::out | ios::binary);
    if (archivo.good())
    {
        // 2. Buscar el producto a modificar
        system("cls");
        cout << "PRODUCTO PARA MODIFICAR" << endl;
        cout << "=======================" << endl;
        cout << "Ingrese el código del producto a modificar: ";
        cin >> codigoBuscado;
        while (archivo.read((char*)&producto, sizeof(PRODUCTO)))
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
                encontrado = true;

                // Se conserva la posicion del registro y la cantidad historica vendida.
                streampos posicionRegistro = archivo.tellg() - static_cast<streamoff>(sizeof(PRODUCTO));
                unsigned int codigoOriginal = producto.CodigoProducto;
                int ventasAnteriores = producto.CantidadVendida;

                // Se permiten mantener el codigo original o ingresar uno nuevo no repetido.
                PRODUCTO productoModificado = IngresarProducto(NombreArchivo, codigoOriginal);
                productoModificado.CantidadVendida = ventasAnteriores;
                ActualizarDisponibilidad(productoModificado);

                archivo.clear();
                archivo.seekp(posicionRegistro);
                archivo.write((char*)&productoModificado, sizeof(PRODUCTO));
                archivo.flush();
                cout << "Producto modificado correctamente." << endl;
                break;
            }
        }
        if (!encontrado)
        {
            cout << "Producto no encontrado." << endl;
        }
        system("pause");
        // 3. Cerrar el archivo
        archivo.close();
    }
    else
    {
        cout << "No es posible abrir el archivo (" << NombreArchivo << ")."  << endl;
        system("pause");
    }
}

COMBO IngresarCombo(string NombreArchivo, string NombreArchivoProductos = "", unsigned int codigoIgnorar = 0)
{
    COMBO combo;
    cout << "\tNUEVO COMBO" << endl;
    cout << "\t=========== " << endl;

    // Se valida el codigo contra el archivo de COMBOS.
    // codigoIgnorar permite conservar el codigo del combo que se esta modificando.
    do
    {
        cout << "Ingrese el codigo del combo (mayor que cero): ";
        cin >> combo.CodigoCombo;

        if (combo.CodigoCombo == 0)
        {
            cout << "El codigo debe ser mayor que cero." << endl;
            continue;
        }

        if (codigoIgnorar != 0 && combo.CodigoCombo == codigoIgnorar)
        {
            break;
        }

        if (ValidarCodigoCombo(NombreArchivo, combo.CodigoCombo))
        {
            cout << "El codigo del combo ya existe. Ingrese otro codigo." << endl;
        }
        else
        {
            break;
        }
    } while (true);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nIngrese el nombre del Combo: ";
    cin.getline(combo.NombreCombo, 50);

    cout << "\nIngrese los productos del combo:" << endl;
    combo.Producto1 = IngresarProducto(NombreArchivoProductos);
    combo.Producto2 = IngresarProducto(NombreArchivoProductos);
    combo.Producto3 = IngresarProducto(NombreArchivoProductos);

    // El precio del combo se calcula sumando los precios de sus tres productos.
    combo.PrecioTotal = combo.Producto1.Precio + combo.Producto2.Precio + combo.Producto3.Precio;

    cout << "\nIngrese una descripcion del combo: ";
    cin.getline(combo.Descripcion, 1000);

    combo.Estado = false;
    LlenarCantidadCombo(combo);

    return combo;
}

void AdicionarCombos(string NombreArchivo, string NombreArchivoProductos = "")
{
    COMBO combo;

    // Primero se ingresan y validan los datos del combo.
    combo = IngresarCombo(NombreArchivo, NombreArchivoProductos);

    // Luego se abre el archivo binario para agregar el nuevo registro.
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
void EliminarCombos(string NombreArchivo)
{
    COMBO combo;
    bool encontrado = false;
    unsigned int codigoBuscado = 0;

    // Se abre el archivo para lectura y escritura en formato binario.
    fstream archivo(NombreArchivo, ios::in | ios::out | ios::binary);
    if (archivo.good())
    {
        system("cls");
        cout << "\tCOMBO PARA ELIMINAR" << endl;
        cout << "\t===================" << endl;
        cout << "Ingrese el codigo del combo a eliminar: ";
        cin >> codigoBuscado;

        while (archivo.read((char*)&combo, sizeof(COMBO)))
        {
            if (codigoBuscado == combo.CodigoCombo && !combo.Estado)
            {
                cout << "\nCOMBO ENCONTRADO: " << combo.NombreCombo << endl;
                cout << "-----------------------------------" << endl;
                cout << "\tPrecio total: " << combo.PrecioTotal << endl;
                cout << "\tCantidad disponible: " << combo.CantidadDisponible << endl;
                cout << "\tCantidad vendida: " << combo.CantidadVendida << endl;
                cout << "\tDisponibilidad: " << (combo.Disponibilidad ? "Disponible" : "No Disponible") << endl;
                cout << "\tDescripcion: " << combo.Descripcion << endl;
                cout << "-----------------------------------" << endl;

                // tellg() indica el final del registro leido; se retrocede un registro.
                streampos posicionRegistro = archivo.tellg() - static_cast<streamoff>(sizeof(COMBO));
                combo.Estado = true;
                ActualizarDisponibilidad(combo);

                // Se limpia el estado del flujo y se posiciona el puntero de escritura.
                archivo.clear();
                archivo.seekp(posicionRegistro);
                archivo.write((char*)&combo, sizeof(COMBO));
                archivo.flush();

                encontrado = true;
                cout << "Combo eliminado correctamente." << endl;
                break;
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

    // Se abre el archivo para lectura y escritura en formato binario.
    fstream archivo(NombreArchivo, ios::in | ios::out | ios::binary);
    if (archivo.good())
    {
        system("cls");
        cout << "\tCOMBO PARA MODIFICAR" << endl;
        cout << "\t====================" << endl;
        cout << "Ingrese el codigo del combo a modificar: ";
        cin >> codigoBuscado;

        while (archivo.read((char*)&combo, sizeof(COMBO)))
        {
            if (codigoBuscado == combo.CodigoCombo && !combo.Estado)
            {
                cout << "\nCOMBO ENCONTRADO: " << combo.NombreCombo << endl;
                cout << "-----------------------------------" << endl;
                cout << "\tPrecio total: " << combo.PrecioTotal << endl;
                cout << "\tCantidad disponible: " << combo.CantidadDisponible << endl;
                cout << "\tCantidad vendida: " << combo.CantidadVendida << endl;
                cout << "\tDisponibilidad: " << (combo.Disponibilidad ? "Disponible" : "No Disponible") << endl;
                cout << "\tDescripcion: " << combo.Descripcion << endl;
                cout << "-----------------------------------" << endl;

                encontrado = true;

                // Se guarda la posicion del registro para sobrescribirlo despues.
                streampos posicionRegistro = archivo.tellg() - static_cast<streamoff>(sizeof(COMBO));
                int ventasAnteriores = combo.CantidadVendida;

                // Se vuelven a ingresar los datos. El codigo actual se permite conservar.
                COMBO comboModificado = IngresarCombo(NombreArchivo, NombreArchivoProductos, codigoBuscado);

                // Las ventas acumuladas no deben reiniciarse al modificar el combo.
                comboModificado.CantidadVendida = ventasAnteriores;
                ActualizarDisponibilidad(comboModificado);

                archivo.clear();
                archivo.seekp(posicionRegistro);
                archivo.write((char*)&comboModificado, sizeof(COMBO));
                archivo.flush();

                cout << "Combo modificado correctamente." << endl;
                break;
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
