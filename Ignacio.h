/* ============================================================================
   SIGO-BK - Ignacio.h
   Integrante 3: Ignacio Franichevich Cadima
   Pedidos (Pedidos.bin), ganancias (GananciasTotales.bin) y facturacion.
   ============================================================================ */

#ifndef IGNACIO_H
#define IGNACIO_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <ctime>

#include "Estructuras.h" // *** ARCHIVO NUEVO: structs compartidos y nombres de archivos ***
#include "Utilidades.h"  // *** ARCHIVO NUEVO: lectura de datos, pausa y limpieza de pantalla ***
#include "Santiago.h"    // Para consultar y descontar stock

using namespace std;

/* ======================= ARCHIVO Pedidos.bin ============================= */

// Un string no tiene tamano fijo: primero se guarda su longitud y luego sus letras
void guardarTexto(ofstream &archivo, string texto)
{
    int longitud = texto.size();
    archivo.write((char *)&longitud, sizeof(longitud));
    archivo.write(texto.c_str(), longitud);
}

// Operacion inversa de guardarTexto: lee la longitud y luego las letras
string leerTexto(ifstream &archivo)
{
    int longitud = 0;
    archivo.read((char *)&longitud, sizeof(longitud));
    if (!archivo || longitud < 0 || longitud > 10000)
    {
        return "";
    }

    string texto(longitud, ' ');
    if (longitud > 0)
    {
        archivo.read(&texto[0], longitud);
    }
    return texto;
}

// Agrega un pedido completo al final del historial
bool guardarPedido(Pedido &p)
{
    ofstream archivo(ARCHIVO_PEDIDOS, ios::binary | ios::app);
    if (!archivo)
    {
        return false;
    }

    archivo.write((char *)&p.numero, sizeof(p.numero));
    archivo.write((char *)&p.numeroFactura, sizeof(p.numeroFactura));
    guardarTexto(archivo, p.modalidad);
    archivo.write((char *)&p.mesa, sizeof(p.mesa));
    guardarTexto(archivo, p.telefono);
    archivo.write((char *)&p.codigoCliente, sizeof(p.codigoCliente));
    guardarTexto(archivo, p.ci);
    guardarTexto(archivo, p.cliente);
    archivo.write((char *)&p.celular, sizeof(p.celular));
    archivo.write((char *)&p.fechaHora, sizeof(p.fechaHora));

    int cantidadDetalles = p.detalles.size();
    archivo.write((char *)&cantidadDetalles, sizeof(cantidadDetalles));
    for (int i = 0; i < cantidadDetalles; i++)
    {
        const DetallePedido &d = p.detalles[i];
        archivo.write((char *)&d.tipo, sizeof(d.tipo));
        archivo.write((char *)&d.codigo, sizeof(d.codigo));
        guardarTexto(archivo, d.nombre);
        archivo.write((char *)&d.precio, sizeof(d.precio));
        archivo.write((char *)&d.cantidad, sizeof(d.cantidad));
        archivo.write((char *)&d.subtotal, sizeof(d.subtotal));
        archivo.write((char *)d.componentes, sizeof(d.componentes));
    }
    archivo.write((char *)&p.total, sizeof(p.total));
    return archivo.good();
}

