#ifndef DETALLEORDEN_HPP
#define DETALLEORDEN_HPP

#include <type_traits>

// =====================================================================
// DETALLEORDEN: una linea de la factura (12 bytes).
// Vive DENTRO de OrdenServicio (nuestro diseno del Proyecto 2).
// =====================================================================
class DetalleOrden {
private:
    int idRepuesto;
    int cantidad;
    float precioUnitario;   // precio historico: foto del precio al agregarlo

public:
    DetalleOrden();
    DetalleOrden(int idRepuesto, int cantidad, float precioUnitario);

    int getIdRepuesto() const;
    int getCantidad() const;
    float getPrecioUnitario() const;

    bool sumarUnidades(int unidades);   // acumula unidades del mismo repuesto (unidades > 0)
    float subtotal() const;             // cantidad x precio historico
    bool estaCompleto() const;          // repuesto, cantidad y precio validos
    static int tamano();
};

static_assert(sizeof(DetalleOrden) == 12, "DetalleOrden debe medir 12 bytes, igual que en el Proyecto 2");
static_assert(std::is_trivially_copyable<DetalleOrden>::value, "DetalleOrden debe poder escribirse byte a byte");

#endif