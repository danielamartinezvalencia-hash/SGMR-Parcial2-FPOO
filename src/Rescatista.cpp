#include "Rescatista.h"
#include <iostream>

Rescatista::Rescatista(const string& id, const string& nombre, const string& especialidad)
    : Personal(id, nombre, especialidad) {
}

Rescatista::~Rescatista() {
}

void Rescatista::ejecutarAccion() {
    cout << "  -> Rescatista [" << nombre << "]: Buscando sobrevivientes en escombros." << endl;
}

string Rescatista::getInfo() const {
    return "RESCATISTA " + Personal::getInfo();
}
