#ifndef VALIDACIONES_HPP
#define VALIDACIONES_HPP

// =====================================================================
// VALIDACIONES: revisan la FORMA de un dato (nivel 1 de validacion).
// No conocen entidades ni archivos. Solo metodos estaticos.
// =====================================================================
class Validaciones {
public:
    // "= delete" borra el constructor: escribir "Validaciones v;" no compila
    Validaciones() = delete;

    // 6 o 7 caracteres, solo letras o numeros
    static bool esPlacaValida(const char* placa);
    // solo numeros; el prefijo V-, E- o J- es opcional
    static bool esCedulaValida(const char* cedula);
    // formato AAAA-MM-DD con mes 1-12 y dia 1-31
    static bool esFechaValida(const char* fecha);
    // no esta vacio y cabe en un arreglo de ese tamano (contando el '\0')
    static bool esTextoValido(const char* texto, int tamanoMaximo);
    // minimo <= valor <= maximo
    static bool estaEnRango(int valor, int minimo, int maximo);
};

#endif