#include "Ambulancia.h"
#include <iostream>

Ambulancia::Ambulancia(const string& id, const string& nombre, const string& placa, int capacidad)
    : Vehiculo(id, nombre, placa, capacidad) {
}

Ambulancia::~Ambulancia() {
}

void Ambulancia::ejecutarAccion() {
    cout << "  -> Ambulancia [" << nombre << "]: Transportando paciente via terrestre." << endl;
}

string Ambulancia::getInfo() const {
    return "AMBULANCIA " + Vehiculo::getInfo();
}
