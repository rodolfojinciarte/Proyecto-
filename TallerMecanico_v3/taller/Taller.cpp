#include "taller/Taller.hpp"
#include "utilidades/Validaciones.hpp"
#include "utilidades/Formatos.hpp"

// QUE HACE: taller vacio.
Taller::Taller() : fechaCreacion(0), fechaUltimaModificacion(0) {
    nombre[0] = '\0';
    rif[0] = '\0';
    direccion[0] = '\0';
    telefono[0] = '\0';
}

// QUE HACE: taller con sus datos (los invalidos quedan vacios).
Taller::Taller(const char* nombre, const char* rif, const char* direccion, const char* telefono)
    : Taller() {
    setNombre(nombre);
    setRif(rif);
    setDireccion(direccion);
    setTelefono(telefono);
}

const char* Taller::getNombre() const { return nombre; }
const char* Taller::getRif() const { return rif; }
const char* Taller::getDireccion() const { return direccion; }
const char* Taller::getTelefono() const { return telefono; }
time_t Taller::getFechaCreacion() const { return fechaCreacion; }
time_t Taller::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

// QUE HACE: el nombre no puede quedar vacio.
bool Taller::setNombre(const char* nuevoNombre) {
    if (!Validaciones::esTextoValido(nuevoNombre, 100)) return false;
    Formatos::copiarTexto(nombre, nuevoNombre, 100);
    return true;
}

// QUE HACE: el RIF no puede quedar vacio.
bool Taller::setRif(const char* nuevoRif) {
    if (!Validaciones::esTextoValido(nuevoRif, 20)) return false;
    Formatos::copiarTexto(rif, nuevoRif, 20);
    return true;
}

// QUE HACE: guarda la direccion (opcional).
bool Taller::setDireccion(const char* nuevaDireccion) {
    Formatos::copiarTexto(direccion, nuevaDireccion, 200);
    return true;
}

// QUE HACE: guarda el telefono (opcional).
bool Taller::setTelefono(const char* nuevoTelefono) {
    Formatos::copiarTexto(telefono, nuevoTelefono, 20);
    return true;
}

// QUE HACE: el taller necesita al menos nombre y RIF.
bool Taller::estaCompleto() const { return nombre[0] != '\0' && rif[0] != '\0'; }

// QUE HACE: anota la fecha en que se configuro el taller.
void Taller::registrarCreacion(time_t ahora) {
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
}

// QUE HACE: anota la fecha de la ultima modificacion.
void Taller::marcarModificado(time_t ahora) { fechaUltimaModificacion = ahora; }

// QUE HACE: bytes que ocupa el taller en disco.
int Taller::tamano() { return (int)sizeof(Taller); }