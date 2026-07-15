#ifndef VEHICULO_H
#define VEHICULO_H

#include "Recurso.h"

/*
 * Clase intermedia abstracta para los recursos de tipo vehicular
 * (Ambulancia, Helicoptero). Sigue sin implementar ejecutarAccion(),
 * por lo que sigue siendo abstracta.
 */
class Vehiculo : public Recurso {
protected:
    string placa;
    int capacidad;

public:
    Vehiculo(const string& id, const string& nombre, const string& placa, int capacidad);
    virtual ~Vehiculo();

    virtual string getInfo() const override;

    string getPlaca() const;
    int getCapacidad() const;
};

#endif
