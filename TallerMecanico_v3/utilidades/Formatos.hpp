#ifndef FORMATOS_HPP
#define FORMATOS_HPP

#include <ctime>

// =====================================================================
// FORMATOS: presentacion consistente de textos y fechas.
// No conocen entidades ni archivos. Solo metodos estaticos.
// =====================================================================
class Formatos {
public:
    Formatos() = delete;   // no se puede crear un objeto Formatos

    // time_t (numero) -> "AAAA-MM-DD" en destino (minimo 11 casillas)
    static void fecha(time_t momento, char* destino);
    // la fecha de hoy como "AAAA-MM-DD"
    static void fechaHoy(char* destino);
    // "backup_AAAA-MM-DD_HH-MM-SS" con la fecha y hora de ahora
    static void nombreCarpetaBackup(char* destino, int tamano);
    // copia un texto sin pasarse del tamano del destino y siempre cierra con '\0'
    static void copiarTexto(char* destino, const char* origen, int tamano);
    // deja en destino como maximo "ancho" letras del texto (para que quepa en una columna)
    static void recortar(char* destino, const char* texto, int ancho);
    // true si "buscado" aparece dentro de "texto" sin importar mayusculas
    static bool contieneSinMayusculas(const char* texto, const char* buscado);
};

#endif