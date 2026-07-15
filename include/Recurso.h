#ifndef RECURSO_H
#define RECURSO_H

#include <string>
using namespace std;

/*
 * Clase base abstracta que representa cualquier recurso del sistema
 * (vehiculos o personal). Define el contrato polimorfico ejecutarAccion(),
 * que cada subclase concreta debe implementar con su comportamiento propio.
 */
class Recurso {
protected:
    string id;
    string nombre;
    bool disponible;

public:
    Recurso(const string& id, const string& nombre);
    virtual ~Recurso();

    // Metodo polimorfico puro: cada recurso concreto define su propia accion
    virtual void ejecutarAccion() = 0;

    // Metodo virtual "impuro" que puede ser extendido por las subclases
    virtual string getInfo() const;

    string getId() const;
    string getNombre() const;
    bool isDisponible() const;
    void setDisponible(bool d);
};

#endif
