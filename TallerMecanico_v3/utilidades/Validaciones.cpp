#include "utilidades/Validaciones.hpp"
#include <cstring>
#include <cctype>

// QUE HACE: la placa debe tener 6 o 7 letras o numeros.
bool Validaciones::esPlacaValida(const char* placa) {
    int largo = (int)strlen(placa);
    if (largo < 6 || largo > 7) {
        return false;
    }
    for (int i = 0; i < largo; i++) {
        if (!isalnum((unsigned char)placa[i])) {
            return false;
        }
    }
    return true;
}

// QUE HACE: la cedula es solo numeros; puede empezar con V-, E- o J-.
bool Validaciones::esCedulaValida(const char* cedula) {
    int inicio = 0;                                   // desde donde empiezan los numeros
    char primera = (char)toupper((unsigned char)cedula[0]);
    if (primera == 'V' || primera == 'E' || primera == 'J') {
        if (cedula[1] != '-') {
            return false;
        }
        inicio = 2;
    }
    if (cedula[inicio] == '\0') {
        return false;                                 // debe haber al menos un numero
    }
    for (int i = inicio; cedula[i] != '\0'; i++) {
        if (!isdigit((unsigned char)cedula[i])) {
            return false;
        }
    }
    return true;
}

// QUE HACE: la fecha debe ser AAAA-MM-DD con mes y dia posibles.
bool Validaciones::esFechaValida(const char* fecha) {
    if (strlen(fecha) != 10 || fecha[4] != '-' || fecha[7] != '-') {
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (i != 4 && i != 7 && !isdigit((unsigned char)fecha[i])) {
            return false;
        }
    }
    int mes = (fecha[5] - '0') * 10 + (fecha[6] - '0');
    int dia = (fecha[8] - '0') * 10 + (fecha[9] - '0');
    return estaEnRango(mes, 1, 12) && estaEnRango(dia, 1, 31);
}

// QUE HACE: el texto no esta vacio y cabe en el arreglo donde se va a guardar.
bool Validaciones::esTextoValido(const char* texto, int tamanoMaximo) {
    int largo = (int)strlen(texto);
    return largo > 0 && largo < tamanoMaximo;
}

// QUE HACE: dice si el valor esta entre el minimo y el maximo (incluidos).
bool Validaciones::estaEnRango(int valor, int minimo, int maximo) {
    return valor >= minimo && valor <= maximo;
}