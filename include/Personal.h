#ifndef PERSONAL_H
#define PERSONAL_H

#include "Recurso.h"

/*
 * Clase intermedia abstracta para los recursos humanos
 * (Medico, Rescatista). Sigue sin implementar ejecutarAccion().
 */
class Personal : public Recurso {
protected:
    string especialidad;

public:
    Personal(const string& id, const string& nombre, const string& especialidad);
    virtual ~Personal();

    virtual string getInfo() const override;

    string getEspecialidad() const;
};

#endif
