#ifndef ORDENSERVICIO_HPP
#define ORDENSERVICIO_HPP

#include <ctime>
#include <type_traits>
#include "ordenes/DetalleOrden.hpp"
#include "utilidades/Resultado.hpp"

const int MAX_LINEAS = 15;   // lineas de detalle por orden

// =====================================================================
// ORDENSERVICIO: una orden con sus 15 lineas ADENTRO (464 bytes).
// Como las lineas son parte del registro, las reglas de las lineas
// (acumular, quitar, limite de 15, total con precio historico)
// viven AQUI y en ningun otro lugar del sistema.
// =====================================================================
class OrdenServicio {
private:
    int id;
    int idVehiculo;
    int idMecanico;
    char fechaApertura[11];
    char fechaCierre[11];
    char estado[12];               // "ABIERTA", "CERRADA" o "ANULADA"
    char descripcionFalla[200];
    int kilometrajeIngreso;
    float manoObra;
    DetalleOrden lineas[MAX_LINEAS];
    int numLineas;
    bool eliminado;                // las ordenes no se eliminan: siempre false
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

    int buscarLinea(int idRepuesto) const;   // posicion de la linea de ese repuesto o -1

public:
    // ----- Constructores -----
    OrdenServicio();
    // orden nueva en estado ABIERTA, sin lineas y sin mano de obra
    OrdenServicio(int idVehiculo, int idMecanico, int kilometrajeIngreso,
                  const char* descripcionFalla, const char* fechaApertura);

    // ----- Getters -----
    int getId() const;
    int getIdVehiculo() const;
    int getIdMecanico() const;
    const char* getFechaApertura() const;
    const char* getFechaCierre() const;
    const char* getEstado() const;
    const char* getDescripcionFalla() const;
    int getKilometrajeIngreso() const;
    float getManoObra() const;
    int getNumLineas() const;
    DetalleOrden getLinea(int posicion) const;     // copia de la linea (0 a numLineas-1)
    bool estaEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;
    bool estaAbierta() const;
    bool estaCerrada() const;
    bool estaAnulada() const;

    // ----- Reglas de las lineas (solo aqui) -----
    bool contieneRepuesto(int idRepuesto) const;
    // ABIERTA, cantidad > 0; si el repuesto ya esta, acumula; si no, linea nueva (maximo 15)
    Resultado agregarRepuesto(int idRepuesto, int cantidad, float precioActual);
    // ABIERTA; quita la linea completa y dice cuantas unidades tenia
    Resultado quitarRepuesto(int idRepuesto, int& unidadesQuitadas);
    float totalRepuestos() const;          // suma de las lineas con precio historico
    float calcularTotal() const;           // mano de obra + repuestos

    // ----- Cambios de estado -----
    Resultado cerrar(float manoObra, const char* fechaCierre);   // solo ABIERTA, no vacia
    Resultado anular();                                          // solo ABIERTA o CERRADA

    // ----- Completitud -----
    bool estaCompleto() const;

    // ----- Interfaz minima que usa GestorArchivos -----
    bool asignarAlta(int nuevoId, time_t ahora);
    void marcarEliminado();
    void marcarModificado(time_t ahora);
    static int tamano();
};

static_assert(sizeof(OrdenServicio) == 464, "OrdenServicio debe medir 464 bytes, igual que en el Proyecto 2");
static_assert(std::is_trivially_copyable<OrdenServicio>::value, "OrdenServicio debe poder escribirse byte a byte");

#endif