// =====================================================================
// MAIN TEMPORAL (DIA 1): prueba que las clases nuevas y GestorArchivos
// leen sin conversion los .bin del Proyecto 2.
// El dia 2 se reemplaza por el main definitivo, que solo delega en Interfaz.
// =====================================================================
#include <iostream>
#include <iomanip>
#include "persistencia/GestorArchivos.hpp"
#include "taller/Taller.hpp"
#include "vehiculos/Vehiculo.hpp"
#include "mecanicos/Mecanico.hpp"
#include "repuestos/Repuesto.hpp"
#include "ordenes/OrdenServicio.hpp"
using namespace std;

int main() {
    // 1. Los cuatro archivos de entidades (los crea si faltan)
    if (!GestorArchivos::inicializarArchivo(RUTA_VEHICULOS) || !GestorArchivos::inicializarArchivo(RUTA_MECANICOS)
        || !GestorArchivos::inicializarArchivo(RUTA_REPUESTOS) || !GestorArchivos::inicializarArchivo(RUTA_ORDENES)) {
        cout << "ERROR: no se pudieron abrir los archivos de datos/" << endl;
        return 1;
    }

    // 2. El taller (un solo registro, sin header)
    Taller t;
    if (GestorArchivos::leerUnico(RUTA_TALLER, t)) {
        cout << "Taller: " << t.getNombre() << " (RIF " << t.getRif() << ")" << endl;
    }

    // 3. Vehiculos, recorridos uno a uno con el recorrido generico
    cout << endl << "VEHICULOS" << endl;
    RecorridoArchivo<Vehiculo> recV(RUTA_VEHICULOS);
    Vehiculo v;
    while (recV.siguiente(v)) {
        cout << "  " << v.getId() << "  " << v.getPlaca() << "  " << v.getMarca() << " " << v.getModelo()
             << (v.estaEliminado() ? "  [ELIMINADO]" : "") << endl;
    }

    // 4. Mecanicos
    cout << endl << "MECANICOS" << endl;
    RecorridoArchivo<Mecanico> recM(RUTA_MECANICOS);
    Mecanico m;
    while (recM.siguiente(m)) {
        cout << "  " << m.getId() << "  " << m.getNombre() << " (" << m.getEspecialidad() << ")"
             << (m.estaEliminado() ? "  [DADO DE BAJA]" : "") << endl;
    }

    // 5. Repuestos
    cout << endl << "REPUESTOS" << endl << fixed << setprecision(2);
    RecorridoArchivo<Repuesto> recR(RUTA_REPUESTOS);
    Repuesto r;
    while (recR.siguiente(r)) {
        cout << "  " << r.getId() << "  " << r.getCodigo() << "  " << r.getNombre()
             << "  precio " << r.getPrecio() << "  stock " << r.getStock() << endl;
    }

    // 6. Ordenes
    cout << endl << "ORDENES" << endl;
    RecorridoArchivo<OrdenServicio> recO(RUTA_ORDENES);
    OrdenServicio o;
    while (recO.siguiente(o)) {
        cout << "  #" << o.getId() << "  " << o.getEstado() << "  lineas: " << o.getNumLineas()
             << "  total: " << o.calcularTotal() << endl;
    }

    // 7. Acceso directo por ID: detalle de la orden 1 (tiene 4 lineas)
    OrdenServicio orden;
    if (GestorArchivos::leerPorId(RUTA_ORDENES, 1, orden) == OK) {
        cout << endl << "DETALLE DE LA ORDEN #1 (leida en el byte "
             << GestorArchivos::posicion<OrdenServicio>(1) << ")" << endl;
        for (int i = 0; i < orden.getNumLineas(); i++) {
            DetalleOrden linea = orden.getLinea(i);
            cout << "  repuesto " << linea.getIdRepuesto() << "  x" << linea.getCantidad()
                 << "  a " << linea.getPrecioUnitario() << " = " << linea.subtotal() << endl;
        }
        cout << "  Mano de obra: " << orden.getManoObra() << "   TOTAL: " << orden.calcularTotal() << endl;
    }
    return 0;
}