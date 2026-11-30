#include "persistencia/GestorArchivos.hpp"

// Para crear carpetas: en Windows _mkdir, en Linux mkdir
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

// QUE HACE: si el archivo no existe lo crea con su header inicial
// (0 registros, proximo ID 1, 0 activos, version 1). Si existe, no lo toca.
bool GestorArchivos::inicializarArchivo(const char* ruta) {
    std::ifstream prueba(ruta, std::ios::binary);
    if (prueba.is_open()) {
        return true;
    }
    std::ofstream nuevo(ruta, std::ios::binary);
    if (!nuevo.is_open()) {
        return false;                          // por ejemplo, no existe la carpeta datos
    }
    ArchivoHeader h;
    h.cantidadRegistros = 0;
    h.proximoID = 1;
    h.registrosActivos = 0;
    h.version = 1;
    nuevo.write(reinterpret_cast<const char*>(&h), sizeof(ArchivoHeader));
    return nuevo.good();
}

// QUE HACE: lee solo los primeros 16 bytes del archivo.
bool GestorArchivos::leerHeader(const char* ruta, ArchivoHeader& h) {
    std::ifstream f(ruta, std::ios::binary);
    if (!f.is_open()) {
        return false;
    }
    f.read(reinterpret_cast<char*>(&h), sizeof(ArchivoHeader));
    return f.good();
}

// QUE HACE: sobrescribe solo el header (byte 0) sin tocar los registros.
bool GestorArchivos::actualizarHeader(const char* ruta, const ArchivoHeader& h) {
    std::fstream f(ruta, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) {
        return false;
    }
    f.seekp(0);
    f.write(reinterpret_cast<const char*>(&h), sizeof(ArchivoHeader));
    return f.good();
}

// QUE HACE: los activos los dice el header.
Resultado GestorArchivos::contarActivos(const char* ruta, int& cantidad) {
    ArchivoHeader h;
    if (!leerHeader(ruta, h)) {
        return ERROR_ARCHIVO;
    }
    cantidad = h.registrosActivos;
    return OK;
}

// QUE HACE: dice si el archivo existe (para saber si es el primer arranque).
bool GestorArchivos::existeArchivo(const char* ruta) {
    std::ifstream f(ruta, std::ios::binary);
    return f.is_open();
}

// QUE HACE: (bytes del archivo - 16 del header) / bytes de cada registro.
Resultado GestorArchivos::contarRegistrosEnArchivo(const char* ruta, long tamRegistro, int& cantidad) {
    std::ifstream f(ruta, std::ios::binary);
    if (!f.is_open()) {
        return ERROR_ARCHIVO;
    }
    f.seekg(0, std::ios::end);
    long tam = (long)f.tellg();                // en que byte quedo el cursor = tamano
    long datos = tam - (long)sizeof(ArchivoHeader);
    cantidad = (datos > 0) ? (int)(datos / tamRegistro) : 0;
    return OK;
}

// QUE HACE: crea una carpeta (la usa el backup).
Resultado GestorArchivos::crearCarpeta(const char* ruta) {
#ifdef _WIN32
    int r = _mkdir(ruta);
#else
    int r = mkdir(ruta, 0777);
#endif
    return (r == 0) ? OK : ERROR_ARCHIVO;
}

// QUE HACE: copia un archivo byte a byte.
Resultado GestorArchivos::copiarArchivo(const char* origen, const char* destino) {
    std::ifstream entrada(origen, std::ios::binary);
    if (!entrada.is_open()) return ERROR_ARCHIVO;
    std::ofstream salida(destino, std::ios::binary);
    if (!salida.is_open()) return ERROR_ARCHIVO;
    char byte;
    while (entrada.get(byte)) {
        salida.put(byte);
    }
    return OK;
}