// Lee todo el historial. Se lee en el MISMO orden en que se escribio
vector<Pedido> cargarPedidos()
{
    vector<Pedido> lista;
    ifstream archivo(ARCHIVO_PEDIDOS, ios::binary);
    bool seguirLeyendo = true;

    while (seguirLeyendo)
    {
        Pedido p;

        // 1. Intentamos leer el primer dato. Si llega al fin del archivo, apagamos la bandera.
        if (!archivo.read((char *)&p.numero, sizeof(p.numero)))
        {
            seguirLeyendo = false;
        }
        else
        {
            // 2. Si sí leyó el número, leemos el resto de los datos del pedido
            archivo.read((char *)&p.numeroFactura, sizeof(p.numeroFactura));
            p.modalidad = leerTexto(archivo);
            archivo.read((char *)&p.mesa, sizeof(p.mesa));
            p.telefono = leerTexto(archivo);
            archivo.read((char *)&p.codigoCliente, sizeof(p.codigoCliente));
            p.ci = leerTexto(archivo);
            p.cliente = leerTexto(archivo);
            archivo.read((char *)&p.celular, sizeof(p.celular));
            archivo.read((char *)&p.fechaHora, sizeof(p.fechaHora));

            int cantidadDetalles = 0;
            archivo.read((char *)&cantidadDetalles, sizeof(cantidadDetalles));

            // 3. Verificamos que la cantidad de detalles sea válida antes de entrar al for
            if (!archivo || cantidadDetalles < 0 || cantidadDetalles > 1000)
            {
                seguirLeyendo = false;
            }
            else
            {
                for (int i = 0; i < cantidadDetalles; i++)
                {
                    DetallePedido d;
                    archivo.read((char *)&d.tipo, sizeof(d.tipo));
                    archivo.read((char *)&d.codigo, sizeof(d.codigo));
                    d.nombre = leerTexto(archivo);
                    archivo.read((char *)&d.precio, sizeof(d.precio));
                    archivo.read((char *)&d.cantidad, sizeof(d.cantidad));
                    archivo.read((char *)&d.subtotal, sizeof(d.subtotal));
                    archivo.read((char *)d.componentes, sizeof(d.componentes));
                    p.detalles.push_back(d);
                }

                archivo.read((char *)&p.total, sizeof(p.total));

                // 4. Si el registro está completo y el archivo no falló, lo guardamos en la lista
                if (!archivo)
                {
                    seguirLeyendo = false;
                }
                else
                {
                    lista.push_back(p);
                }
            }
        }
    }
    return lista;
}

// El numero continua desde el ultimo guardado (no se repite al reabrir el programa)
int siguienteNumeroPedido()
{
    vector<Pedido> pedidos = cargarPedidos();
    int mayor = 0;
    for (size_t i = 0; i < pedidos.size(); i++)
    {
        if (pedidos[i].numero > mayor)
            mayor = pedidos[i].numero;
    }
    return mayor + 1;
}

// Consulta historica de los pedidos de un cliente
void consultarPedidos(int codigoCliente)
{
    vector<Pedido> pedidos = cargarPedidos();
    int encontrados = 0;

    for (int i = 0; i < pedidos.size(); i++)
    {
        if (pedidos[i].codigoCliente == codigoCliente)
        {
            encontrados++;
            cout << "\nPedido Nro: " << pedidos[i].numero << "  |  Factura: " << pedidos[i].numeroFactura << "  |  " << pedidos[i].modalidad << "  |  " << formatearFecha(pedidos[i].fechaHora) << endl;

            for (unsigned int j = 0; j < pedidos[i].detalles.size(); j++)
            {
                cout << "   " << pedidos[i].detalles[j].cantidad << " x " << pedidos[i].detalles[j].nombre << " = Bs. " << fixed << setprecision(2) << pedidos[i].detalles[j].subtotal << endl;
            }

            cout << "   TOTAL: Bs. " << fixed << setprecision(2) << pedidos[i].total << endl;
        }
    }
    if (encontrados == 0)
    {
        cout << "Ese cliente no tiene pedidos." << endl;
    }
}

/* ======================= PEDIDO EN CURSO ================================= */

