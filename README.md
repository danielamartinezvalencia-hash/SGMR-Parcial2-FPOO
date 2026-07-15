# **SGMR — Sistema de Gestión de Misiones de Rescate**

Parcial 2 — Fundamentos de Programación Orientada a Objetos (Grupo 80\)

## **Integrantes**

* Daniela Martinez Valencia — 201928267  
* Santiago Ruiz Vanegas — 202177804

## **Descripción**

Motor lógico en C++ para el registro de recursos de emergencia (vehículos y personal), la creación de misiones de rescate y la asignación polimórfica de recursos a dichas misiones, todo operado desde un menú de consola.

## **Arquitectura de clases**

```
Recurso (abstracta)
 ├─ Vehiculo (abstracta)
 │   ├─ Ambulancia
 │   └─ Helicoptero
 └─ Personal (abstracta)
     ├─ Medico
     └─ Rescatista

Mision   -> agrega N Recurso* (no es dueña de su memoria)
Controlador -> agrega/administra N Recurso* y N Mision* (dueño real de la memoria)
```

* **Recurso**: clase base abstracta. Declara `ejecutarAccion()` como método virtual puro, lo que obliga a cada tipo concreto a implementar su propio comportamiento (polimorfismo).  
* **Vehiculo / Personal**: clases intermedias abstractas que agregan atributos comunes (placa/capacidad y especialidad respectivamente).  
* **Ambulancia, Helicoptero, Medico, Rescatista**: clases concretas, cada una implementa `ejecutarAccion()` con su salida particular.  
* **Mision**: contiene un arreglo dinámico `Recurso** recursosAsignados`. Al ejecutar la misión, recorre el arreglo e invoca `ejecutarAccion()` sobre cada elemento vía el puntero a la clase base (polimorfismo en tiempo de ejecución gracias a `virtual`). Al completarse, la misión pasa a estado **Completada** y libera sus recursos (vuelven a quedar disponibles para nuevas misiones); una misión completada no admite más recursos ni puede re-ejecutarse.  
* **Controlador**: única clase instanciada por `main.cpp`. Contiene el ciclo de menú y dos arreglos dinámicos generales (`Recurso** listaRecursos`, `Mision** listaMisiones`) que crecen manualmente (capacidad duplicada) sin usar `std::vector` ni otras colecciones de alto nivel.

### **Propiedad de la memoria (importante para evitar doble liberación)**

* El **Controlador** es el único dueño real de los objetos `Recurso` y `Mision`: los crea con `new` en el registro/creación y los libera con `delete` en su destructor.  
* La **Mision** solo *referencia* recursos ya existentes (relación de agregación, no de composición). Su destructor libera únicamente el arreglo de punteros (`delete[] recursosAsignados`) y jamás los objetos `Recurso` apuntados, evitando así una doble liberación (double free).

## **Cumplimiento de historias técnicas**

* **HT01** — Toda colección usa arreglos dinámicos de punteros (`Recurso**`, `Mision**`) alojados en el Heap con `new`, redimensionados manualmente (capacidad x2) cuando se llenan. No se usa `std::vector`.  
* **HT02** — Todos los destructores (`Controlador`, `Mision`, `Recurso` y sus subclases) son virtuales donde corresponde y liberan su memoria con `delete`/`delete[]`. Verificado sin fugas usando AddressSanitizer.  
* **HT03** — Todos los parámetros de objetos complejos se pasan por referencia (`const string&`) o puntero (`Recurso*`, `Mision*`); nunca por copia en el Stack.

## **Compilación**

```shell
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o sgmr
./sgmr
```

## **Verificación de memoria (opcional)**

```shell
g++ -std=c++17 -fsanitize=address -g -Iinclude src/*.cpp -o sgmr_asan
./sgmr_asan
```

## **Datos de prueba precargados (HU05)**

Al iniciar, el Controlador llama automáticamente a `cargarDatosPrueba()`, que instancia:

* 2 ambulancias, 1 helicóptero, 2 médicos, 2 rescatistas.  
* 2 misiones ("Ladera Siloé \- Cali" y "Río Cauca \- Zona Rural Yumbo").

Esto permite probar de inmediato las opciones 1, 4 y 5 del menú sin registrar datos manualmente.

## **Diagrama de clases (UML)**

Ver `docs/diagrama_clases.svg` (o el enlace entregado en el PDF de entrega).

