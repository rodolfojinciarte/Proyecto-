#include "repuestos/Repuesto.hpp"
#include "utilidades/Validaciones.hpp"
#include "utilidades/Formatos.hpp"

// QUE HACE: deja el repuesto vacio, en cero y activo.
Repuesto::Repuesto()
    : id(0), precio(0), stock(0), stockMinimo(0), eliminado(false),
      fechaCreacion(0), fechaUltimaModificacion(0) {
    codigo[0] = '\0';
    nombre[0] = '\0';
    marca[0] = '\0';
}

// QUE HACE: crea el repuesto con sus datos; si alguno no es valido queda vacio/en cero
// y estaCompleto() da false (asi un precio 0 nunca llega al disco).
Repuesto::Repuesto(const char* codigo, const char* nombre, const char* marca,
                   float precio, int stock, int stockMinimo)
    : Repuesto() {
    if (Validaciones::esTextoValido(codigo, 20)) {
        Formatos::copiarTexto(this->codigo, codigo, 20);    // el codigo no tiene setter
    }
    setNombre(nombre);
    setMarca(marca);
    setPrecio(precio);
    setStockMinimo(stockMinimo);
    // stock inicial: si es negativo se guarda igual para que estaCompleto() lo rechace
    this->stock = stock;
}

// ----- Getters -----
int Repuesto::getId() const { return id; }
const char* Repuesto::getCodigo() const { return codigo; }
const char* Repuesto::getNombre() const { return nombre; }
const char* Repuesto::getMarca() const { return marca; }
float Repuesto::getPrecio() const { return precio; }
int Repuesto::getStock() const { return stock; }
int Repuesto::getStockMinimo() const { return stockMinimo; }
bool Repuesto::estaEliminado() const { return eliminado; }
time_t Repuesto::getFechaCreacion() const { return fechaCreacion; }
time_t Repuesto::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

// QUE HACE: cambia el nombre si no esta vacio y cabe.
bool Repuesto::setNombre(const char* nuevoNombre) {
    if (!Validaciones::esTextoValido(nuevoNombre, 100)) return false;
    Formatos::copiarTexto(nombre, nuevoNombre, 100);
    return true;
}

// QUE HACE: cambia la marca si no esta vacia y cabe.
bool Repuesto::setMarca(const char* nuevaMarca) {
    if (!Validaciones::esTextoValido(nuevaMarca, 50)) return false;
    Formatos::copiarTexto(marca, nuevaMarca, 50);
    return true;
}

// QUE HACE: el precio vigente debe ser mayor que 0.
bool Repuesto::setPrecio(float nuevoPrecio) {
    if (nuevoPrecio <= 0) return false;
    precio = nuevoPrecio;
    return true;
}

// QUE HACE: el stock minimo no puede ser negativo.
bool Repuesto::setStockMinimo(int nuevoMinimo) {
    if (nuevoMinimo < 0) return false;
    stockMinimo = nuevoMinimo;
    return true;
}

// QUE HACE: suma unidades al stock (entrada de mercancia o devolucion).
bool Repuesto::agregarStock(int unidades) {
    if (unidades <= 0) return false;
    stock += unidades;
    return true;
}

// QUE HACE: resta unidades solo si hay suficientes (el stock nunca queda negativo).
bool Repuesto::descontarStock(int unidades) {
    if (unidades <= 0 || unidades > stock) return false;
    stock -= unidades;
    return true;
}

// QUE HACE: true si el stock llego al minimo o menos.
bool Repuesto::esBajoStock() const { return stock <= stockMinimo; }

// QUE HACE: dice si tiene codigo, nombre, marca, precio > 0, stock y minimo validos.
bool Repuesto::estaCompleto() const {
    return codigo[0] != '\0' && nombre[0] != '\0' && marca[0] != '\0'
        && precio > 0 && stock >= 0 && stockMinimo >= 0;
}

// QUE HACE: al guardarlo por primera vez recibe su ID y sus fechas. Solo funciona una vez.
bool Repuesto::asignarAlta(int nuevoId, time_t ahora) {
    if (id != 0 || nuevoId <= 0) return false;
    id = nuevoId;
    eliminado = false;
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
    return true;
}

// QUE HACE: borrado logico.
void Repuesto::marcarEliminado() { eliminado = true; }

// QUE HACE: anota la fecha de la ultima modificacion.
void Repuesto::marcarModificado(time_t ahora) { fechaUltimaModificacion = ahora; }

// QUE HACE: bytes que ocupa un repuesto en disco.
int Repuesto::tamano() { return (int)sizeof(Repuesto); }