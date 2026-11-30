#ifndef ARCHIVOHEADER_HPP
#define ARCHIVOHEADER_HPP

// =====================================================================
// HEADER: los primeros 16 bytes de cada archivo de entidades
// (igual que en el Proyecto 2). No es una entidad: es un struct.
// =====================================================================
struct ArchivoHeader {
    int cantidadRegistros;  // total historico (incluye los eliminados)
    int proximoID;          // siguiente ID a asignar
    int registrosActivos;   // cuantos tienen eliminado == false
    int version;            // version del formato del archivo (empieza en 1)
};

static_assert(sizeof(ArchivoHeader) == 16, "El header debe medir 16 bytes, igual que en el Proyecto 2");

#endif