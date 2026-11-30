#include "ordenes/OrdenServicio.hpp"
#include "utilidades/Validaciones.hpp"
#include "utilidades/Formatos.hpp"
#include <cstring>

// QUE HACE: orden vacia con todo en cero (las 15 lineas se crean vacias solas).
OrdenServicio::OrdenServicio()
    : id(0), idVehiculo(0), idMecanico(0), kilometrajeIngreso(0), manoObra(0),
      numLineas(0), eliminado(false), fechaCreacion(0), fechaUltimaModificacion(0) {
    fechaApertura[0] = '\0';
    fechaCierre[0] = '\0';
    estado[0] = '\0';
    descripcionFalla[0] = '\0';
}

// QUE HACE: orden nueva ABIERTA, sin lineas, sin mano de obra y sin fecha de cierre.
OrdenServicio::OrdenServicio(int idVehiculo, int idMecanico, int kilometrajeIngreso,
                             const char* descripcionFalla, const char* fechaApertura)
    : OrdenServicio() {
    this->idVehiculo = idVehiculo;
    this->idMecanico = idMecanico;
    this->kilometrajeIngreso = kilometrajeIngreso;
    Formatos::copiarTexto(this->descripcionFalla, descripcionFalla, 200);
    Formatos::copiarTexto(this->fechaApertura, fechaApertura, 11);
    strcpy(estado, "ABIERTA");
}

// ----- Getters -----
int OrdenServicio::getId() const { return id; }
int OrdenServicio::getIdVehiculo() const { return idVehiculo; }
int OrdenServicio::getIdMecanico() const { return idMecanico; }
const char* OrdenServicio::getFechaApertura() const { return fechaApertura; }
const char* OrdenServicio::getFechaCierre() const { return fechaCierre; }
const char* OrdenServicio::getEstado() const { return estado; }
const char* OrdenServicio::getDescripcionFalla() const { return descripcionFalla; }
int OrdenServicio::getKilometrajeIngreso() const { return kilometrajeIngreso; }
float OrdenServicio::getManoObra() const { return manoObra; }
int OrdenServicio::getNumLineas() const { return numLineas; }
bool OrdenServicio::estaEliminado() const { return eliminado; }
time_t OrdenServicio::getFechaCreacion() const { return fechaCreacion; }
time_t OrdenServicio::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }
bool OrdenServicio::estaAbierta() const { return strcmp(estado, "ABIERTA") == 0; }
bool OrdenServicio::estaCerrada() const { return strcmp(estado, "CERRADA") == 0; }
bool OrdenServicio::estaAnulada() const { return strcmp(estado, "ANULADA") == 0; }

// QUE HACE: devuelve una COPIA de la linea pedida (o una vacia si no existe).
DetalleOrden OrdenServicio::getLinea(int posicion) const {
    if (posicion < 0 || posicion >= numLineas) return DetalleOrden();
    return lineas[posicion];
}

// QUE HACE: busca la linea de ese repuesto. DEVUELVE su posicion (0 a 14) o -1.
int OrdenServicio::buscarLinea(int idRepuesto) const {
    for (int i = 0; i < numLineas; i++) {
        if (lineas[i].getIdRepuesto() == idRepuesto) return i;
    }
    return -1;
}

// QUE HACE: dice si el repuesto aparece en alguna linea de la orden.
bool OrdenServicio::contieneRepuesto(int idRepuesto) const {
    return buscarLinea(idRepuesto) != -1;
}

// QUE HACE: agrega unidades de un repuesto. Si ya estaba, ACUMULA en su linea;
// si es nuevo, ocupa una casilla libre con el precio de hoy como precio historico.
Resultado OrdenServicio::agregarRepuesto(int idRepuesto, int cantidad, float precioActual) {
    if (!estaAbierta()) return ESTADO_INCORRECTO;
    if (cantidad <= 0 || idRepuesto <= 0) return DATO_INVALIDO;
    int pos = buscarLinea(idRepuesto);
    if (pos != -1) {
        lineas[pos].sumarUnidades(cantidad);            // ya estaba: acumulo
        return OK;
    }
    if (numLineas == MAX_LINEAS) return LIMITE_LINEAS;  // no quedan casillas
    lineas[numLineas] = DetalleOrden(idRepuesto, cantidad, precioActual);
    numLineas++;
    return OK;
}