// Paso inicial: tipo de pedido. Devuelve false si se elige volver
bool crearPedido(Pedido &p)
{
    limpiarPantalla();
    cout << "--- TIPO DE PEDIDO ---" << endl;
    cout << "1. En mesa\n2. Autoservicio\n3. Via telefonica\n0. Volver al Menu Principal" << endl;
    int tipo = leerEntero("Seleccione: ", 0, 3);
    if (tipo == 0)
    {
        return false;
    }

    p = Pedido(); // Pedido vacio, todo en cero
    if (tipo == 1)
    {
        p.modalidad = "Mesa";
        p.mesa = leerEntero("Numero de mesa: ", 1, 500);
    }
    else if (tipo == 2)
    {
        p.modalidad = "Autoservicio";
    }
    else
    {
        p.modalidad = "Telefonico";
        ostringstream numero;
        numero << leerEntero("Numero de telefono: ", 1000000, 999999999);
        p.telefono = numero.str();
    }
    return true;
}

// Unidades de un producto ya apartadas por el pedido (sueltas y dentro de combos)
int unidadesReservadas(const Pedido &p, unsigned int codigoProducto)
{
    int total = 0;
    for (int i = 0; i < p.detalles.size(); i++)
    {
        for (int k = 0; k < 3; k++)
        {
            if (p.detalles[i].componentes[k] == codigoProducto)
            {
                total += p.detalles[i].cantidad;
            }
        }
    }
    return total;
}

// Copia de los productos con el stock que queda LIBRE (todavia no se toca el archivo)
vector<PRODUCTO> productosConStockLibre(Pedido &p)
{
    vector<PRODUCTO> productos = CargarProductos(ARCHIVO_PRODUCTOS);
    for (int i = 0; i < productos.size(); i++)
    {
        productos[i].CantidadDisponible -= unidadesReservadas(p, productos[i].CodigoProducto);
    }
    return productos;
}

// Si el item ya estaba en el pedido se suma la cantidad; si no, se agrega
void agregarDetalle(Pedido &p, DetallePedido nuevo)
{
    bool repetido = false;
    for (int i = 0; i < p.detalles.size(); i++)
    {
        if (p.detalles[i].tipo == nuevo.tipo && p.detalles[i].codigo == nuevo.codigo)
        {
            p.detalles[i].cantidad += nuevo.cantidad;
            p.detalles[i].subtotal = p.detalles[i].precio * p.detalles[i].cantidad;
            repetido = true;
        }
    }
    if (!repetido)
    {
        nuevo.subtotal = nuevo.precio * nuevo.cantidad;
        p.detalles.push_back(nuevo);
    }
}

// Total = suma de los subtotales
void recalcularTotal(Pedido &p)
{
    p.total = 0;
    for (int i = 0; i < p.detalles.size(); i++)
    {
        p.total += p.detalles[i].subtotal;
    }
}

// Pide la cantidad validando que alcance el stock. 0 = cancelar
int pedirCantidad(int stockLibre)
{
    while (true)
    {
        int cantidad = leerEntero("Cantidad (0 para cancelar): ", 0, 100000);
        if (cantidad <= stockLibre)
        {
            return cantidad;
        }
        cout << "Stock insuficiente. Solo quedan " << stockLibre << "." << endl;
    }
}

