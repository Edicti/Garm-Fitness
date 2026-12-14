#include "pch.h"
#include <iostream>
#include <ctime>
#include "Interfaz.h"
#include "Estructuras.h"
#include "GestorGym.h" 

using namespace std;
using namespace System;



int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    InicializarFondosFitness();
    GestorGym gestor;
    gestor.Ejecutar();
    cout << "GRACIAS POR SU VISITA...\n";
    return 0;
}