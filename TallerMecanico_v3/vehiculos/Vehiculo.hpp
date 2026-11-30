#ifndef VEHICULO_HPP
#define VEHICULO_HPP

#include <ctime>
#include <type_traits>

// =====================================================================
// VEHICULO: guarda y protege los datos de UN vehiculo.
// Los atributos estan en el MISMO orden y con los MISMOS tipos que el
// struct del Proyecto 2, para que ocupe los mismos 288 bytes en disco.
// No usa cin/cout, no abre archivos y no consulta otros registros.
// =====================================================================
class Vehiculo {
private:
    int id;
    char placa[10];
    char marca[50];
    char modelo[50];
    int anio;
    int kilometraje;
    char nombrePropietario[100];
    char cedulaPropietario[20];
    char telefonoPropietario[20];
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    // ----- Constructores -----
    Vehiculo();                                    // todo vacio / en cero
    Vehiculo(const char* placa, const char* marca, const char* modelo, int anio, int kilometraje,
             const char* nombrePropietario, const char* cedulaPropietario,
             const char* telefonoPropietario);

    // ----- Getters (const: no cambian el objeto) -----
    int getId() const;
    const char* getPlaca() const;
    const char* getMarca() const;
    const char* getModelo() const;
    int getAnio() const;
    int getKilometraje() const;
    const char* getNombrePropietario() const;
    const char* getCedulaPropietario() const;
    const char* getTelefonoPropietario() const;
    bool estaEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // ----- Setters con validacion: true = aceptado; false = rechazado y queda el valor anterior -----
    // (ID, placa y fecha de creacion NO tienen setter: no cambian despues de crearse)
    bool setMarca(const char* nuevaMarca);
    bool setModelo(const char* nuevoModelo);
    bool setAnio(int nuevoAnio);                  // 1950 a 2027
    bool setKilometraje(int nuevoKm);             // >= 0 y nunca menor que el actual
    bool setNombrePropietario(const char* nombre);
    bool setCedulaPropietario(const char* cedula);
    bool setTelefonoPropietario(const char* telefono);

    // ----- Completitud: tiene todos sus datos obligatorios y validos -----
    bool estaCompleto() const;

    // ----- Interfaz minima que usa GestorArchivos -----
    bool asignarAlta(int nuevoId, time_t ahora);  // pone ID y fechas al guardarlo por primera vez
    void marcarEliminado();                       // borrado logico
    void marcarModificado(time_t ahora);          // actualiza fechaUltimaModificacion
    static int tamano();                          // bytes que ocupa en disco
};

// Si alguna de estas condiciones falla, el programa NO compila.
static_assert(sizeof(Vehiculo) == 288, "Vehiculo debe medir 288 bytes, igual que en el Proyecto 2");
static_assert(std::is_trivially_copyable<Vehiculo>::value, "Vehiculo debe poder escribirse byte a byte");

#endif