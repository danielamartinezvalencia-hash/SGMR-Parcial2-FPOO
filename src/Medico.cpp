#include "Medico.h"
#include <iostream>

Medico::Medico(const string& id, const string& nombre, const string& especialidad)
    : Personal(id, nombre, especialidad) {
}

Medico::~Medico() {
}

void Medico::ejecutarAccion() {
    cout << "  -> Medico [" << nombre << "]: Estabilizando signos vitales." << endl;
}

string Medico::getInfo() const {
    return "MEDICO " + Personal::getInfo();
}