// QUE HACE: quita la linea completa, corre las de la derecha una casilla
// a la izquierda y dice cuantas unidades tenia (para devolverlas al stock).
Resultado OrdenServicio::quitarRepuesto(int idRepuesto, int& unidadesQuitadas) {
    if (!estaAbierta()) return ESTADO_INCORRECTO;
    int pos = buscarLinea(idRepuesto);
    if (pos == -1) return NO_ESTA_EN_ORDEN;
    unidadesQuitadas = lineas[pos].getCantidad();
    for (int i = pos; i < numLineas - 1; i++) {
        lineas[i] = lineas[i + 1];
    }
    lineas[numLineas - 1] = DetalleOrden();             // la ultima casilla queda vacia
    numLineas--;
    return OK;
}

// QUE HACE: suma (cantidad x precio historico) de todas las lineas.
float OrdenServicio::totalRepuestos() const {
    float total = 0;
    for (int i = 0; i < numLineas; i++) {
        total += lineas[i].subtotal();
    }
    return total;
}

// QUE HACE: mano de obra + repuestos (no se guarda: se calcula).
float OrdenServicio::calcularTotal() const {
    float total = manoObra;
    for (int i = 0; i < numLineas; i++) {
        total += lineas[i].subtotal();
    }
    return total;
}

// QUE HACE: cierra la orden con su mano de obra y la fecha de cierre.
Resultado OrdenServicio::cerrar(float nuevaManoObra, const char* nuevaFechaCierre) {
    if (nuevaManoObra < 0) return DATO_INVALIDO;
    if (!estaAbierta()) return ESTADO_INCORRECTO;
    if (numLineas == 0 && nuevaManoObra <= 0) return ORDEN_VACIA;
    manoObra = nuevaManoObra;
    strcpy(estado, "CERRADA");
    Formatos::copiarTexto(fechaCierre, nuevaFechaCierre, 11);
    return OK;
}

// QUE HACE: anula una orden ABIERTA o CERRADA (las lineas quedan como historial).
Resultado OrdenServicio::anular() {
    if (estaAnulada()) return ESTADO_INCORRECTO;
    strcpy(estado, "ANULADA");
    return OK;
}

// QUE HACE: tiene vehiculo, mecanico, falla, fecha de apertura y lineas validas.
bool OrdenServicio::estaCompleto() const {
    if (idVehiculo <= 0 || idMecanico <= 0 || kilometrajeIngreso < 0) return false;
    if (descripcionFalla[0] == '\0' || !Validaciones::esFechaValida(fechaApertura)) return false;
    if (numLineas < 0 || numLineas > MAX_LINEAS) return false;
    for (int i = 0; i < numLineas; i++) {
        if (!lineas[i].estaCompleto()) return false;
    }
    return true;
}

// QUE HACE: al guardarla por primera vez recibe su ID y sus fechas. Solo funciona una vez.
bool OrdenServicio::asignarAlta(int nuevoId, time_t ahora) {
    if (id != 0 || nuevoId <= 0) return false;
    id = nuevoId;
    eliminado = false;
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
    return true;
}

// QUE HACE: existe para cumplir la interfaz del gestor; las ordenes se anulan, no se eliminan.
void OrdenServicio::marcarEliminado() { eliminado = true; }

// QUE HACE: anota la fecha de la ultima modificacion.
void OrdenServicio::marcarModificado(time_t ahora) { fechaUltimaModificacion = ahora; }

// QUE HACE: bytes que ocupa una orden en disco (siempre 464, tenga 1 o 15 lineas).
int OrdenServicio::tamano() { return (int)sizeof(OrdenServicio); }