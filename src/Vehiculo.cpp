#include "Vehiculo.h"
#include <sstream>

Vehiculo::Vehiculo(const string& id, const string& nombre, const string& placa, int capacidad)
    : Recurso(id, nombre), placa(placa), capacidad(capacidad) {
}

Vehiculo::~Vehiculo() {
}

string Vehiculo::getInfo() const {
    ostringstream oss;
    oss << Recurso::getInfo() << " | Placa: " << placa
        << " | Capacidad: " << capacidad;
    return oss.str();
}

string Vehiculo::getPlaca() const {
    return placa;
}

int Vehiculo::getCapacidad() const {
    return capacidad;
}
