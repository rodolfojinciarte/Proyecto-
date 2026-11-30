#ifndef GESTORARCHIVOS_HPP
#define GESTORARCHIVOS_HPP

#include <fstream>
#include <ctime>
#include "persistencia/ArchivoHeader.hpp"
#include "persistencia/Rutas.hpp"
#include "utilidades/Resultado.hpp"

// =====================================================================
// GESTORARCHIVOS: la UNICA clase que abre archivos.
// Cada operacion se escribe UNA sola vez con templates y sirve para
// cualquier tipo T de entidad. No sabe que es una placa, un stock ni
// una orden ABIERTA: no aplica reglas de negocio ni usa cin/cout.
//
// INTERFAZ MINIMA que debe tener todo T guardado con header:
//   int  getId() const                  -> leer/sobrescribir en su posicion
//   bool estaEliminado() const          -> contar activos y no restar dos veces
//   bool asignarAlta(int id, time_t)    -> poner ID y fechas al guardar
//   void marcarEliminado()              -> borrado logico
//   void marcarModificado(time_t)       -> fecha de ultima modificacion
//   static int tamano()                 -> calcular posiciones y leer/escribir
//
// Los templates van completos en el .hpp: el compilador necesita ver el
// codigo para crear la version de cada tipo en el lugar donde se usa.
// =====================================================================
class GestorArchivos {
public:
    GestorArchivos() = delete;          // solo metodos estaticos

    // ----- Header (cualquier archivo de entidades) -----
    static bool inicializarArchivo(const char* ruta);                   // lo crea si no existe
    static bool leerHeader(const char* ruta, ArchivoHeader& h);
    static bool actualizarHeader(const char* ruta, const ArchivoHeader& h);

    // ----- Ubicacion por calculo (una sola vez para todos los tipos) -----
    template <typename T>
    static long posicion(int id) {
        return (long)sizeof(ArchivoHeader) + (long)(id - 1) * T::tamano();
    }

    // ----- Las cinco operaciones de registro -----

    // QUE HACE (GUARDAR): pone ID y fechas desde el header, escribe al FINAL
    // y actualiza el header. Al volver, obj ya tiene su ID.
    template <typename T>
    static Resultado guardar(const char* ruta, T& obj) {
        ArchivoHeader h;
        if (!leerHeader(ruta, h)) return ERROR_ARCHIVO;
        if (!obj.asignarAlta(h.proximoID, time(0))) return DATO_INVALIDO;   // ya tenia ID
        std::fstream f(ruta, std::ios::in | std::ios::out | std::ios::binary);
        if (!f.is_open()) return ERROR_ARCHIVO;
        f.seekp(0, std::ios::end);                                  // cursor al final
        f.write(reinterpret_cast<const char*>(&obj), T::tamano());  // el objeto como bytes
        bool bien = f.good();
        f.close();
        if (!bien) return ERROR_ARCHIVO;
        h.cantidadRegistros++;
        h.registrosActivos++;
        h.proximoID++;
        return actualizarHeader(ruta, h) ? OK : ERROR_ARCHIVO;
    }

    // QUE HACE (LEER POR ID): salta directo a su posicion y lee SOLO ese registro.
    // Lo entrega activo o eliminado: decidir si sirve es trabajo de las operaciones.
    template <typename T>
    static Resultado leerPorId(const char* ruta, int id, T& obj) {
        ArchivoHeader h;
        if (!leerHeader(ruta, h)) return ERROR_ARCHIVO;
        if (id < 1 || id > h.cantidadRegistros) return NO_EXISTE;   // ese ID nunca se asigno
        std::ifstream f(ruta, std::ios::binary);
        if (!f.is_open()) return ERROR_ARCHIVO;
        f.seekg(posicion<T>(id));                                   // salto directo
        f.read(reinterpret_cast<char*>(&obj), T::tamano());
        bool bien = f.good();
        f.close();
        return bien ? OK : ERROR_ARCHIVO;
    }