// Adiciona UN producto o combo al pedido
void seleccionarProductos(Pedido &p)
{
    limpiarPantalla();
    cout << "--- ADICIONAR AL PEDIDO ---" << endl;
    cout << "1. Producto\n2. Combo\n0. Volver" << endl;
    int tipo = leerEntero("Seleccione: ", 0, 2);
    if (tipo == 0)
    {
        return;
    }

    vector<PRODUCTO> libres = productosConStockLibre(p);
    DetallePedido detalle = DetallePedido();
    detalle.tipo = tipo;
    int stockLibre = 0;

    if (tipo == TIPO_PRODUCTO)
    {
        MostrarTablaProductos(libres); // Muestra el stock libre
        int codigo = leerEntero("\nCodigo del producto (0 para volver): ", 0, 999999999);
        if (codigo == 0)
        {
            return;
        }

        bool encontrado = false;
        for (size_t i = 0; i < libres.size(); i++) // Busqueda en el vector
        {
            if (libres[i].CodigoProducto == (unsigned int)codigo && !libres[i].Estado)
            {
                encontrado = true;
                detalle.codigo = codigo;
                detalle.nombre = libres[i].NombreProducto;
                detalle.precio = libres[i].Precio;
                detalle.componentes[0] = codigo;
                stockLibre = libres[i].CantidadDisponible;
            }
        }
        if (!encontrado)
        {
            cout << "Producto no encontrado." << endl;
            pausar();
            return;
        }
    }
    else
    {
        vector<COMBO> combos = CargarCombos(ARCHIVO_COMBOS);
        cout << left << setw(7) << "COD" << setw(32) << "COMBO" << right << setw(10) << "PRECIO" << setw(8) << "STOCK" << endl;
        for (int i = 0; i < combos.size(); i++)
        {
            if (combos[i].Estado)
                continue;
            cout << left << setw(7) << combos[i].CodigoCombo << setw(32) << string(combos[i].NombreCombo).substr(0, 31) << right << setw(10) << fixed << setprecision(2) << combos[i].PrecioTotal << setw(8) << CalcularStockCombo(combos[i], libres) << endl;
        }

        int codigo = leerEntero("\nCodigo del combo (0 para volver): ", 0, 999999999);
        if (codigo == 0)
        {
            return;
        }

        bool encontrado = false;
        for (int i = 0; i < combos.size(); i++)
        {
            if (combos[i].CodigoCombo == (unsigned int)codigo && !combos[i].Estado)
            {
                encontrado = true;
                detalle.codigo = codigo;
                detalle.nombre = combos[i].NombreCombo;
                detalle.precio = combos[i].PrecioTotal;
                detalle.componentes[0] = combos[i].CodigoProducto1;
                detalle.componentes[1] = combos[i].CodigoProducto2;
                detalle.componentes[2] = combos[i].CodigoProducto3;
                stockLibre = CalcularStockCombo(combos[i], libres);
            }
        }
        if (!encontrado)
        {
            cout << "Combo no encontrado." << endl;
            pausar();
            return;
        }
    }

    if (stockLibre <= 0)
    {
        cout << "Sin stock disponible." << endl;
        pausar();
        return;
    }

    detalle.cantidad = pedirCantidad(stockLibre);
    if (detalle.cantidad == 0)
        return;

    agregarDetalle(p, detalle);
    recalcularTotal(p);
}

// Tabla del pedido actual con precios, subtotales y total
void mostrarPedido(Pedido &p)
{
    cout << "--- PEDIDO ACTUAL EN CURSO ---" << endl;
    cout << "Modalidad: " << p.modalidad;
    if (p.modalidad == "Mesa")
        cout << " (mesa " << p.mesa << ")";
    if (p.modalidad == "Telefonico")
        cout << " (" << p.telefono << ")";
    cout << endl
         << endl;

    if (p.detalles.empty())
    {
        cout << "(Todavia no hay items en el pedido)" << endl;
    }
    else
    {
        cout << left << setw(4) << "N" << setw(10) << "TIPO" << setw(26) << "DETALLE" << right << setw(6) << "CANT" << setw(10) << "P.UNIT" << setw(11) << "SUBTOTAL" << endl;
        for (int i = 0; i < p.detalles.size(); i++)
        {
            DetallePedido &d = p.detalles[i];
            cout << left << setw(4) << i + 1 << setw(10) << (d.tipo == TIPO_COMBO ? "Combo" : "Producto") << setw(26) << d.nombre.substr(0, 25) << right << setw(6) << d.cantidad << setw(10) << fixed << setprecision(2) << d.precio << setw(11) << d.subtotal << endl;
        }
    }
    cout << "\nTOTAL: Bs. " << fixed << setprecision(2) << p.total << endl;
}

