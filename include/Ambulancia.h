#ifndef AMBULANCIA_H
#define AMBULANCIA_H

#include "Vehiculo.h"

class Ambulancia : public Vehiculo {
public:
    Ambulancia(const string& id, const string& nombre, const string& placa, int capacidad);
    virtual ~Ambulancia();

    void ejecutarAccion() override;
    string getInfo() const override;
};

#endif
