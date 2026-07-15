#include "Controlador.h"
#include "Ambulancia.h"
#include "Helicoptero.h"
#include "Medico.h"
#include "Rescatista.h"
#include <iostream>
#include <limits>

Controlador::Controlador()
    : numRecursos(0), capacidadRecursos(4),
      numMisiones(0), capacidadMisiones(2),
      contadorId(1) {
    listaRecursos = new Recurso*[capacidadRecursos];
    listaMisiones = new Mision*[capacidadMisiones];
    cargarDatosPrueba();
}

Controlador::~Controlador() {
    // Liberar cada mision (libera su arreglo interno de punteros, no los
    // Recurso apuntados) y luego el arreglo de punteros a Mision.
    for (int i = 0; i < numMisiones; i++) {
        delete listaMisiones[i];
    }
    delete[] listaMisiones;

    // Liberar cada Recurso (aqui si es dueño real de la memoria) y luego
    // el arreglo de punteros a Recurso.
    for (int i = 0; i < numRecursos; i++) {
        delete listaRecursos[i];
    }
    delete[] listaRecursos;

    cout << "\n[Controlador] Memoria liberada correctamente. Hasta pronto." << endl;
}

// ---------------------------------------------------------------------
// Gestion de arreglos dinamicos (HT01)
// ---------------------------------------------------------------------

void Controlador::redimensionarRecursos() {
    int nuevaCapacidad = capacidadRecursos * 2;
    Recurso** nuevoArreglo = new Recurso*[nuevaCapacidad];
    for (int i = 0; i < numRecursos; i++) {
        nuevoArreglo[i] = listaRecursos[i];
    }
    delete[] listaRecursos;
    listaRecursos = nuevoArreglo;
    capacidadRecursos = nuevaCapacidad;
}

void Controlador::redimensionarMisiones() {
    int nuevaCapacidad = capacidadMisiones * 2;
    Mision** nuevoArreglo = new Mision*[nuevaCapacidad];
    for (int i = 0; i < numMisiones; i++) {
        nuevoArreglo[i] = listaMisiones[i];
    }
    delete[] listaMisiones;
    listaMisiones = nuevoArreglo;
    capacidadMisiones = nuevaCapacidad;
}

void Controlador::agregarRecurso(Recurso* r) {
    if (numRecursos == capacidadRecursos) {
        redimensionarRecursos();
    }
    listaRecursos[numRecursos] = r;
    numRecursos++;
}

void Controlador::agregarMision(Mision* m) {
    if (numMisiones == capacidadMisiones) {
        redimensionarMisiones();
    }
    listaMisiones[numMisiones] = m;
    numMisiones++;
}

// ---------------------------------------------------------------------
// Datos quemados (HU05)
// ---------------------------------------------------------------------

void Controlador::cargarDatosPrueba() {
    agregarRecurso(new Ambulancia("AMB-1", "Ambulancia Cruz Roja 01", "VAL-101", 2));
    agregarRecurso(new Ambulancia("AMB-2", "Ambulancia Cruz Roja 02", "VAL-102", 2));
    agregarRecurso(new Helicoptero("HEL-1", "Helicoptero Rescate 01", "HEL-900", 4));
    agregarRecurso(new Medico("MED-1", "Dra. Ana Gomez", "Medicina de Urgencias"));
    agregarRecurso(new Medico("MED-2", "Dr. Luis Rojas", "Trauma"));
    agregarRecurso(new Rescatista("RES-1", "Carlos Perez", "Busqueda y Rescate Urbano"));
    agregarRecurso(new Rescatista("RES-2", "Maria Diaz", "Rescate en Alturas"));
    contadorId = 3; // proximo consecutivo disponible tras los datos quemados

    agregarMision(new Mision("MIS-1", "Ladera Siloe - Cali"));
    agregarMision(new Mision("MIS-2", "Rio Cauca - Zona Rural Yumbo"));
}

