/* ############################################################################
   ##                     *** ARCHIVO NUEVO: Utilidades.h ***                ##
   ############################################################################
   POR QUE EXISTE:
   Los tres modulos necesitan leer datos, limpiar pantalla y pausar. Si cada uno
   tuviera su propia funcion habria nombres repetidos y errores de compilacion.

   COMO FUNCIONA:
   TODO se lee linea por linea con getline. Asi nunca queda un ENTER "guardado"
   en cin (el error tipico al mezclar cin >> con getline). Para convertir texto
   a numero se usa stringstream.
   ############################################################################ */

#ifndef UTILIDADES_H
#define UTILIDADES_H

#include <iostream>
#include <cstdlib>
#include <string>
#include <sstream>
#include <ctime>

using namespace std;

// Limpia la consola (cls en Windows, clear en Linux/Mac)
void limpiarPantalla()
{
    system("clear");
    system("cls");
}

// Muestra un mensaje y devuelve la linea completa que escribe el usuario
string leerLinea(string mensaje)
{
    string linea;
    cout << mensaje;
    if (!getline(cin, linea)) // Si se cierra la entrada, salimos para no hacer un ciclo infinito
    {
        exit(0);
    }
    if (!linea.empty() && linea[linea.size() - 1] == '\r') // Quita el retorno de carro
    {
        linea.erase(linea.size() - 1);
    }
    return linea;
}

// Detiene el programa hasta que se presione ENTER
void pausar()
{
    leerLinea("\nPresione ENTER para continuar...");
}

// Exige un texto que no este vacio ni tenga solo espacios
string leerTextoObligatorio(string mensaje)
{
    string texto;
    bool tieneLetras = false;

    while (!tieneLetras)
    { // Mientras NO tenga letras válidas
        texto = leerLinea(mensaje);

        // Revisamos carácter por carácter
        for (int i = 0; i < texto.length(); i++)
        {
            if (texto[i] != ' ')
            {
                tieneLetras = true; // Encontramos algo diferente a un espacio
            }
        }

        if (!tieneLetras)
        {
            cout << "Este dato es obligatorio." << endl;
        }
    }
    return texto;
}

// Intenta convertir un texto a entero. Devuelve false si hay letras u otros caracteres
bool convertirAEntero(string linea, int &numero)
{
    stringstream conversor(linea);
    char sobra;
    return (conversor >> numero) && !(conversor >> sobra);
}

// Lee un entero dentro del rango [minimo, maximo]; repite hasta que sea valido
int leerEntero(string mensaje, int minimo, int maximo)
{
    int numero = 0;
    while (true)
    {
        if (convertirAEntero(leerLinea(mensaje), numero) && numero >= minimo && numero <= maximo)
        {
            return numero;
        }
        cout << "Dato no valido. Ingrese un entero entre " << minimo << " y " << maximo << "." << endl;
    }
}

// Lee un numero con decimales dentro del rango (acepta coma o punto)
double leerDecimal(string mensaje, double minimo, double maximo)
{
    while (true)
    {
        string linea = leerLinea(mensaje);
        for (unsigned int i = 0; i < linea.size(); i++)
        {
            if (linea[i] == ',')
                linea[i] = '.'; // 12,50 -> 12.50
        }
        stringstream conversor(linea);
        double numero;
        char sobra;
        if ((conversor >> numero) && !(conversor >> sobra) && numero >= minimo && numero <= maximo)
        {
            return numero;
        }
        cout << "Monto no valido. Ingrese un numero mayor o igual a " << minimo << "." << endl;
    }
}

// Copia un string dentro de un arreglo char, cortando si no cabe
void copiarTexto(char destino[], int tamano, string origen)
{
    int i = 0;
    while (i < tamano - 1 && i < (int)origen.size())
    {
        destino[i] = origen[i];
        i++;
    }
    destino[i] = '\0'; // Toda cadena char debe terminar en '\0'
}

// Convierte un time_t a texto dia/mes/anio hora:minuto:segundo
string formatearFecha(time_t momento)
{
    char texto[30];
    strftime(texto, sizeof(texto), "%d/%m/%Y %H:%M:%S", localtime(&momento));
    return texto;
}

#endif