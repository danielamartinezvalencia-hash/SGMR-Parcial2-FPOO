#include "Helicoptero.h"
#include <iostream>

Helicoptero::Helicoptero(const string& id, const string& nombre, const string& placa, int capacidad)
    : Vehiculo(id, nombre, placa, capacidad) {
}

Helicoptero::~Helicoptero() {
}

void Helicoptero::ejecutarAccion() {
    cout << "  -> Helicoptero [" << nombre << "]: Realizando extraccion aerea." << endl;
}

string Helicoptero::getInfo() const {
    return "HELICOPTERO " + Vehiculo::getInfo();
}
