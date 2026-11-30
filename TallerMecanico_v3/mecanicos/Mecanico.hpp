#ifndef MECANICO_HPP
#define MECANICO_HPP

#include <ctime>
#include <type_traits>

// =====================================================================
// MECANICO: guarda y protege los datos de UN mecanico (176 bytes).
// Mismo orden y tipos que el struct del Proyecto 2.
// =====================================================================
class Mecanico {
private:
    int id;
    char nombre[100];
    char cedula[20];
    char especialidad[20];
    char fechaIngreso[11];
    bool eliminado;                 // true = dado de baja
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    static const int NUM_ESPECIALIDADES = 5;

    // ----- Constructores -----
    Mecanico();
    Mecanico(const char* nombre, const char* cedula, const char* especialidad, const char* fechaIngreso);

    // ----- Getters -----
    int getId() const;
    const char* getNombre() const;
    const char* getCedula() const;
    const char* getEspecialidad() const;
    const char* getFechaIngreso() const;
    bool estaEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // ----- Setters con validacion (cedula, ID y fechas no cambian) -----
    bool setNombre(const char* nuevoNombre);
    bool setEspecialidad(const char* nuevaEspecialidad);

    // ----- Reglas que dependen solo del mecanico -----
    static bool esEspecialidadValida(const char* especialidad);  // una de las 5
    static const char* nombreEspecialidad(int indice);           // 0 = MOTOR ... 4 = GENERAL

    // ----- Completitud -----
    bool estaCompleto() const;

    // ----- Interfaz minima que usa GestorArchivos -----
    bool asignarAlta(int nuevoId, time_t ahora);
    void marcarEliminado();                 // dar de baja
    void marcarModificado(time_t ahora);
    static int tamano();
};

static_assert(sizeof(Mecanico) == 176, "Mecanico debe medir 176 bytes, igual que en el Proyecto 2");
static_assert(std::is_trivially_copyable<Mecanico>::value, "Mecanico debe poder escribirse byte a byte");

#endif