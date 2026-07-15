#include "Recurso.h"
#include <sstream>

Recurso::Recurso(const string& id, const string& nombre)
    : id(id), nombre(nombre), disponible(true) {
}

Recurso::~Recurso() {
    // No hay memoria dinamica propia que liberar aqui; se declara virtual
    // para garantizar que las subclases liberen correctamente sus recursos.
}

string Recurso::getInfo() const {
    ostringstream oss;
    oss << "[" << id << "] " << nombre
        << " - Disponible: " << (disponible ? "Si" : "No");
    return oss.str();
}

string Recurso::getId() const {
    return id;
}

string Recurso::getNombre() const {
    return nombre;
}

bool Recurso::isDisponible() const {
    return disponible;
}

void Recurso::setDisponible(bool d) {
    disponible = d;
}