// ---------------------------------------------------------------------
// Busqueda auxiliar
// ---------------------------------------------------------------------

Recurso* Controlador::buscarRecursoPorId(const string& id) {
    for (int i = 0; i < numRecursos; i++) {
        if (listaRecursos[i]->getId() == id) {
            return listaRecursos[i];
        }
    }
    return nullptr;
}

Mision* Controlador::buscarMisionPorId(const string& id) {
    for (int i = 0; i < numMisiones; i++) {
        if (listaMisiones[i]->getId() == id) {
            return listaMisiones[i];
        }
    }
    return nullptr;
}

// ---------------------------------------------------------------------
// Menu principal (HU04)
// ---------------------------------------------------------------------

void Controlador::mostrarMenu() {
    cout << "\n=========== SGMR - Sistema de Gestion de Misiones de Rescate ===========\n";
    cout << "1. Ver recursos\n";
    cout << "2. Registrar recurso\n";
    cout << "3. Crear Mision\n";
    cout << "4. Asignar recurso a mision\n";
    cout << "5. Ejecutar mision\n";
    cout << "6. Salir\n";
    cout << "==========================================================================\n";
    cout << "Seleccione una opcion: ";
}

void Controlador::iniciar() {
    int opcion = 0;
    do {
        mostrarMenu();
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida. Intente de nuevo." << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (opcion) {
            case 1: opcionVerRecursos(); break;
            case 2: opcionRegistrarRecurso(); break;
            case 3: opcionCrearMision(); break;
            case 4: opcionAsignarRecurso(); break;
            case 5: opcionEjecutarMision(); break;
            case 6: cout << "\nCerrando el sistema..." << endl; break;
            default: cout << "Opcion no valida. Intente de nuevo." << endl; break;
        }
    } while (opcion != 6);
}

// ---------------------------------------------------------------------
// Opciones del menu
// ---------------------------------------------------------------------

void Controlador::opcionVerRecursos() {
    cout << "\n--- Recursos registrados (" << numRecursos << ") ---\n";
    if (numRecursos == 0) {
        cout << "No hay recursos registrados." << endl;
        return;
    }
    for (int i = 0; i < numRecursos; i++) {
        cout << i + 1 << ". " << listaRecursos[i]->getInfo() << endl;
    }

    cout << "\n--- Misiones registradas (" << numMisiones << ") ---\n";
    for (int i = 0; i < numMisiones; i++) {
        listaMisiones[i]->mostrarInfo();
    }
}

