#include "ordenes/DetalleOrden.hpp"

// QUE HACE: linea vacia (sin repuesto).
DetalleOrden::DetalleOrden() : idRepuesto(0), cantidad(0), precioUnitario(0) {}

// QUE HACE: linea con su repuesto, cantidad y precio historico.
DetalleOrden::DetalleOrden(int idRepuesto, int cantidad, float precioUnitario)
    : idRepuesto(idRepuesto), cantidad(cantidad), precioUnitario(precioUnitario) {}

int DetalleOrden::getIdRepuesto() const { return idRepuesto; }
int DetalleOrden::getCantidad() const { return cantidad; }
float DetalleOrden::getPrecioUnitario() const { return precioUnitario; }

// QUE HACE: suma unidades a la linea (cuando se agrega otra vez el mismo repuesto).
bool DetalleOrden::sumarUnidades(int unidades) {
    if (unidades <= 0) return false;
    cantidad += unidades;
    return true;
}

// QUE HACE: total de la linea con el precio historico.
float DetalleOrden::subtotal() const { return cantidad * precioUnitario; }

// QUE HACE: la linea tiene repuesto, al menos 1 unidad y precio mayor que 0.
bool DetalleOrden::estaCompleto() const {
    return idRepuesto > 0 && cantidad > 0 && precioUnitario > 0;
}

// QUE HACE: bytes que ocupa una linea.
int DetalleOrden::tamano() { return (int)sizeof(DetalleOrden); }