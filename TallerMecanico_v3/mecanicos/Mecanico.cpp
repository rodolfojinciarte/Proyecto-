#include "mecanicos/Mecanico.hpp"
#include "utilidades/Validaciones.hpp"
#include "utilidades/Formatos.hpp"
#include <cstring>

// Las 5 especialidades permitidas (un solo lugar en todo el sistema)
static const char* ESPECIALIDADES[Mecanico::NUM_ESPECIALIDADES] = {
    "MOTOR", "FRENOS", "ELECTRICIDAD", "SUSPENSION", "GENERAL"
};

// QUE HACE: deja el mecanico vacio, activo y con ID 0.
Mecanico::Mecanico()
    : id(0), eliminado(false), fechaCreacion(0), fechaUltimaModificacion(0) {
    nombre[0] = '\0';
    cedula[0] = '\0';
    especialidad[0] = '\0';
    fechaIngreso[0] = '\0';
}

// QUE HACE: crea el mecanico con sus datos; los invalidos quedan vacios.
Mecanico::Mecanico(const char* nombre, const char* cedula, const char* especialidad, const char* fechaIngreso)
    : Mecanico() {
    setNombre(nombre);
    setEspecialidad(especialidad);
    if (Validaciones::esCedulaValida(cedula) && Validaciones::esTextoValido(cedula, 20)) {
        Formatos::copiarTexto(this->cedula, cedula, 20);         // la cedula no tiene setter
    }
    if (Validaciones::esFechaValida(fechaIngreso)) {
        Formatos::copiarTexto(this->fechaIngreso, fechaIngreso, 11);
    }
}

// ----- Getters -----
int Mecanico::getId() const { return id; }
const char* Mecanico::getNombre() const { return nombre; }
const char* Mecanico::getCedula() const { return cedula; }
const char* Mecanico::getEspecialidad() const { return especialidad; }
const char* Mecanico::getFechaIngreso() const { return fechaIngreso; }
bool Mecanico::estaEliminado() const { return eliminado; }
time_t Mecanico::getFechaCreacion() const { return fechaCreacion; }
time_t Mecanico::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

// QUE HACE: cambia el nombre si no esta vacio y cabe.
bool Mecanico::setNombre(const char* nuevoNombre) {
    if (!Validaciones::esTextoValido(nuevoNombre, 100)) return false;
    Formatos::copiarTexto(nombre, nuevoNombre, 100);
    return true;
}

// QUE HACE: cambia la especialidad solo si es una de las 5 permitidas.
bool Mecanico::setEspecialidad(const char* nuevaEspecialidad) {
    if (!esEspecialidadValida(nuevaEspecialidad)) return false;
    Formatos::copiarTexto(especialidad, nuevaEspecialidad, 20);
    return true;
}

// QUE HACE: true si es MOTOR, FRENOS, ELECTRICIDAD, SUSPENSION o GENERAL.
bool Mecanico::esEspecialidadValida(const char* especialidad) {
    for (int i = 0; i < NUM_ESPECIALIDADES; i++) {
        if (strcmp(especialidad, ESPECIALIDADES[i]) == 0) return true;
    }
    return false;
}

// QUE HACE: devuelve el nombre de la especialidad numero "indice" (0 a 4).
const char* Mecanico::nombreEspecialidad(int indice) {
    if (indice < 0 || indice >= NUM_ESPECIALIDADES) return "";
    return ESPECIALIDADES[indice];
}

// QUE HACE: dice si tiene nombre, cedula, especialidad y fecha de ingreso validos.
bool Mecanico::estaCompleto() const {
    return nombre[0] != '\0' && Validaciones::esCedulaValida(cedula)
        && esEspecialidadValida(especialidad) && Validaciones::esFechaValida(fechaIngreso);
}

// QUE HACE: al guardarlo por primera vez recibe su ID y sus fechas. Solo funciona una vez.
bool Mecanico::asignarAlta(int nuevoId, time_t ahora) {
    if (id != 0 || nuevoId <= 0) return false;
    id = nuevoId;
    eliminado = false;
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
    return true;
}

// QUE HACE: baja logica: no recibe ordenes nuevas pero sigue en el archivo.
void Mecanico::marcarEliminado() { eliminado = true; }

// QUE HACE: anota la fecha de la ultima modificacion.
void Mecanico::marcarModificado(time_t ahora) { fechaUltimaModificacion = ahora; }

// QUE HACE: bytes que ocupa un mecanico en disco.
int Mecanico::tamano() { return (int)sizeof(Mecanico); }