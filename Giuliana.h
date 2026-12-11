#include <iostream>
#include <cstdlib>
#include <string>
#include <sstream>

using namespace std;

bool MenuPrincipal();

int main()
{
    system("cls");
    bool salir = true;
    while (salir)
    {
        salir = MenuPrincipal();
    }
}

bool MenuPrincipal()
{
    int opcion;
    while (true)
    {
        cout << "\nMenu: " << endl;
        cout << "1. Adicionar Producto" << endl;
        cout << "2. Eliminar Producto" << endl;
        cout << "3. Modificar Producto" << endl;
        cout << "4. Gestión de Pedidos" << endl;
        cout << "5. Reportes Estadísticos" << endl;
        cout << "0. Salir" << endl;
        cout << "\nIngrese una opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion)
        {
        case 0:
            cout << "Salio del sistema.";
            return false;
        case 1:
            AdicionarProducto(texto);
            return true;
        case 2:
            EliminarProducto(texto);
            return true;
        case 3:
            ModificarProducto(texto);
            return true;
        case 4:
            GestionarPedidos(texto);
            return true;
        case 5:
            ReportesEstadisticos(texto);
            return true;
        default:
            cout << "Ingrese una opcion valida." << endl;
            break;
        }
    }
}