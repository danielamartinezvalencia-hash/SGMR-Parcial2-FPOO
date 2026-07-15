#ifndef CONTROLADOR_H
#define CONTROLADOR_H

#include <string>
#include "Recurso.h"
#include "Mision.h"
using namespace std;

/*
 * Clase Controladora del sistema. Es la unica clase que main.cpp instancia.
 * Gestiona el ciclo de menu y delega toda la logica a las demas clases.
 *
 * Es DUEÑA de todos los objetos Recurso y Mision (los crea con new y los
 * destruye con delete en su destructor), evitando fugas de memoria.
 */
class Controlador {
private:
    Recurso** listaRecursos;   // arreglo dinamico de punteros a Recurso (Heap)
    int numRecursos;
    int capacidadRecursos;

    Mision** listaMisiones;    // arreglo dinamico de punteros a Mision (Heap)
    int numMisiones;
    int capacidadMisiones;

    int contadorId; // para generar ids unicos simples (AMB-1, HEL-1, etc.)

    void redimensionarRecursos();
    void redimensionarMisiones();

    void cargarDatosPrueba();

    void mostrarMenu();
    void opcionVerRecursos();
    void opcionRegistrarRecurso();
    void opcionCrearMision();
    void opcionAsignarRecurso();
    void opcionEjecutarMision();

    Recurso* buscarRecursoPorId(const string& id);
    Mision* buscarMisionPorId(const string& id);

    void agregarRecurso(Recurso* r);
    void agregarMision(Mision* m);

public:
    Controlador();
    ~Controlador();

    void iniciar();
};

#endif
