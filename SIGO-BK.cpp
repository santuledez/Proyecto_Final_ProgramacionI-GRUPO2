/* ============================================================================
   SIGO-BK - Sistema Integrado de Gestion Comercial para Burger King
   Programa principal. Es el UNICO archivo que se compila:
        g++ -std=c++11 SIGO-BK.cpp -o SIGO-BK
   ============================================================================ */
#include <iostream>
#include <cstdlib>

#include "Estructuras.h" // *** ARCHIVO NUEVO: structs unificados ***
#include "Utilidades.h"  // *** ARCHIVO NUEVO: funciones de apoyo compartidas ***
#include "Santiago.h"    // Productos, combos y reportes de ventas
#include "Ignacio.h"     // Pedidos y facturacion
#include "Giuliana.h"    // Clientes y menus
void mostrarLogo();

int main()
{
    bool continuar = true;
    while (continuar)
    {
        continuar = MenuPrincipal();
    }
    mostrarLogo();
    return 0;
}

void mostrarLogo()
{
    cout << "========================================" << endl;
    cout << "             o      o      o            " << endl;
    cout << "            / \\    / \\    / \\           " << endl;
    cout << "           /   \\  /   \\  /   \\          " << endl;
    cout << "          |  o  \\/  o  \\/  o  |         " << endl;
    cout << "          |___________________|         " << endl;
    cout << "          [===================]         " << endl;
    cout << "                                        " << endl;
    cout << "              BURGER KING               " << endl;
    cout << "========================================" << endl;
}