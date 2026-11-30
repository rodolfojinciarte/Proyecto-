#include "utilidades/Formatos.hpp"
#include <cstring>
#include <cctype>

// QUE HACE: convierte la fecha guardada como numero en texto "AAAA-MM-DD".
void Formatos::fecha(time_t momento, char* destino) {
    tm* f = localtime(&momento);
    strftime(destino, 11, "%Y-%m-%d", f);
}

// QUE HACE: escribe la fecha de hoy como "AAAA-MM-DD".
void Formatos::fechaHoy(char* destino) {
    fecha(time(0), destino);
}

// QUE HACE: arma el nombre de la carpeta de backup con la fecha y hora de ahora.
void Formatos::nombreCarpetaBackup(char* destino, int tamano) {
    time_t ahora = time(0);
    tm* t = localtime(&ahora);
    strftime(destino, tamano, "backup_%Y-%m-%d_%H-%M-%S", t);
}

// QUE HACE: copia "origen" en "destino" sin pasarse del tamano y cierra con '\0'.
void Formatos::copiarTexto(char* destino, const char* origen, int tamano) {
    strncpy(destino, origen, tamano - 1);
    destino[tamano - 1] = '\0';
}

// QUE HACE: copia como maximo "ancho" letras del texto (para columnas de tablas).
void Formatos::recortar(char* destino, const char* texto, int ancho) {
    copiarTexto(destino, texto, ancho + 1);
}

// QUE HACE: busca "buscado" dentro de "texto" comparando sin mayusculas.
bool Formatos::contieneSinMayusculas(const char* texto, const char* buscado) {
    int largoTexto = (int)strlen(texto);
    int largoBuscado = (int)strlen(buscado);
    for (int i = 0; i + largoBuscado <= largoTexto; i++) {
        bool coincide = true;
        for (int j = 0; j < largoBuscado; j++) {
            if (tolower((unsigned char)texto[i + j]) != tolower((unsigned char)buscado[j])) {
                coincide = false;
                break;
            }
        }
        if (coincide) {
            return true;
        }
    }
    return false;
}