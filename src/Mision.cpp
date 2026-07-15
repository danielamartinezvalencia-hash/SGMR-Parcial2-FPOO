#include "Mision.h"
#include <iostream>

Mision::Mision(const string& id, const string& zona, int capacidadInicial)
    : id(id), zona(zona), numRecursos(0), capacidad(capacidadInicial) {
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
    cout << "\n=== Ejecutando mision [" << id << "] en zona: " << zona << " ===" << endl;
    if (numRecursos == 0) {
        cout << "  (No hay recursos asignados a esta mision)" << endl;
        return;
    }
    // Recorrido polimorfico: cada recurso ejecuta su propia accion
    for (int i = 0; i < numRecursos; i++) {
        recursosAsignados[i]->ejecutarAccion();
    }
}

void Mision::mostrarInfo() const {
    cout << "Mision [" << id << "] - Zona: " << zona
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
