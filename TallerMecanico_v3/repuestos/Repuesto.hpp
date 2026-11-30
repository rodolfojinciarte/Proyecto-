#ifndef REPUESTO_HPP
#define REPUESTO_HPP

#include <ctime>
#include <type_traits>

// =====================================================================
// REPUESTO: guarda y protege los datos de UN repuesto (208 bytes).
// =====================================================================
class Repuesto {
private:
    int id;
    char codigo[20];
    char nombre[100];
    char marca[50];
    float precio;
    int stock;
    int stockMinimo;
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    // ----- Constructores -----
    Repuesto();
    Repuesto(const char* codigo, const char* nombre, const char* marca,
             float precio, int stock, int stockMinimo);

    // ----- Getters -----
    int getId() const;
    const char* getCodigo() const;
    const char* getNombre() const;
    const char* getMarca() const;
    float getPrecio() const;
    int getStock() const;
    int getStockMinimo() const;
    bool estaEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // ----- Setters con validacion (ID y codigo no cambian) -----
    bool setNombre(const char* nuevoNombre);
    bool setMarca(const char* nuevaMarca);
    bool setPrecio(float nuevoPrecio);         // mayor que 0
    bool setStockMinimo(int nuevoMinimo);      // >= 0

    // ----- El stock solo cambia con entradas y salidas (nunca queda negativo) -----
    bool agregarStock(int unidades);           // unidades > 0
    bool descontarStock(int unidades);         // unidades > 0 y <= stock
    bool esBajoStock() const;                  // stock <= stockMinimo

    // ----- Completitud -----
    bool estaCompleto() const;

    // ----- Interfaz minima que usa GestorArchivos -----
    bool asignarAlta(int nuevoId, time_t ahora);
    void marcarEliminado();
    void marcarModificado(time_t ahora);
    static int tamano();
};

static_assert(sizeof(Repuesto) == 208, "Repuesto debe medir 208 bytes, igual que en el Proyecto 2");
static_assert(std::is_trivially_copyable<Repuesto>::value, "Repuesto debe poder escribirse byte a byte");

#endif