    // QUE HACE (SOBRESCRIBIR): escribe el objeto en SU MISMA posicion
    // y actualiza su fecha de ultima modificacion.
    template <typename T>
    static Resultado sobrescribir(const char* ruta, T& obj) {
        ArchivoHeader h;
        if (!leerHeader(ruta, h)) return ERROR_ARCHIVO;
        if (obj.getId() < 1 || obj.getId() > h.cantidadRegistros) return NO_EXISTE;
        obj.marcarModificado(time(0));
        std::fstream f(ruta, std::ios::in | std::ios::out | std::ios::binary);
        if (!f.is_open()) return ERROR_ARCHIVO;
        f.seekp(posicion<T>(obj.getId()));
        f.write(reinterpret_cast<const char*>(&obj), T::tamano());
        bool bien = f.good();
        f.close();
        return bien ? OK : ERROR_ARCHIVO;
    }

    // QUE HACE (BORRADO LOGICO): lo marca eliminado, lo reescribe en su lugar
    // y resta 1 a registrosActivos (si ya estaba eliminado no resta otra vez).
    template <typename T>
    static Resultado marcarEliminado(const char* ruta, int id) {
        T obj;
        Resultado r = leerPorId(ruta, id, obj);
        if (r != OK) return r;
        if (obj.estaEliminado()) return OK;
        obj.marcarEliminado();
        r = sobrescribir(ruta, obj);
        if (r != OK) return r;
        ArchivoHeader h;
        if (!leerHeader(ruta, h)) return ERROR_ARCHIVO;
        h.registrosActivos--;
        return actualizarHeader(ruta, h) ? OK : ERROR_ARCHIVO;
    }

    // QUE HACE (CONTAR ACTIVOS): lo dice el header, sin recorrer el archivo.
    static Resultado contarActivos(const char* ruta, int& cantidad);

    // ----- Archivos de un solo registro y sin header (taller.bin) -----
    static bool existeArchivo(const char* ruta);

    template <typename T>
    static bool escribirUnico(const char* ruta, T& obj) {
        obj.marcarModificado(time(0));
        std::ofstream f(ruta, std::ios::binary);         // crea o reemplaza el archivo
        if (!f.is_open()) return false;
        f.write(reinterpret_cast<const char*>(&obj), T::tamano());
        bool bien = f.good();
        f.close();
        return bien;
    }

    template <typename T>
    static bool leerUnico(const char* ruta, T& obj) {
        std::ifstream f(ruta, std::ios::binary);
        if (!f.is_open()) return false;
        f.read(reinterpret_cast<char*>(&obj), T::tamano());
        bool bien = f.good();
        f.close();
        return bien;
    }

    // ----- Mantenimiento -----
    // registros reales por el tamano del archivo (sin confiar en el header)
    static Resultado contarRegistrosEnArchivo(const char* ruta, long tamRegistro, int& cantidad);
    static Resultado crearCarpeta(const char* ruta);
    static Resultado copiarArchivo(const char* origen, const char* destino);   // byte a byte
};

// =====================================================================
// RECORRIDO GENERICO: lee los registros de un archivo UNO A UNO, en orden.
// Las busquedas por placa, codigo o nombre lo usan para no repetir la
// lectura secuencial. Nunca hay mas de un registro en memoria.
//
//   RecorridoArchivo<Vehiculo> recorrido(RUTA_VEHICULOS);
//   Vehiculo v;
//   while (recorrido.siguiente(v)) { ... }
//   if (recorrido.huboError()) ...
// =====================================================================
template <typename T>
class RecorridoArchivo {
private:
    std::ifstream archivo;
    int total;        // registros segun el header
    int leidos;       // cuantos van
    bool error;

public:
    // QUE HACE: abre el archivo y lee su header para saber cuantos registros hay.
    explicit RecorridoArchivo(const char* ruta)
        : archivo(ruta, std::ios::binary), total(0), leidos(0), error(false) {
        ArchivoHeader h;
        if (!archivo.is_open() || !archivo.read(reinterpret_cast<char*>(&h), sizeof(ArchivoHeader))) {
            error = true;
            return;
        }
        total = h.cantidadRegistros;
    }

    // QUE HACE: lee el siguiente registro en obj. DEVUELVE false al llegar al final o si falla.
    bool siguiente(T& obj) {
        if (error || leidos >= total) return false;
        if (!archivo.read(reinterpret_cast<char*>(&obj), T::tamano())) {
            error = true;
            return false;
        }
        leidos++;
        return true;
    }

    // QUE HACE: dice si no se pudo abrir o leer el archivo.
    bool huboError() const { return error; }
};

#endif