// Quita unidades (o toda la linea) del pedido en curso
void removerDelPedido(Pedido &p)
{
    if (p.detalles.empty())
    {
        cout << "El pedido esta vacio." << endl;
        pausar();
        return;
    }
    int item = leerEntero("Numero de item a remover (0 para volver): ", 0, p.detalles.size());
    if (item == 0)
        return;

    int indice = item - 1; // El usuario cuenta desde 1 y el vector desde 0
    int quitar = 1;
    if (p.detalles[indice].cantidad > 1)
    {
        quitar = leerEntero("Cuantas unidades quitar (0 para cancelar): ", 0, p.detalles[indice].cantidad);
    }

    p.detalles[indice].cantidad -= quitar;
    p.detalles[indice].subtotal = p.detalles[indice].precio * p.detalles[indice].cantidad;
    if (p.detalles[indice].cantidad == 0)
    {
        p.detalles.erase(p.detalles.begin() + indice);
    }
    recalcularTotal(p);
}

/* ======================= STOCK Y FACTURACION ============================= */

// Descuenta DEFINITIVAMENTE lo vendido en Productos.bin y suma las ventas
void descontarStock(Pedido &p)
{
    vector<PRODUCTO> productos = CargarProductos(ARCHIVO_PRODUCTOS);
    for (int i = 0; i < productos.size(); i++)
    {
        int vendidas = unidadesReservadas(p, productos[i].CodigoProducto);
        if (vendidas > 0)
        {
            productos[i].CantidadDisponible -= vendidas;
            productos[i].CantidadVendida += vendidas;
            ActualizarDisponibilidad(productos[i]);
            ActualizarRegistroProducto(ARCHIVO_PRODUCTOS, productos[i]);
        }
    }

    for (int i = 0; i < p.detalles.size(); i++)
    {
        COMBO combo;
        if (p.detalles[i].tipo == TIPO_COMBO && BuscarComboPorCodigo(ARCHIVO_COMBOS, p.detalles[i].codigo, &combo))
        {
            combo.CantidadVendida += p.detalles[i].cantidad;
            ActualizarRegistroCombo(ARCHIVO_COMBOS, combo);
        }
    }
    SincronizarStockCombos(ARCHIVO_COMBOS, ARCHIVO_PRODUCTOS);
}

// Arma "fact1.txt", "fact2.txt", ...
string nombreFactura(int numero)
{
    ostringstream nombre;
    nombre << "fact" << numero << ".txt";
    return nombre.str();
}

// *** ARCHIVO NUEVO ContadorFacturas.txt: guarda el ultimo numero usado, por eso
// la numeracion continua aunque se cierre el programa ***
int obtenerNumeroFactura()
{
    int ultimo = 0;
    ifstream contador(ARCHIVO_CONTADOR);
    if (contador)
    {
        contador >> ultimo;
    }

    int numero = ultimo + 1;
    // Seguridad: si se borro el contador, nunca se sobrescribe una factura existente
    bool existe = true;
    while (existe)
    {
        ifstream prueba(nombreFactura(numero));
        existe = prueba.good();
        if (existe)
        {
            numero++;
        }
    }
    return numero;
}

// Construye el texto de la factura (el mismo va a pantalla y a los archivos)
string textoFactura(Pedido &p)
{
    ostringstream f;
    f << fixed << setprecision(2);
    f << "================================================\n";
    f << "                  BURGER KING\n";
    f << "                    FACTURA\n";
    f << "================================================\n";
    f << "Factura Nro : " << p.numeroFactura << "\n";
    f << "Pedido Nro  : " << p.numero << "\n";
    f << "Fecha y hora: " << formatearFecha(p.fechaHora) << "\n";
    f << "Modalidad   : " << p.modalidad;
    if (p.modalidad == "Mesa")
    {
        f << " (mesa " << p.mesa << ")";
    }
    if (p.modalidad == "Telefonico")
    {
        f << " (tel. " << p.telefono << ")";
    }
    f << "\n------------------------------------------------\n";
    f << "CI/NIT      : " << p.ci << "\n";
    f << "Razon social: " << p.cliente << "\n";
    f << "Cod. cliente: " << p.codigoCliente << "\n";
    f << "Celular     : " << p.celular << "\n";
    f << "------------------------------------------------\n";
    f << left << setw(6) << "CANT" << setw(22) << "DETALLE" << right << setw(9) << "P.UNIT" << setw(11) << "SUBTOTAL" << "\n";
    for (int i = 0; i < p.detalles.size(); i++)
    {
        DetallePedido &d = p.detalles[i];
        f << left << setw(6) << d.cantidad << setw(22) << d.nombre.substr(0, 21) << right << setw(9) << d.precio << setw(11) << d.subtotal << "\n";
    }
    f << "------------------------------------------------\n";
    f << "TOTAL A PAGAR: Bs. " << p.total << "\n";
    f << "================================================\n";
    f << "             Gracias por su compra\n";
    f << "================================================\n";
    return f.str();
}

