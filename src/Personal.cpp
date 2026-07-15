#include "Personal.h"
#include <sstream>

Personal::Personal(const string& id, const string& nombre, const string& especialidad)
    : Recurso(id, nombre), especialidad(especialidad) {
}

Personal::~Personal() {
}

string Personal::getInfo() const {
    ostringstream oss;
    oss << Recurso::getInfo() << " | Especialidad: " << especialidad;
    return oss.str();
}

string Personal::getEspecialidad() const {
    return especialidad;
}
