#include "Mision.h"
#include <iostream>

Mision::Mision(const string& id, const string& zona, int capacidadInicial)
    : id(id), zona(zona), numRecursos(0), capacidad(capacidadInicial),
      completada(false) {
    recursosAsignados = new Recurso*[capacidad];
}

Mision::~Mision() {
    // Solo se libera el arreglo de punteros (Heap). Los objetos Recurso
    // apuntados son propiedad del Controlador y se destruyen alli.
    delete[] recursosAsignados;
}

void Mision::redimensionar() {
    int nuevaCapacidad = capacidad * 2;
    Recurso** nuevoArreglo = new Recurso*[nuevaCapacidad];
    for (int i = 0; i < numRecursos; i++) {
        nuevoArreglo[i] = recursosAsignados[i];
    }
    delete[] recursosAsignados;
    recursosAsignados = nuevoArreglo;
    capacidad = nuevaCapacidad;
}

void Mision::asignarRecurso(Recurso* r) {
    if (r == nullptr) return;
    if (numRecursos == capacidad) {
        redimensionar();
    }
    recursosAsignados[numRecursos] = r;
    numRecursos++;
    r->setDisponible(false);
}

void Mision::ejecutarMisionOperativa() {
    if (completada) {
        cout << "\nLa mision [" << id << "] ya fue completada." << endl;
        return;
    }
    cout << "\n=== Ejecutando mision [" << id << "] en zona: " << zona << " ===" << endl;
    if (numRecursos == 0) {
        cout << "  (No hay recursos asignados a esta mision)" << endl;
        return;
    }
    // Recorrido polimorfico: cada recurso ejecuta su propia accion
    for (int i = 0; i < numRecursos; i++) {
        recursosAsignados[i]->ejecutarAccion();
    }

    // Al terminar, la mision queda completada y sus recursos vuelven a
    // estar disponibles para ser asignados a nuevas misiones.
    completada = true;
    for (int i = 0; i < numRecursos; i++) {
        recursosAsignados[i]->setDisponible(true);
    }
    cout << "=== Mision [" << id << "] completada. Recursos liberados. ===" << endl;
}

void Mision::mostrarInfo() const {
    cout << "Mision [" << id << "] - Zona: " << zona
         << " - Estado: " << (completada ? "Completada" : "Pendiente")
         << " - Recursos asignados: " << numRecursos << endl;
    for (int i = 0; i < numRecursos; i++) {
        cout << "    * " << recursosAsignados[i]->getInfo() << endl;
    }
}

string Mision::getId() const {
    return id;
}

string Mision::getZona() const {
    return zona;
}

int Mision::getNumRecursos() const {
    return numRecursos;
}

bool Mision::isCompletada() const {
    return completada;
}
