#ifndef MISION_H
#define MISION_H

#include <string>
#include "Recurso.h"
using namespace std;

/*
 * Representa una mision de rescate. Almacena, mediante un arreglo dinamico
 * de punteros (Recurso**), un conjunto heterogeneo de recursos (vehiculos y
 * personal) que fueron previamente registrados en el Controlador.
 *
 * IMPORTANTE - Propiedad de la memoria (evita doble liberacion):
 * La Mision NO es dueña de los objetos Recurso que referencia (relacion de
 * AGREGACION). El Controlador es quien crea (new) y destruye (delete) los
 * objetos Recurso. La Mision unicamente gestiona el arreglo de punteros que
 * los referencia, por lo que su destructor libera el arreglo (delete[])
 * pero jamas los objetos Recurso apuntados.
 */
class Mision {
private:
    string id;
    string zona;
    Recurso** recursosAsignados; // arreglo dinamico de punteros (Heap)
    int numRecursos;
    int capacidad;
    bool completada; // true cuando la mision ya fue ejecutada

    void redimensionar();

public:
    Mision(const string& id, const string& zona, int capacidadInicial = 4);
    ~Mision();

    void asignarRecurso(Recurso* r);
    void ejecutarMisionOperativa();
    void mostrarInfo() const;

    string getId() const;
    string getZona() const;
    int getNumRecursos() const;
    bool isCompletada() const;
};

#endif
