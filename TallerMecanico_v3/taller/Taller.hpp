#ifndef TALLER_HPP
#define TALLER_HPP

#include <ctime>
#include <type_traits>

// =====================================================================
// TALLER: los datos del taller (360 bytes). taller.bin guarda UN solo
// registro y no tiene header, por eso no tiene ID.
// =====================================================================
class Taller {
private:
    char nombre[100];
    char rif[20];
    char direccion[200];
    char telefono[20];
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Taller();
    Taller(const char* nombre, const char* rif, const char* direccion, const char* telefono);

    const char* getNombre() const;
    const char* getRif() const;
    const char* getDireccion() const;
    const char* getTelefono() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    bool setNombre(const char* nuevoNombre);       // no vacio
    bool setRif(const char* nuevoRif);             // no vacio
    bool setDireccion(const char* nuevaDireccion); // puede quedar vacia
    bool setTelefono(const char* nuevoTelefono);   // puede quedar vacio

    bool estaCompleto() const;                     // nombre y RIF

    // ----- Interfaz que usa GestorArchivos para archivos de un solo registro -----
    void registrarCreacion(time_t ahora);
    void marcarModificado(time_t ahora);
    static int tamano();
};

static_assert(sizeof(Taller) == 360, "Taller debe medir 360 bytes, igual que en el Proyecto 2");
static_assert(std::is_trivially_copyable<Taller>::value, "Taller debe poder escribirse byte a byte");

#endif