void Controlador::opcionRegistrarRecurso() {
    cout << "\n--- Registrar nuevo recurso ---\n";
    cout << "1. Ambulancia\n2. Helicoptero\n3. Medico\n4. Rescatista\n";
    cout << "Seleccione el tipo: ";
    int tipo;
    if (!(cin >> tipo)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string nombre;
    Recurso* nuevo = nullptr;

    switch (tipo) {
        case 1: {
            string placa;
            int capacidad;
            cout << "Nombre de la ambulancia: ";
            getline(cin, nombre);
            cout << "Placa: ";
            getline(cin, placa);
            cout << "Capacidad (num. pacientes): ";
            if (!(cin >> capacidad) || capacidad <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Capacidad invalida. Registro cancelado." << endl;
                return;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string id = "AMB-" + to_string(++contadorId);
            nuevo = new Ambulancia(id, nombre, placa, capacidad);
            break;
        }
        case 2: {
            string placa;
            int capacidad;
            cout << "Nombre del helicoptero: ";
            getline(cin, nombre);
            cout << "Placa/Matricula: ";
            getline(cin, placa);
            cout << "Capacidad (num. pasajeros): ";
            if (!(cin >> capacidad) || capacidad <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Capacidad invalida. Registro cancelado." << endl;
                return;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string id = "HEL-" + to_string(++contadorId);
            nuevo = new Helicoptero(id, nombre, placa, capacidad);
            break;
        }
        case 3: {
            string especialidad;
            cout << "Nombre del medico: ";
            getline(cin, nombre);
            cout << "Especialidad: ";
            getline(cin, especialidad);
            string id = "MED-" + to_string(++contadorId);
            nuevo = new Medico(id, nombre, especialidad);
            break;
        }
        case 4: {
            string especialidad;
            cout << "Nombre del rescatista: ";
            getline(cin, nombre);
            cout << "Especialidad: ";
            getline(cin, especialidad);
            string id = "RES-" + to_string(++contadorId);
            nuevo = new Rescatista(id, nombre, especialidad);
            break;
        }
        default:
            cout << "Tipo no valido." << endl;
            return;
    }

    agregarRecurso(nuevo);
    cout << "Recurso registrado exitosamente con id [" << nuevo->getId() << "]." << endl;
}

void Controlador::opcionCrearMision() {
    cout << "\n--- Crear nueva mision ---\n";
    string zona;
    cout << "Zona / descripcion de la emergencia: ";
    getline(cin, zona);
    string id = "MIS-" + to_string(numMisiones + 1) + "-" + to_string(++contadorId);
    Mision* nueva = new Mision(id, zona);
    agregarMision(nueva);
    cout << "Mision creada exitosamente con id [" << id << "]." << endl;
}

void Controlador::opcionAsignarRecurso() {
    if (numMisiones == 0) {
        cout << "\nNo hay misiones creadas. Cree una mision primero." << endl;
        return;
    }
    if (numRecursos == 0) {
        cout << "\nNo hay recursos registrados." << endl;
        return;
    }

    cout << "\n--- Misiones disponibles ---\n";
    for (int i = 0; i < numMisiones; i++) {
        cout << i + 1 << ". [" << listaMisiones[i]->getId() << "] " << listaMisiones[i]->getZona() << endl;
    }
    cout << "Ingrese el id de la mision: ";
    string idMision;
    getline(cin, idMision);
    Mision* mision = buscarMisionPorId(idMision);
    if (mision == nullptr) {
        cout << "Mision no encontrada." << endl;
        return;
    }
    if (mision->isCompletada()) {
        cout << "La mision [" << mision->getId()
             << "] ya fue completada; no admite nuevos recursos." << endl;
        return;
    }

    cout << "\n--- Recursos disponibles ---\n";
    for (int i = 0; i < numRecursos; i++) {
        if (listaRecursos[i]->isDisponible()) {
            cout << "  " << listaRecursos[i]->getInfo() << endl;
        }
    }
    cout << "Ingrese el id del recurso a asignar: ";
    string idRecurso;
    getline(cin, idRecurso);
    Recurso* recurso = buscarRecursoPorId(idRecurso);
    if (recurso == nullptr) {
        cout << "Recurso no encontrado." << endl;
        return;
    }
    if (!recurso->isDisponible()) {
        cout << "El recurso ya esta asignado a otra mision." << endl;
        return;
    }

    // Asignacion polimorfica: la Mision guarda el recurso bajo el tipo
    // generico Recurso*, sin perder sus propiedades especificas.
    mision->asignarRecurso(recurso);
    cout << "Recurso [" << recurso->getId() << "] asignado a la mision ["
         << mision->getId() << "]." << endl;
}

void Controlador::opcionEjecutarMision() {
    if (numMisiones == 0) {
        cout << "\nNo hay misiones creadas." << endl;
        return;
    }
    cout << "\n--- Misiones disponibles ---\n";
    for (int i = 0; i < numMisiones; i++) {
        cout << i + 1 << ". [" << listaMisiones[i]->getId() << "] " << listaMisiones[i]->getZona() << endl;
    }
    cout << "Ingrese el id de la mision a ejecutar: ";
    string idMision;
    getline(cin, idMision);
    Mision* mision = buscarMisionPorId(idMision);
    if (mision == nullptr) {
        cout << "Mision no encontrada." << endl;
        return;
    }
    mision->ejecutarMisionOperativa();
}
