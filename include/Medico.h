#ifndef MEDICO_H
#define MEDICO_H

#include "Personal.h"

class Medico : public Personal {
public:
    Medico(const string& id, const string& nombre, const string& especialidad);
    virtual ~Medico();

    void ejecutarAccion() override;
    string getInfo() const override;
};

#endif
