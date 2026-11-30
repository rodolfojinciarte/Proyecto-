#include "vehiculos/Vehiculo.hpp"
#include "utilidades/Validaciones.hpp"
#include "utilidades/Formatos.hpp"

// QUE HACE: deja el vehiculo en un estado conocido: textos vacios, numeros en cero.
Vehiculo::Vehiculo()
    : id(0), anio(0), kilometraje(0), eliminado(false), fechaCreacion(0), fechaUltimaModificacion(0) {
    placa[0] = '\0';
    marca[0] = '\0';
    modelo[0] = '\0';
    nombrePropietario[0] = '\0';
    cedulaPropietario[0] = '\0';
    telefonoPropietario[0] = '\0';
}

// QUE HACE: crea el vehiculo con sus datos principales pasando por los setters.
// Si un dato no es valido, ese campo queda vacio/en cero y estaCompleto() da false.
Vehiculo::Vehiculo(const char* placa, const char* marca, const char* modelo, int anio, int kilometraje,
                   const char* nombrePropietario, const char* cedulaPropietario,
                   const char* telefonoPropietario)
    : Vehiculo() {
    if (Validaciones::esPlacaValida(placa)) {         // la placa no tiene setter: se fija aqui
        Formatos::copiarTexto(this->placa, placa, 10);
    }
    setMarca(marca);
    setModelo(modelo);
    setAnio(anio);
    setKilometraje(kilometraje);
    setNombrePropietario(nombrePropietario);
    setCedulaPropietario(cedulaPropietario);
    setTelefonoPropietario(telefonoPropietario);
}

// ----- Getters: solo devuelven el valor -----
int Vehiculo::getId() const { return id; }
const char* Vehiculo::getPlaca() const { return placa; }
const char* Vehiculo::getMarca() const { return marca; }
const char* Vehiculo::getModelo() const { return modelo; }
int Vehiculo::getAnio() const { return anio; }
int Vehiculo::getKilometraje() const { return kilometraje; }
const char* Vehiculo::getNombrePropietario() const { return nombrePropietario; }
const char* Vehiculo::getCedulaPropietario() const { return cedulaPropietario; }
const char* Vehiculo::getTelefonoPropietario() const { return telefonoPropietario; }
bool Vehiculo::estaEliminado() const { return eliminado; }
time_t Vehiculo::getFechaCreacion() const { return fechaCreacion; }
time_t Vehiculo::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

// QUE HACE: cambia la marca si no esta vacia y cabe.
bool Vehiculo::setMarca(const char* nuevaMarca) {
    if (!Validaciones::esTextoValido(nuevaMarca, 50)) return false;
    Formatos::copiarTexto(marca, nuevaMarca, 50);
    return true;
}

// QUE HACE: cambia el modelo si no esta vacio y cabe.
bool Vehiculo::setModelo(const char* nuevoModelo) {
    if (!Validaciones::esTextoValido(nuevoModelo, 50)) return false;
    Formatos::copiarTexto(modelo, nuevoModelo, 50);
    return true;
}

// QUE HACE: el ano tiene sentido solo entre 1950 y 2027.
bool Vehiculo::setAnio(int nuevoAnio) {
    if (!Validaciones::estaEnRango(nuevoAnio, 1950, 2027)) return false;
    anio = nuevoAnio;
    return true;
}

// QUE HACE: el kilometraje no es negativo y nunca baja.
bool Vehiculo::setKilometraje(int nuevoKm) {
    if (nuevoKm < 0 || nuevoKm < kilometraje) return false;
    kilometraje = nuevoKm;
    return true;
}

// QUE HACE: cambia el nombre del propietario si no esta vacio y cabe.
bool Vehiculo::setNombrePropietario(const char* nombre) {
    if (!Validaciones::esTextoValido(nombre, 100)) return false;
    Formatos::copiarTexto(nombrePropietario, nombre, 100);
    return true;
}

// QUE HACE: cambia la cedula si tiene la forma correcta.
bool Vehiculo::setCedulaPropietario(const char* cedula) {
    if (!Validaciones::esCedulaValida(cedula) || !Validaciones::esTextoValido(cedula, 20)) return false;
    Formatos::copiarTexto(cedulaPropietario, cedula, 20);
    return true;
}

// QUE HACE: guarda el telefono (puede quedar vacio, como en el Proyecto 2).
bool Vehiculo::setTelefonoPropietario(const char* telefono) {
    Formatos::copiarTexto(telefonoPropietario, telefono, 20);
    return true;
}

// QUE HACE: dice si el vehiculo tiene todos sus datos obligatorios y validos.
bool Vehiculo::estaCompleto() const {
    return Validaciones::esPlacaValida(placa)
        && marca[0] != '\0' && modelo[0] != '\0' && nombrePropietario[0] != '\0'
        && Validaciones::estaEnRango(anio, 1950, 2027)
        && kilometraje >= 0
        && Validaciones::esCedulaValida(cedulaPropietario);
}

// QUE HACE: al guardarlo por primera vez recibe su ID y sus fechas. Solo funciona una vez.
bool Vehiculo::asignarAlta(int nuevoId, time_t ahora) {
    if (id != 0 || nuevoId <= 0) return false;    // ya tenia ID: no se cambia
    id = nuevoId;
    eliminado = false;
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
    return true;
}

// QUE HACE: borrado logico.
void Vehiculo::marcarEliminado() { eliminado = true; }

// QUE HACE: anota la fecha de la ultima modificacion.
void Vehiculo::marcarModificado(time_t ahora) { fechaUltimaModificacion = ahora; }

// QUE HACE: devuelve cuantos bytes ocupa un vehiculo en disco.
int Vehiculo::tamano() { return (int)sizeof(Vehiculo); }