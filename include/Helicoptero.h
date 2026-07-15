#ifndef HELICOPTERO_H
#define HELICOPTERO_H

#include "Vehiculo.h"

class Helicoptero : public Vehiculo {
public:
    Helicoptero(const string& id, const string& nombre, const string& placa, int capacidad);
    virtual ~Helicoptero();

    void ejecutarAccion() override;
    string getInfo() const override;
};

#endif
