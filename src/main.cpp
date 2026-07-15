#include "Controlador.h"

/*
 * Punto de entrada del sistema. Conforme a HU04, main.cpp unicamente
 * instancia la clase Controlador e invoca su metodo de inicio; toda la
 * logica del programa queda delegada al Controlador.
 */
int main() {
    Controlador* controlador = new Controlador();
    controlador->iniciar();
    delete controlador;
    return 0;
}