// Guarda la factura en los archivos de texto y la muestra en pantalla
void generarFactura(Pedido &p)
{
    string factura = textoFactura(p);

    // 1) Factura individual: fact1.txt, fact2.txt, ...
    ofstream individual(nombreFactura(p.numeroFactura).c_str());
    individual << factura;
    individual.close();

    // 2) *** ARCHIVO NUEVO HistorialFacturas.txt: ios::app acumula todas las facturas ***
    ofstream historial(ARCHIVO_HISTORIAL.c_str(), ios::app);
    historial << factura << "\n";
    historial.close();

    // 3) *** ARCHIVO NUEVO ContadorFacturas.txt: se actualiza el ultimo numero ***
    ofstream contador(ARCHIVO_CONTADOR.c_str(), ios::trunc);
    contador << p.numeroFactura;
    contador.close();

    // 4) En pantalla solo se ve la factura de este momento
    limpiarPantalla();
    cout << factura;
    if (!individual || !historial || !contador)
        cout << "AVISO: no se pudo guardar alguno de los archivos de la factura." << endl;
    leerLinea("\nPresione ENTER para mandar a imprimir...");
}

// Finaliza el pedido (el cliente ya debe estar cargado en p)
bool enviarPedido(Pedido &p)
{
    p.numero = siguienteNumeroPedido();
    p.numeroFactura = obtenerNumeroFactura();
    p.fechaHora = time(0); // Fecha y hora automaticas del sistema

    if (!guardarPedido(p)) // Si no se puede guardar, NO se descuenta stock
    {
        cout << "Error: no se pudo guardar el pedido." << endl;
        pausar();
        return false;
    }
    descontarStock(p);
    generarFactura(p);
    return true;
}

/* ======================= GANANCIAS TOTALES =============================== */

// Suma el total de todos los pedidos y guarda el resumen en GananciasTotales.bin
void calcularGananciasTotales()
{
    limpiarPantalla();
    cout << "--- GANANCIAS TOTALES ---" << endl;
    vector<Pedido> pedidos = cargarPedidos();

    GANANCIAS resumen = GANANCIAS();
    resumen.CantidadPedidos = pedidos.size();
    for (int i = 0; i < pedidos.size(); i++)
    {
        resumen.TotalRecaudado += pedidos[i].total; // Acumulador
    }
    resumen.FechaCalculo = time(0);

    ofstream archivo(ARCHIVO_GANANCIAS.c_str(), ios::binary | ios::trunc);
    if (!archivo.write((char *)&resumen, sizeof(GANANCIAS)))
    {
        cout << "No se pudo guardar " << ARCHIVO_GANANCIAS << endl;
    }

    cout << "Pedidos registrados : " << resumen.CantidadPedidos << endl;
    cout << "Total recaudado     : Bs. " << fixed << setprecision(2) << resumen.TotalRecaudado << endl;
    cout << "Calculado el        : " << formatearFecha(resumen.FechaCalculo) << endl;
    pausar();
}

#endif