#ifndef RESCATISTA_H
#define RESCATISTA_H

#include "Personal.h"

class Rescatista : public Personal {
public:
    Rescatista(const string& id, const string& nombre, const string& especialidad);
    virtual ~Rescatista();

    void ejecutarAccion() override;
    string getInfo() const override;
};

#endif
