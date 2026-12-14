#pragma once
#include <iostream>
#include <string>
#include "Objetos.h"
#include "Matrices.h"
using namespace System;
using namespace std;


inline bool ValidarCredenciales(const string& n, const string& c, int d) {
    string strDNI = to_string(d);


    if (n.length() < 3 || c.length() < 3) {
        cout << "\n\t\t\t\t[ERROR] Usuario y contrasena deben tener al menos 3 caracteres.\n";
        return false;
    }


    if (strDNI.length() != 8 || d < 10000000 || d > 99999999) {
        cout << "\n\t\t\t\t[ERROR] El DNI debe ser un numero valido de 8 digitos.\n";
        return false;
    }


    if (n == c || n == strDNI || c == strDNI) {
        cout << "\n\t\t\t\t[ERROR] Usuario, contrasena y DNI no pueden ser iguales entre si.\n";
        return false;
    }

    return true;
}

auto Menu = [](int op) {
    genera_mapa(m_inicio);
    cursor(0, 15);
    Console::BackgroundColor = ConsoleColor::Red;
    Console::ForegroundColor = ConsoleColor::Red;
    cout << "\t\t\t\t\t--------------------------------------\n";
    Console::ForegroundColor = ConsoleColor::Red;
    cout << "\t\t\t\t\t||||||";
    Console::BackgroundColor = ConsoleColor::White;
    Console::ForegroundColor = ConsoleColor::DarkGreen;
    cout << "  <<< VIDA ";
    Console::ForegroundColor = ConsoleColor::DarkYellow;
    cout << "SALUDABLE >>>  ";
    Console::ForegroundColor = ConsoleColor::Red;
    Console::BackgroundColor = ConsoleColor::Red;
    cout << "||||||\n";
    Console::ForegroundColor = ConsoleColor::Red;
    cout << "\t\t\t\t\t--------------------------------------\n\n\n\n\n";
    Console::ForegroundColor = ConsoleColor::Black;
    Console::BackgroundColor = ConsoleColor::Yellow;
    cout << "\t\t\t\t\t                                   \n";
    cout << "\t\t\t\t\t      Por favor, elige una opcion  \n";
    cout << "\t\t\t\t\t                                   \n\n\n";
    cout << "\t\t\t\t\t                                   \n";
    cout << "\t\t\t\t\t      1. Iniciar Sesion            \n";
    cout << "\t\t\t\t\t      2. Creditos                  \n";
    cout << "\t\t\t\t\t      3. Registro de Usuarios      \n";
    cout << "\t\t\t\t\t      0. Salir                     \n";
    cout << "\t\t\t\t\t      -> "; cin >> op;
    cout << "\t\t\t\t\t                                   \n";
    return op;
    };

Usuario* IniciarSesion(ListaUsuarios<Usuario*>& lst) {
    system("cls"); //O(1)
    string n = "", c = ""; //O(1)
    int d = 0; //O(1)
    genera_mapa(m_inicio_sesion); //O(1)
    cursor(0, 20);
    cout << "\t\t\t\t Usuario: "; cin >> n; //O(1)
    cout << "\n\t\t\t\t Contrasena: "; cin >> c; //O(1)
    cout << "\n\t\t\t\t DNI: "; cin >> d; //O(1)

    if (cin.fail()) { //O(1)
        cin.clear(); //O(1)
        cin.ignore(1000, '\n'); //O(1)
        cursor(0, 30);
        cout << "\n\t\t\t\t[ERROR] El DNI debe ser un valor numerico.\n"; //O(1)
        system("pause>0"); //O(1)
        return nullptr; //O(1)
    }

    if (!ValidarCredenciales(n, c, d)) { //O(1)
        system("pause>0"); //O(1)
        return nullptr; //O(1)
    }

    Usuario* encontrado = lst.Obtener_Usuario(n, c, d); //O(n)
    if (lst.longitud() == 0) { //O(1)
        cursor(0, 30);
        cout << "\n\t\t\t\tUSUARIO NUEVO REGISTRADO!\n"; //O(1)
        lst.Agregar_Inicio(new Usuario(n, c, d)); //O(1)
    }
    else if (encontrado == nullptr && lst.Buscar_Por_DNI(d)) { //O(n)
        cursor(0, 30);
        cout << "\n\t\t\t\tEL USUARIO/DNI YA EXISTE EN EL SISTEMA\nNOMBRE Y/O CLAVE INCORRECTOS\n"; //O(1)
        system("pause>0"); //O(1)
        return nullptr; //O(1)
    }
    else if (encontrado == nullptr) { //O(1)
        cursor(0, 30);
        cout << "\n\t\t\t\tUSUARIO NUEVO REGISTRADO!\n"; //O(1)
        lst.Agregar_Inicio(new Usuario(n, c, d)); //O(1)
    }
    else { //O(1)
        cursor(0, 30);
        cout << "\n\t\t\t\tINICIANDO SESION...\n"; //O(1)
    }
    cout << "\n\t\t\t\tPresione para continuar..."; //O(1)
    system("pause>0"); //O(1)
    return lst.Obtener_Usuario(n, c, d); //O(n)
}

auto MenuActividades = [](int op, Usuario*& u, Nodo<Actividad*>* temp) {
    cursor(0, 5);
    Console::BackgroundColor = ConsoleColor::Red;
    Console::ForegroundColor = ConsoleColor::Red;
    cout << "\t\t\t\t---------------------------------------\n\t\t\t\t|||||";
    Console::BackgroundColor = ConsoleColor::White;
    Console::ForegroundColor = ConsoleColor::DarkGreen;
    cout << " <<< ACTIVIDADES ";
    Console::ForegroundColor = ConsoleColor::DarkYellow;
    cout << "DIARIAS >>> ";
    Console::ForegroundColor = ConsoleColor::Red;
    Console::BackgroundColor = ConsoleColor::Red;
    cout << "|||||\n\t\t\t\t---------------------------------------\n\n\n";
    Console::ForegroundColor = ConsoleColor::Black;
    Console::BackgroundColor = ConsoleColor::Yellow;
    u->obtener_Actividades()->MostrarUna(temp);
    cout << "\t\t\t\t-----------------------------------\n";
    cout << "\t\t\t\t||||| 1. Agregar Nueva Actividad  |\n";
    cout << "\t\t\t\t||||| 2. Siguiente                |\n";
    cout << "\t\t\t\t||||| 3. TODAS LAS ACTIVIDADES    |\n";
    cout << "\t\t\t\t||||| 0. REGRESAR                 |\n";
    cout << "\t\t\t\t||||| Opcion: -> "; op = LeerOpcionAnimada(AnimarActividades, m_actividades);
    return op;
    };

void Actividades(Usuario*& u) {
    Console::ForegroundColor = ConsoleColor::Black;
    Console::BackgroundColor = ConsoleColor::Yellow;
    string n = "", f = "";
    float d = 0.0f;
    int c = 0, t = 0, op = -1;
    Nodo<Actividad*>* temp = u->obtener_Actividades()->Get_Inicio();
    while (op != 0) {
        system("cls");
        genera_mapa(m_actividades); //  Fondo Carrusel - Actividades
        op = MenuActividades(op, u, temp);
        switch (op) {
        case 1:
            system("cls");
            genera_mapa(m_actividades);
            cursor(0, 10);
            cout << "\t\t\t\t||||| Nombre: "; cin >> n;
            cout << "\n\t\t\t\t||||| Fecha: "; cin >> f;
            cout << "\n\t\t\t\t||||| Distancia: "; cin >> d;
            cout << "\n\t\t\t\t||||| Calorias: "; cin >> c;
            cout << "\n\t\t\t\t||||| Tiempo: "; cin >> t;
            u->obtener_Actividades()->Agregar_Inicio(new Actividad(n, f, d, c, t));
            temp = u->obtener_Actividades()->Get_Inicio();
            break;
        case 2:
            if (temp != nullptr) temp = temp->siguiente;
            break;
        case 3:
            system("cls");
            u->obtener_Actividades()->Mostrar();
            break;
        }
        cout << "\n\t\t\t\tPresione para continuar...";
        system("pause>0");
    }
}

auto MenuEntrenamiento = [](int op, Usuario*& u) {
    cursor(0, 5);
    Console::BackgroundColor = ConsoleColor::Red;
    Console::ForegroundColor = ConsoleColor::Red;
    cout << "\t\t\t\t----------------------------------------\n\t\t\t\t|||||";
    Console::BackgroundColor = ConsoleColor::White;
    Console::ForegroundColor = ConsoleColor::DarkGreen;
    cout << " <<< EVENTOS ";
    Console::ForegroundColor = ConsoleColor::DarkYellow;
    cout << "DISPONIBLES " << u->obtener_Eventos()->longitud() << " >>>";
    Console::ForegroundColor = ConsoleColor::Red;
    Console::BackgroundColor = ConsoleColor::Red;
    cout << "|||||\n\t\t\t\t----------------------------------------\n\n\n";
    Console::ForegroundColor = ConsoleColor::Black;
    Console::BackgroundColor = ConsoleColor::Yellow;
    if (!u->obtener_Eventos()->EsVacia())
        u->obtener_Eventos()->VerPrimero();
    cout << "\t\t\t\t||||| 1. Programar nuevo evento              |\n";
    cout << "\t\t\t\t||||| 2. Mostrar todos los eventos           |\n";
    cout << "\t\t\t\t||||| 3. MARCAR EVENTO ACTUAL COMO COMPLETADO|\n";
    cout << "\t\t\t\t||||| 0. REGRESAR                            |\n";
    cout << "\t\t\t\t||||| -> "; op = LeerOpcionAnimada(AnimarEntrenamiento, m_entrenamiento);
    return op;
    };

void Entrenamiento(Usuario*& u) {
    string n = "";
    int f = 0, h = 0, op = -1;
    Evento* e = nullptr;
    while (op != 0) {
        system("cls");
        genera_mapa(m_entrenamiento); // Fondo Eventos - Entrenamientos
        op = MenuEntrenamiento(op, u);
        switch (op) {
        case 1:
            cout << "\n\t\t\t\t||||| Nombre: "; cin >> n;
            cout << "\n\t\t\t\t||||| Fecha: "; cin >> f;
            cout << "\n\t\t\t\t||||| Hora: "; cin >> h;
            u->obtener_Eventos()->Agregar(new Evento(n, f, h));
            break;
        case 2:
            u->obtener_Eventos()->Ver();
            break;
        case 3:
            if (u->obtener_Eventos()->EsVacia()) break;
            e = u->obtener_Eventos()->Sacar();
            if (e != nullptr) {
                e->Mostrar();
                delete e;
                e = nullptr;
            }
            break;
        }
        cout << "\n\t\t\t\tPresione para continuar...";
        system("pause>0");
    }
}

auto MenuRutas = [](int op) {
    cursor(0, 8);
    Console::BackgroundColor = ConsoleColor::Yellow;
    Console::ForegroundColor = ConsoleColor::Black;
    cout << "\t\t\t\t||||| 1. Agregar Nueva Ruta |\n";
    cout << "\t\t\t\t||||| 2. Mostrar Ruta       |\n";
    cout << "\t\t\t\t||||| 3. Eliminar FINAL     |\n";
    cout << "\t\t\t\t||||| 4. Eliminar INICIO    |\n";
    cout << "\t\t\t\t||||| 0. REGRESAR           |\n";
    cout << "\t\t\t\t||||| -> "; op = LeerOpcionAnimada(AnimarRutas, m_rutas_act);
    return op;
    };

void GestorRutas(Usuario*& u) {
    string n = "";
    float d = 0.0f;
    int t = 0, op = -1;
    while (op != 0) {
        system("cls");
        genera_mapa(m_rutas_act); // Fondo Rutas - Actividades
        op = MenuRutas(op);
        switch (op) {
        case 1:
            cout << "\t\t\t\t||||| Nombre: "; cin >> n;
            cout << "\n\t\t\t\t||||| Distancia: "; cin >> d;
            cout << "\n\t\t\t\t||||| Tiempo: "; cin >> t;
            u->obtener_Rutas()->Agregar_Inicio(new Ruta(n, d, t));
            u->GuardarTiempo(u->obtener_Rutas()->longitud() - 1);
            u->GuardarDistancia(u->obtener_Rutas()->longitud() - 1);
            break;
        case 2:
            u->obtener_Rutas()->Mostrar();
            break;
        case 3:
            u->obtener_Rutas()->EliminarFinal();
            break;
        case 4:
            u->obtener_Rutas()->EliminarInicio();
            break;
        }
        cout << "\n\t\t\t\tPresione para continuar...";
        system("pause>0");
    }
}

void MenuTiempos(int& op) {
    cout << "\n\t\t\t\tTOP MEJORES RUTAS\n";
    cout << "\t\t\t\t[1] ORDENAR POR TIEMPO\n";
    cout << "\t\t\t\t[2] ORDENAR POR DISTANCIA\n";
    cout << "\t\t\t\t[0] REGRESAR\n";
    cout << "\t\t\t\tOpcion: "; cin >> op;
}

void AnalisisEficienciaCalorica(Usuario*& u) {
    system("cls"); //O(1)
    genera_mapa(m_calorias); // [6] Fondo Analisis Eficiencia Calorica
    cursor(0, 6);
    Console::BackgroundColor = ConsoleColor::Yellow; //O(1)
    Console::ForegroundColor = ConsoleColor::Black; //O(1)

    cout << "\t\t\t\t==================================================\n"; //O(1)
    cout << "\t\t\t\t  [8] ANALISIS DE EFICIENCIA Y PERFIL CALORICO    \n"; //O(1)
    cout << "\t\t\t\t==================================================\n\n"; //O(1)

    if (u->obtener_Actividades()->EsVacia()) { //O(1)
        cout << "\t\t\t\tNo hay data de actividades registrada.\n"; //O(1)
        system("pause>0"); //O(1)
        return; //O(1)
    }

    float totalCalorias = u->obtener_Actividades()->Sumar([](Actividad* a) { return static_cast<float>(a->getCalorias()); }); //O(n)
    float totalTiempo = u->obtener_Actividades()->Sumar([](Actividad* a) { return static_cast<float>(a->getTiempo()); }); //O(n)
    float totalDistancia = u->obtener_Actividades()->Sumar([](Actividad* a) { return a->getDistancia(); }); //O(n)

    float quemaPorMinuto = (totalTiempo > 0) ? (totalCalorias / totalTiempo) : 0; //O(1)
    float ritmoMedio = (totalDistancia > 0) ? (totalTiempo / totalDistancia) : 0; //O(1)

    int sesionesIntensas = u->obtener_Actividades()->ContarSi([](Actividad* a) { //O(n)
        return a->getCalorias() >= 200;
        });

    cout << "\t\t\t\t[*] METRICAS DE RENDIMIENTO DE " << u->obtenerNOMBRE() << ":\n"; //O(1)
    cout << "\t\t\t\t - Calorias acumuladas        : " << totalCalorias << " kcal\n"; //O(1)
    cout << "\t\t\t\t - Tiempo de ejercicio total  : " << totalTiempo << " min\n"; //O(1)
    cout << "\t\t\t\t - Indice de quema energetica : " << quemaPorMinuto << " kcal/min\n"; //O(1)
    cout << "\t\t\t\t - Ritmo promedio de carrera  : " << ritmoMedio << " min/km\n"; //O(1)
    cout << "\t\t\t\t - Sesiones de alta intensidad: " << sesionesIntensas << " de " << u->obtener_Actividades()->longitud() << "\n\n"; //O(1)

    cout << "\t\t\t\t[!] DIAGNOSTICO DEL ANALISTA:\n"; //O(1)
    if (quemaPorMinuto >= 8.0f) cout << "\t\t\t\t [Excelente] Alta eficiencia metabolica y ritmo sostenido.\n"; //O(1)
    else if (quemaPorMinuto >= 4.0f) cout << "\t\t\t\t [Moderado] Zona aerobica adecuada para resistencia.\n"; //O(1)
    else cout << "\t\t\t\t [Bajo] Ritmo regenerativo o baja intensidad.\n"; //O(1)

    cout << "\n\t\t\t\tPresione para continuar..."; //O(1)
    system("pause>0"); //O(1)
}

void TableroPredictivoMetas(Usuario*& u) {
    system("cls");
    genera_mapa(m_proyeccion); // [7] Fondo Proyeccion Predictiva Metas
    cursor(0, 6);
    Console::BackgroundColor = ConsoleColor::Yellow;
    Console::ForegroundColor = ConsoleColor::Black;

    cout << "\t\t\t\t==================================================\n";
    cout << "\t\t\t\t [9] TABLERO PREDICTIVO Y PROYECCION DE METAS     \n";
    cout << "\t\t\t\t==================================================\n\n";

    int totalEventos = u->obtener_Eventos()->longitud();
    int eventosPendientes = u->obtener_Eventos()->ContarSi([](Evento* e) {
        return e->getEstado() == "PENDIENTE";
        });

    float kmTotalRutas = 0.0f;
    u->obtener_Rutas()->ParaCada([&kmTotalRutas](Ruta* r) {
        kmTotalRutas += r->ladistancia();
        });
    int cantRutas = u->obtener_Rutas()->longitud();
    float kmPromedio = (cantRutas > 0) ? (kmTotalRutas / cantRutas) : 0.0f;
    float proyeccionMensual = kmPromedio * 12.0f;

    cout << "\t\t\t\t[+] CUMPLIMIENTO DE ENTRENAMIENTO:\n";
    cout << "\t\t\t\t - Eventos agendados en cola  : " << totalEventos << "\n";
    cout << "\t\t\t\t - Eventos pendientes         : " << eventosPendientes << "\n\n";

    cout << "\t\t\t\t[>] PROYECCION METRICA A 30 DIAS:\n";
    cout << "\t\t\t\t - Distancia media por ruta   : " << kmPromedio << " km\n";
    cout << "\t\t\t\t - Volumen estimado mensual   : " << proyeccionMensual << " km\n\n";

    cout << "\t\t\t\t[#] DISTRIBUCION DE RUTAS (Largas vs Cortas):\n";
    int largas = u->obtener_Rutas()->ContarSi([](Ruta* r) { return r->ladistancia() >= 75.0f; });
    int cortas = cantRutas - largas;
    cout << "\t\t\t\t [Largas >=75km] : " << largas << " ";
    for (int i = 0; i < largas; i++) cout << "#";
    cout << "\n\t\t\t\t [Cortas <75km]  : " << cortas << " ";
    for (int i = 0; i < cortas; i++) cout << "#";
    cout << "\n";

    cout << "\n\t\t\t\tPresione para continuar...";
    system("pause>0");
}


auto MenuMetas = [](int op) {
    Console::BackgroundColor = ConsoleColor::Yellow;
    Console::ForegroundColor = ConsoleColor::Black;
    cout << "\t\t\t\t||||| 1. Agregar Nueva Meta      |\n";
    cout << "\t\t\t\t||||| 2. Ver metas y progreso    |\n";
    cout << "\t\t\t\t||||| 3. Eliminar ultima meta    |\n";
    cout << "\t\t\t\t||||| 0. REGRESAR                |\n";
    cout << "\t\t\t\t||||| -> "; op = LeerOpcionAnimada(AnimarMetas, m_metas_dist);
    return op;
    };

void Metas(Usuario*& u) {
    string n = "";
    float km = 0.0f;
    int op = -1;
    while (op != 0) {
        system("cls");
        genera_mapa(m_metas_dist); // Fondo Metas de distancia
        cursor(0, 6);
        Console::ForegroundColor = ConsoleColor::Black;
        Console::BackgroundColor = ConsoleColor::Yellow;
        cout << "\t\t\t\t-----------------------------------\n";
        cout << "\t\t\t\t||||| MIS METAS DE DISTANCIA      |\n";
        cout << "\t\t\t\t-----------------------------------\n\n";
        op = MenuMetas(op);
        switch (op) {
        case 1:
            n = LeerTexto("\n\t\t\t\t||||| Nombre de la meta: ");
            km = LeerFlotante("\t\t\t\t||||| Kilometros objetivo: ");
            if (n == "" || km <= 0) {
                cout << "\n\t\t\t\t[ERROR] Ingrese un nombre y un objetivo mayor a 0.\n";
            }
            else {
                u->obtener_Metas()->Agregar_Inicio(new Meta(n, km));
                cout << "\n\t\t\t\tMETA REGISTRADA!\n";
            }
            break;
        case 2: {
            float total = u->DistanciaTotalRutas();
            cout << "\n\t\t\t\tDistancia acumulada en tus rutas: " << total << " km\n\n";
            if (u->obtener_Metas()->EsVacia()) {
                cout << "\t\t\t\tNo tienes metas registradas.\n";
            }
            else {
                Nodo<Meta*>* temp = u->obtener_Metas()->Get_Inicio();
                while (temp != nullptr) {
                    temp->valor->MostrarConProgreso(total);
                    cout << endl;
                    temp = temp->siguiente;
                }
            }
            break;
        }
        case 3:
            if (u->obtener_Metas()->EsVacia()) {
                cout << "\n\t\t\t\tNo hay metas para eliminar.\n";
            }
            else {
                u->obtener_Metas()->EliminarInicio();
                cout << "\n\t\t\t\tULTIMA META ELIMINADA\n";
            }
            break;
        }
        cout << "\n\t\t\t\tPresione para continuar...";
        system("pause>0");
    }
}


void PatronesEntrenamiento(Usuario*& u) {
    system("cls");
    genera_mapa(m_patrones); // Fondo Patrones - Entrenamientos
    cursor(0, 6);
    Console::BackgroundColor = ConsoleColor::Yellow;
    Console::ForegroundColor = ConsoleColor::Black;

    cout << "\t\t\t\t==================================================\n";
    cout << "\t\t\t\t [11] PATRONES DE ENTRENAMIENTO (RECURSIVIDAD)    \n";
    cout << "\t\t\t\t==================================================\n\n";

    if (u->obtener_Actividades()->EsVacia()) {
        cout << "\t\t\t\tNo hay actividades registradas.\n";
        cout << "\n\t\t\t\tPresione para continuar...";
        system("pause>0");
        return;
    }

    int minCal = LeerEntero("\t\t\t\tCalorias minimas para sesion intensa: ");
    cout << "\n";
    AnalizadorPatrones analizador;
    analizador.MostrarPatrones(u->obtener_Actividades(), minCal);

    cout << "\n\t\t\t\tPresione para continuar...";
    system("pause>0");
}


void RutasOrdenadas(Usuario*& u) {
    int op = -1;
    while (op != 0) {
        system("cls");
        genera_mapa(m_rutas_ord); //  Fondo Rutas ordenadas
        cursor(0, 6);
        Console::BackgroundColor = ConsoleColor::Yellow;
        Console::ForegroundColor = ConsoleColor::Black;
        cout << "\t\t\t\t==================================================\n";
        cout << "\t\t\t\t [12] RUTAS ORDENADAS (QUICKSORT)                 \n";
        cout << "\t\t\t\t==================================================\n\n";
        cout << "\t\t\t\t[1] Menor a mayor TIEMPO\n";
        cout << "\t\t\t\t[2] Menor a mayor DISTANCIA\n";
        cout << "\t\t\t\t[3] Mayor a menor DISTANCIA\n";
        cout << "\t\t\t\t[4] Menor a mayor TIEMPO (MergeSort)\n";
        cout << "\t\t\t\t[5] Mayor a menor DISTANCIA (HeapSort)\n";
        cout << "\t\t\t\t[0] REGRESAR\n";
        op = LeerEntero("\t\t\t\tOpcion: ");
        cout << "\n";
        switch (op) {
        case 1:
            Ordenador<Ruta*>::MostrarOrdenado(u->obtener_Rutas(),
                [](Ruta* a, Ruta* b) { return a->eltiempo() < b->eltiempo(); });
            break;
        case 2:
            Ordenador<Ruta*>::MostrarOrdenado(u->obtener_Rutas(),
                [](Ruta* a, Ruta* b) { return a->ladistancia() < b->ladistancia(); });
            break;
        case 3:
            Ordenador<Ruta*>::MostrarOrdenado(u->obtener_Rutas(),
                [](Ruta* a, Ruta* b) { return a->ladistancia() > b->ladistancia(); });
            break;
        case 4:
            Ordenador<Ruta*>::MostrarOrdenadoMerge(u->obtener_Rutas(),
                [](Ruta* a, Ruta* b) { return a->eltiempo() < b->eltiempo(); });
            break;
        case 5:
            Ordenador<Ruta*>::MostrarOrdenadoHeap(u->obtener_Rutas(),
                [](Ruta* a, Ruta* b) { return a->ladistancia() > b->ladistancia(); });
            break;
        case 0:
            break;
        default:
            cout << "\t\t\t\tOPCION NO VALIDA!\n";
            break;
        }
        if (op != 0) {
            cout << "\n\t\t\t\tPresione para continuar...";
            system("pause>0");
        }
    }
}


void PerfilGarmin2(Usuario*& u) {
    int op = -1;
    while (op != 0) {
        system("cls");
        genera_mapa(m_perfil); // Fondo Perfil Garmin 
        cursor(0, 6);
        Console::ForegroundColor = ConsoleColor::Black;
        Console::BackgroundColor = ConsoleColor::Yellow;
        cout << "\t\t\t\t-----------------------------------\n";
        cout << "\t\t\t\t||||| MAS REGISTROS                |\n";
        cout << "\t\t\t\t-----------------------------------\n";
        cout << "\t\t\t\tZapatillas: " << u->obtener_Zapatillas()->longitud()
            << " | Sueno: " << u->obtener_Suenos()->longitud()
            << " | Agua: " << u->obtener_Hidrataciones()->longitud() << "\n";
        cout << "\t\t\t\tRecords: " << u->obtener_Records()->longitud()
            << " | Comidas: " << u->obtener_Comidas()->longitud() << "\n\n";
        cout << "\t\t\t\t||||| 1. Agregar zapatilla        |\n";
        cout << "\t\t\t\t||||| 2. Registrar sueno          |\n";
        cout << "\t\t\t\t||||| 3. Registrar agua           |\n";
        cout << "\t\t\t\t||||| 4. Agregar record personal  |\n";
        cout << "\t\t\t\t||||| 5. Registrar comida         |\n";
        cout << "\t\t\t\t||||| 6. VER TODO                 |\n";
        cout << "\t\t\t\t||||| 0. REGRESAR                 |\n";
        cout << "\t\t\t\t||||| -> "; op = LeerOpcionAnimada(AnimarPerfil, m_perfil);
        cout << "\n";
        switch (op) {
        case 1: {
            string m = LeerTexto("\t\t\t\t||||| Modelo de la zapatilla: ");
            float km = LeerFlotante("\t\t\t\t||||| Km usados: ");
            if (m == "" || km < 0) cout << "\n\t\t\t\t[ERROR] Ingrese un modelo y km mayores o iguales a 0.\n";
            else {
                u->obtener_Zapatillas()->Agregar_Inicio(new Zapatilla(m, km));
                cout << "\n\t\t\t\tZAPATILLA REGISTRADA!\n";
            }
            break;
        }
        case 2: {
            string f = LeerTexto("\t\t\t\t||||| Fecha (dd/mm/aaaa): ");
            float h = LeerFlotante("\t\t\t\t||||| Horas dormidas (0-24): ");
            if (f == "" || h < 0 || h > 24) cout << "\n\t\t\t\t[ERROR] Ingrese una fecha y horas entre 0 y 24.\n";
            else {
                u->obtener_Suenos()->Agregar_Inicio(new Sueno(f, h));
                cout << "\n\t\t\t\tSUENO REGISTRADO!\n";
            }
            break;
        }
        case 3: {
            string f = LeerTexto("\t\t\t\t||||| Fecha (dd/mm/aaaa): ");
            float l = LeerFlotante("\t\t\t\t||||| Litros de agua: ");
            if (f == "" || l <= 0) cout << "\n\t\t\t\t[ERROR] Ingrese una fecha y litros mayores a 0.\n";
            else {
                u->obtener_Hidrataciones()->Agregar_Inicio(new Hidratacion(f, l));
                cout << "\n\t\t\t\tAGUA REGISTRADA!\n";
            }
            break;
        }
        case 4: {
            string p = LeerTexto("\t\t\t\t||||| Prueba (ejemplo 5K): ");
            int t = LeerEntero("\t\t\t\t||||| Mejor tiempo (min): ");
            if (p == "" || t <= 0) cout << "\n\t\t\t\t[ERROR] Ingrese una prueba y un tiempo mayor a 0.\n";
            else {
                u->obtener_Records()->Agregar_Inicio(new RecordPersonal(p, t));
                cout << "\n\t\t\t\tRECORD REGISTRADO!\n";
            }
            break;
        }
        case 5: {
            string n = LeerTexto("\t\t\t\t||||| Nombre de la comida: ");
            int c = LeerEntero("\t\t\t\t||||| Calorias: ");
            if (n == "" || c <= 0) cout << "\n\t\t\t\t[ERROR] Ingrese un nombre y calorias mayores a 0.\n";
            else {
                u->obtener_Comidas()->Agregar_Inicio(new Comida(n, c));
                cout << "\n\t\t\t\tCOMIDA REGISTRADA!\n";
            }
            break;
        }
        case 6:
            cout << "\t\t\t\t--- ZAPATILLAS ---\n";
            if (u->obtener_Zapatillas()->EsVacia()) cout << "\t\t\t\t(vacio)\n"; else u->obtener_Zapatillas()->Mostrar();
            cout << "\t\t\t\t--- SUENO ---\n";
            if (u->obtener_Suenos()->EsVacia()) cout << "\t\t\t\t(vacio)\n"; else u->obtener_Suenos()->Mostrar();
            cout << "\t\t\t\t--- AGUA ---\n";
            if (u->obtener_Hidrataciones()->EsVacia()) cout << "\t\t\t\t(vacio)\n"; else u->obtener_Hidrataciones()->Mostrar();
            cout << "\t\t\t\t--- RECORDS PERSONALES ---\n";
            if (u->obtener_Records()->EsVacia()) cout << "\t\t\t\t(vacio)\n"; else u->obtener_Records()->Mostrar();
            cout << "\t\t\t\t--- COMIDAS ---\n";
            if (u->obtener_Comidas()->EsVacia()) cout << "\t\t\t\t(vacio)\n"; else u->obtener_Comidas()->Mostrar();
            break;
        case 0:
            break;
        default:
            cout << "\t\t\t\tOPCION NO VALIDA!\n";
            break;
        }
        if (op != 0) {
            cout << "\n\t\t\t\tPresione para continuar...";
            system("pause>0");
        }
    }
}


void PerfilGarmin(Usuario*& u) {
    int op = -1;
    while (op != 0) {
        system("cls");
        genera_mapa(m_perfil); 
        cursor(0, 6);
        Console::ForegroundColor = ConsoleColor::Black;
        Console::BackgroundColor = ConsoleColor::Yellow;
        cout << "\t\t\t\t-----------------------------------\n";
        cout << "\t\t\t\t||||| MI PERFIL GARMIN             |\n";
        cout << "\t\t\t\t-----------------------------------\n";
        cout << "\t\t\t\tLogros: " << u->obtener_Logros()->longitud()
            << " | Dispositivos: " << u->obtener_Dispositivos()->longitud()
            << " | Amigos: " << u->obtener_Amigos()->longitud() << "\n";
        cout << "\t\t\t\tPlanes: " << u->obtener_Planes()->longitud()
            << " | Mediciones: " << u->obtener_Salud()->longitud() << "\n\n";
        cout << "\t\t\t\t||||| 1. Agregar logro            |\n";
        cout << "\t\t\t\t||||| 2. Agregar dispositivo      |\n";
        cout << "\t\t\t\t||||| 3. Agregar amigo            |\n";
        cout << "\t\t\t\t||||| 4. Agregar plan             |\n";
        cout << "\t\t\t\t||||| 5. Registrar peso y pulso   |\n";
        cout << "\t\t\t\t||||| 6. VER TODO MI PERFIL       |\n";
        cout << "\t\t\t\t||||| 7. MAS REGISTROS            |\n";
        cout << "\t\t\t\t||||| 0. REGRESAR                 |\n";
        cout << "\t\t\t\t||||| -> "; op = LeerOpcionAnimada(AnimarPerfil, m_perfil);
        cout << "\n";
        switch (op) {
        case 1: {
            string n = LeerTexto("\t\t\t\t||||| Nombre del logro: ");
            string f = LeerTexto("\t\t\t\t||||| Fecha (dd/mm/aaaa): ");
            if (n == "" || f == "") cout << "\n\t\t\t\t[ERROR] No puede haber campos vacios.\n";
            else {
                u->obtener_Logros()->Agregar_Inicio(new Logro(n, f));
                cout << "\n\t\t\t\tLOGRO REGISTRADO!\n";
            }
            break;
        }
        case 2: {
            string n = LeerTexto("\t\t\t\t||||| Nombre del dispositivo: ");
            string m = LeerTexto("\t\t\t\t||||| Modelo: ");
            if (n == "" || m == "") cout << "\n\t\t\t\t[ERROR] No puede haber campos vacios.\n";
            else {
                u->obtener_Dispositivos()->Agregar_Inicio(new Dispositivo(n, m));
                cout << "\n\t\t\t\tDISPOSITIVO REGISTRADO!\n";
            }
            break;
        }
        case 3: {
            string n = LeerTexto("\t\t\t\t||||| Nombre del amigo: ");
            float km = LeerFlotante("\t\t\t\t||||| Km acumulados: ");
            if (n == "" || km < 0) cout << "\n\t\t\t\t[ERROR] Ingrese un nombre y km mayores o iguales a 0.\n";
            else {
                u->obtener_Amigos()->Agregar_Inicio(new Amigo(n, km));
                cout << "\n\t\t\t\tAMIGO REGISTRADO!\n";
            }
            break;
        }
        case 4: {
            string n = LeerTexto("\t\t\t\t||||| Nombre del plan: ");
            int d = LeerEntero("\t\t\t\t||||| Dias por semana (1-7): ");
            if (n == "" || d < 1 || d > 7) cout << "\n\t\t\t\t[ERROR] Ingrese un nombre y dias entre 1 y 7.\n";
            else {
                u->obtener_Planes()->Agregar_Inicio(new PlanEntrenamiento(n, d));
                cout << "\n\t\t\t\tPLAN REGISTRADO!\n";
            }
            break;
        }
        case 5: {
            string f = LeerTexto("\t\t\t\t||||| Fecha (dd/mm/aaaa): ");
            float p = LeerFlotante("\t\t\t\t||||| Peso (kg): ");
            int pr = LeerEntero("\t\t\t\t||||| Pulso en reposo (ppm): ");
            if (f == "" || p <= 0 || pr <= 0) cout << "\n\t\t\t\t[ERROR] Datos invalidos (deben ser mayores a 0).\n";
            else {
                u->obtener_Salud()->Agregar_Inicio(new RegistroSalud(f, p, pr));
                cout << "\n\t\t\t\tMEDICION REGISTRADA!\n";
            }
            break;
        }
        case 6:
            cout << "\t\t\t\t--- LOGROS ---\n";
            if (u->obtener_Logros()->EsVacia()) cout << "\t\t\t\t(vacio)\n"; else u->obtener_Logros()->Mostrar();
            cout << "\t\t\t\t--- DISPOSITIVOS ---\n";
            if (u->obtener_Dispositivos()->EsVacia()) cout << "\t\t\t\t(vacio)\n"; else u->obtener_Dispositivos()->Mostrar();
            cout << "\t\t\t\t--- AMIGOS ---\n";
            if (u->obtener_Amigos()->EsVacia()) cout << "\t\t\t\t(vacio)\n"; else u->obtener_Amigos()->Mostrar();
            cout << "\t\t\t\t--- PLANES ---\n";
            if (u->obtener_Planes()->EsVacia()) cout << "\t\t\t\t(vacio)\n"; else u->obtener_Planes()->Mostrar();
            cout << "\t\t\t\t--- SALUD ---\n";
            if (u->obtener_Salud()->EsVacia()) cout << "\t\t\t\t(vacio)\n"; else u->obtener_Salud()->Mostrar();
            break;
        case 7: PerfilGarmin2(u); break;
        case 0:
            break;
        default:
            cout << "\t\t\t\tOPCION NO VALIDA!\n";
            break;
        }
        if (op != 0) {
            cout << "\n\t\t\t\tPresione para continuar...";
            system("pause>0");
        }
    }
}

void GenerarRedGPS(Usuario*& u, int nodos); // se define mas abajo (seccion GPS)

void CargarDatos(int& op, Usuario*& u) {
    if (!u->obtener_HashTelemetria()->EsVacia()) {
        u->LimpiarHashTable();
    }
    string caracteres = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int n = 0;
    int c = 0;
    int e = 0;
    int tf = 0;
    float cal = 0;
    if (op == 1) n = 100;
    else if (op == 2) n = 500;
    else if (op == 3) n = 1000;
    for (int i = 0; i < n - 1; i++)
        u->obtener_HashTelemetria()->insertar(caracteres[rand() % caracteres.size()] + to_string(rand() % 1000),
            new Telemetria(rand() % 100, rand() % 100, rand() % 100,
                static_cast<float>(rand() % 100), static_cast<float>(rand() % 100))); // Insertar en la tabla hash
    for (int j = 0; j < n / 2; j++) {
        cal = float(rand() % 500) + float(rand() % 1000 / RAND_MAX);
        e = rand() % 1000;
        c = rand() % 10000;
        tf = rand() % 3;
        u->obtener_ArbolEntrenamientos_TSS()->insertarTSS(new SesionEntrenamiento(c,
            e, cal, tf)); // Insertar en el arbol AVL
        u->obtener_ArbolEntrenamientos_Cal()->insertarCal(new SesionEntrenamiento(c,
            e, cal, tf)); // Insertar en el arbol AVL
    }

    string s = "ABCD";
    u->obtener_HashTelemetria()->insertar(s, new Telemetria(50, 60, 70, 80.20, 90.10)); // Insertar una telemetría específica para pruebas

    // La red GPS se genera junto con telemetria y sesiones (mismo volumen elegido en el menu)
    int nodosGPS = (op == 1) ? 10 : (op == 2) ? 25 : 50;
    GenerarRedGPS(u, nodosGPS);
}

void DataSet(Usuario*& u) {
    int op = -1;
    do {
        system("cls");
        Console::BackgroundColor = ConsoleColor::White;
        Console::ForegroundColor = ConsoleColor::Black;
        genera_mapa(m_dataset);
        cursor(42, 12);
        cout << u->obtener_HashTelemetria()->Contar();
        cursor(95, 12);
        cout << u->obtener_ArbolEntrenamientos_Cal()->cantidad();
        cursor(88, 19);
        cout << u->obtener_GrafoGPS()->Vertices() << " vertices";
        cursor(0, 25);
        cout << "\t\t   Seleccione el volumen de datos a generar :                          \n";
        cout << "\t\t   [1] Carga Ligera(100 telemetrias | 50 sesiones | 10 nodos GPS)      \n";
        cout << "\t\t   [2] Carga Media(500 telemetrias | 250 sesiones | 25 nodos GPS)   \n";
        cout << "\t\t   [3] Carga Masiva(1000 telemetrias | 500 sesiones | 50 nodos GPS) \n";
        cout << "\t\t   [4] Regresar al Menu Principal                                      \n";
        cout << "\t\t"; cin >> op;

        switch (op) {
        case 1:
            CargarDatos(op, u);
            break;
        case 2:
            CargarDatos(op, u);
            break;
        case 3:
            CargarDatos(op, u);
            break;
        case 4:
            break;
        default:
            break;
        }
    } while (op != 4);
}

void MenuTelemetria(Usuario*& u) {
    int op = -1;
    int r = 0;
    int c = 0;
    int e = 0;
    float v = 0.0f;
    float t = 0.0f;
    string s = "ABCD";
    Console::BackgroundColor = ConsoleColor::White;
    Console::ForegroundColor = ConsoleColor::Black;
    do {
        system("cls");
        genera_mapa(m_telemetria);
        cursor(0, 25);
        cout << "\t\t\t                                                              \n";
        cout << "\t\t\t[1] Buscar paquete de telemetria por CLAVE                    \n";
        cout << "\t\t\t[2] Registrar nueva lectura de telemetria                     \n";
        cout << "\t\t\t[3] Inspeccionar todos los sensores de telemetria             \n";
        cout << "\t\t\t[4] Filtrar alertas por frecuencia cardiaca                   \n";
        cout << "\t\t\t[5] Volver al Menu Principal                                  \n";
        cout << "\t\t\t                                                              \n";
        cout << "\t\t\tOpcion: "; cin >> op;
        switch (op) {
        case 1:
            system("cls");
            genera_mapa(m_buscar);
            Console::BackgroundColor = ConsoleColor::Yellow;
            Console::ForegroundColor = ConsoleColor::Black;
            cursor(35, 25);
            cout << "Ingrese una clave a buscar: ";
            cursor(35, 31);
            cout << " "; cin >> s;
            if (u->obtener_HashTelemetria()->buscar(s)) {
                cursor(93, 21);
                cout << "Clave: |" << s << "|";
                cursor(0, 26);
                Console::BackgroundColor = ConsoleColor::White;
                Console::ForegroundColor = ConsoleColor::Black;
                u->obtener_HashTelemetria()->buscar(s)->Mostrar();
            }
            else {
                cursor(93, 24);
                cout << "No se encontro";
            }
            break;
        case 2:
            system("cls");
            genera_mapa(m_ingresar);
            cursor(0, 23);
            cout << "\n\t\t\t\t| [RITMO CARDIACO]: "; cin >> r;
            cout << "\n\t\t\t\t| [CADENCIA]: "; cin >> c;
            cout << "\n\t\t\t\t| [ELEVACION GPS]: "; cin >> e;
            cout << "\n\t\t\t\t| [VELOCIDAD INST.]: "; cin >> v;
            cout << "\n\t\t\t\t| [TIEMPO RESP.]: "; cin >> t;
            u->obtener_HashTelemetria()->insertar(s, new Telemetria(r, c, e, v, t));
            cursor(0, 38);
            cout << "\t\t\t\t[!] Telemetria registrada con exito";
            break;
        case 3:
            system("cls");
            Console::BackgroundColor = ConsoleColor::Yellow;
            Console::ForegroundColor = ConsoleColor::Black;
            cout << "\n--- TELEMETRIA DE SENSORES ---\n";
            u->obtener_HashTelemetria()->imprimir();
            break;
        case 4:
            system("cls");
            cout << "\n--- FILTRAR ALERTAS DE FRECUENCIA CARDIACA ---\n";
            cout << "\n INGRESA UNA CONDICION (Ej: 50 para filtrar > 50): ";
            cin >> r;
            u->obtener_HashTelemetria()->Filtrar([r](Telemetria* t) {
                return t->getRitmoCardiaco() > r; // Filtra paquetes con ritmo cardiaco mayor a r
                });
            break;
        default:
            break;
        }
        system("pause>0");
    } while (op != 5);
}

void MenuSesionesEntrenamientoArbol(Usuario*& u) {
    int op = -1;
    int c = 0;
    int e = 0;
    float cal = 0;
    int fe = 0;
    string s = "ABCD";
    Console::BackgroundColor = ConsoleColor::White;
    Console::ForegroundColor = ConsoleColor::Black;
    do {
        system("cls");
        genera_mapa(m_sesiones);
        cursor(0, 23);
        cout << "\t\t\t[1] Insertar nueva sesion de entrenamiento \n";
        cout << "\t\t\t[2] Buscar sesion exacta por TSS \n";
        cout << "\t\t\t[3] Buscar sesion exacta por Calorias \n";
        cout << "\t\t\t[4] Listar sesiones ordenadas (In-Orden) \n";
        cout << "\t\t\t[5] Listar sesiones en Pre-Orden \n";
        cout << "\t\t\t[6] Filtrar por TSS (AVL - TSS) \n";
        cout << "\t\t\t[7] Filtrar por Calorias (AVL - Calorias) \n";
        cout << "\t\t\t[8] Listar sesiones por niveles (recorrido en anchura) \n";
        cout << "\t\t\t[9] Filtrar sesiones por rango de TSS \n";
        cout << "\t\t\t[10] Ver sesiones extremas (menor y mayor) \n";
        cout << "\t\t\t[11] Volver al Menu Principal \n";
        cin >> op;

        switch (op) {
            system("cls");
        case 1:
            genera_mapa(m_ingresar);
            cursor(0, 23);
            cout << "\n\t\t\t\t| [CODIGO]: "; cin >> c;
            cout << "\n\t\t\t\t| [ESFUERZO (TSS)]: "; cin >> e;
            cout << "\n\t\t\t\t| [CALORIAS]: "; cin >> cal;
            cout << "\n\t\t\t\t| [FE]: "; cin >> fe;
            u->obtener_ArbolEntrenamientos_TSS()->insertarTSS(new SesionEntrenamiento(c, e, cal, fe));
            u->obtener_ArbolEntrenamientos_Cal()->insertarCal(new SesionEntrenamiento(c, e, cal, fe));
            break;
        case 2:
            system("cls");
            genera_mapa(m_buscar);
            Console::BackgroundColor = ConsoleColor::Yellow;
            Console::ForegroundColor = ConsoleColor::Black;
            cursor(35, 25);
            cout << "Ingrese TSS a buscar: ";
            cursor(35, 31);
            cout << " "; cin >> e;
            cursor(0, 26);
            if (u->obtener_ArbolEntrenamientos_TSS()->buscarTSS(e)) {
                Console::BackgroundColor = ConsoleColor::White;
                Console::ForegroundColor = ConsoleColor::Black;
                u->obtener_ArbolEntrenamientos_TSS()->obtenerTSS(e)->elemento->mostrar();
            }
            else
                cout << "NO SE ENCONTRO";
            break;
        case 3:
            system("cls");
            genera_mapa(m_buscar);
            Console::BackgroundColor = ConsoleColor::Yellow;
            Console::ForegroundColor = ConsoleColor::Black;
            cursor(35, 25);
            cout << "Ingrese Calorias a buscar: ";
            cursor(35, 31);
            cout << " "; cin >> cal;
            cursor(0, 26);
            if (u->obtener_ArbolEntrenamientos_Cal()->buscarCal(cal)) {
                Console::BackgroundColor = ConsoleColor::White;
                Console::ForegroundColor = ConsoleColor::Black;
                u->obtener_ArbolEntrenamientos_Cal()->obtenerCal(cal)->elemento->mostrar();
            }
            else
                cout << "NO SE ENCONTRO";
            break;
        case 4:
            system("cls");
            cout << "\n--- SESIONES DE ENTRENAMIENTO [IN-ORDEN] ---\n";
            cout << "POR TSS:\n";
            u->obtener_ArbolEntrenamientos_TSS()->inOrden();
            cout << "-----------\n";
            cout << "POR CALORIAS:\n";
            u->obtener_ArbolEntrenamientos_Cal()->inOrden();
            break;
        case 5:
            system("cls");
            cout << "\n--- SESIONES DE ENTRENAMIENTO [PRE-ORDEN] ---\n";
            cout << "POR TSS:\n";
            u->obtener_ArbolEntrenamientos_TSS()->preOrden();
            cout << "-----------\n";
            cout << "POR CALORIAS:\n";
            u->obtener_ArbolEntrenamientos_Cal()->preOrden();
            break;
        case 6:
            system("cls");
            cout << "\n --- FILTRAR SESIONES DE ENTRENAMIENTO ---\n";
            cout << "\nIngrese el valor de TSS a filtrar: "; cin >> e;
            u->obtener_ArbolEntrenamientos_TSS()->filtrarTSS(e);
            cout << "--------------------------------------------\n";
            break;
        case 7:
            system("cls");
            cout << "\n --- FILTRAR SESIONES DE ENTRENAMIENTO ---\n";
            cout << "\nIngrese el valor de caloria (kcal) a filtrar: "; cin >> c;
            u->obtener_ArbolEntrenamientos_Cal()->filtrarCal(cal);
            cout << "--------------------------------------------\n";
            break;
        case 8:
            system("cls");
            cout << "\n--- SESIONES DE ENTRENAMIENTO [POR NIVELES] ---\n";
            cout << "POR TSS:\n";
            u->obtener_ArbolEntrenamientos_TSS()->porNiveles();
            cout << "-----------\n";
            cout << "POR CALORIAS:\n";
            u->obtener_ArbolEntrenamientos_Cal()->porNiveles();
            break;
        case 9: {
            system("cls");
            cout << "\n --- SESIONES EN UN RANGO DE TSS ---\n";
            cout << "\nTSS minimo: "; cin >> e;
            cout << "TSS maximo: "; cin >> c;
            if (e > c) { int tmp = e; e = c; c = tmp; }
            u->obtener_ArbolEntrenamientos_TSS()->rangoTSS(e, c);
            cout << "--------------------------------------------\n";
            break;
        }
        case 10:
            system("cls");
            cout << "\n--- SESIONES EXTREMAS ---\n";
            cout << "POR TSS:\n";
            u->obtener_ArbolEntrenamientos_TSS()->mostrarExtremos();
            cout << "-----------\n";
            cout << "POR CALORIAS:\n";
            u->obtener_ArbolEntrenamientos_Cal()->mostrarExtremos();
            break;
        default:
            break;
        }
        system("pause>0");
    } while (op != 11);
}


const int UI_ANCHO = 64;
const char UI_TL = char(201), UI_TR = char(187), UI_BL = char(200), UI_BR = char(188);
const char UI_H = char(205), UI_V = char(186), UI_ML = char(204), UI_MR = char(185);

inline void UIPantalla() {
    Console::BackgroundColor = ConsoleColor::Yellow;
    Console::ForegroundColor = ConsoleColor::Black;
    system("cls");
}


inline void UIColor(int c) {
    switch (c) {
    case 1:  c = 13; break;
    case 10: c = 0;  break;
    case 4:  c = 15; break;
    case 9:  c = 6;  break;
    case 7:  c = 3;  break;
    }
    color(c);
}

inline void UIBorde(char izq, char der) {
    UIColor(1);
    cout << "\t\t\t" << izq << string(UI_ANCHO, UI_H) << der << "\n";
    UIColor(10);
}

inline void UIFila(const string& texto, int colorTexto = 10) {
    string t = texto;
    if (static_cast<int>(t.size()) > UI_ANCHO - 2) t = t.substr(0, UI_ANCHO - 2);
    int relleno = UI_ANCHO - 1 - static_cast<int>(t.size());
    UIColor(1); cout << "\t\t\t" << UI_V;
    UIColor(colorTexto); cout << " " << t << string(relleno, ' ');
    UIColor(1); cout << UI_V << "\n";
    UIColor(10);
}

inline void UIFilaCentrada(const string& texto, int colorTexto = 10) {
    string t = texto;
    if (static_cast<int>(t.size()) > UI_ANCHO - 2) t = t.substr(0, UI_ANCHO - 2);
    int izq = (UI_ANCHO - static_cast<int>(t.size())) / 2;
    int der = UI_ANCHO - static_cast<int>(t.size()) - izq;
    UIColor(1); cout << "\t\t\t" << UI_V;
    UIColor(colorTexto); cout << string(izq, ' ') << t << string(der, ' ');
    UIColor(1); cout << UI_V << "\n";
    UIColor(10);
}

inline void UIEncabezado(const string& titulo, const string& subtitulo = "") {
    UIPantalla();
    cout << "\n";
    UIBorde(UI_TL, UI_TR);
    UIFilaCentrada(titulo, 10);
    if (subtitulo != "") UIFilaCentrada(subtitulo, 4);
    UIBorde(UI_ML, UI_MR);
}


inline void UIEncabezadoConFondo(int mapa[FILAS][COLUMNAS], const string& titulo, const string& subtitulo = "") {
    UIPantalla();
    genera_mapa(mapa);
    cursor(0, 4);
    UIBorde(UI_TL, UI_TR);
    UIFilaCentrada(titulo, 10);
    if (subtitulo != "") UIFilaCentrada(subtitulo, 4);
    UIBorde(UI_ML, UI_MR);
}

inline void UIPie() { UIBorde(UI_BL, UI_BR); }

inline void UIOpcion(int num, const string& texto) {
    string clave = "[" + to_string(num) + "]";
    string resto = " " + texto;
    if (static_cast<int>(clave.size() + resto.size()) > UI_ANCHO - 4)
        resto = resto.substr(0, UI_ANCHO - 4 - clave.size());
    int relleno = UI_ANCHO - 2 - static_cast<int>(clave.size() + resto.size());
    UIColor(1); cout << "\t\t\t" << UI_V << "  ";
    UIColor(1); cout << clave;
    UIColor(10); cout << resto << string(relleno, ' ');
    UIColor(1); cout << UI_V << "\n";
    UIColor(10);
}

inline void UIMensaje(int col, const string& etiqueta, const string& texto) {
    cout << "\t\t\t  ";
    UIColor(col); cout << etiqueta;
    UIColor(10); cout << " " << texto << "\n";
}
inline void UIOk(const string& t) { UIMensaje(9, "[OK]", t); }
inline void UIError(const string& t) { UIMensaje(7, "[ERROR]", t); }
inline void UIInfo(const string& t) { UIMensaje(1, "[*]", t); }

inline void UITitulo(const string& t) {
    cout << "\n\t\t\t  ";
    UIColor(1); cout << "== " << t << " ==";
    UIColor(10); cout << "\n";
}

inline void UIPausa() {
    cout << "\n\t\t\t  Presione una tecla para continuar...";
    system("pause>0");
}

// Formatea un float con 1 decimal
inline string Dec(float v) {
    ostringstream ss;
    ss.setf(ios::fixed);
    ss.precision(1);
    ss << v;
    return ss.str();
}
inline string Km(float v) { return Dec(v) + " km"; }


inline string TextoActividad(Actividad* a) {
    ostringstream ss;
    ss << a->getCalorias() << " kcal | " << a->getNombre() << " | "
        << a->getDistancia() << " km | " << a->getTiempo() << " min";
    return ss.str();
}

inline string TextoActividadCorto(Actividad* a) {
    return to_string(a->getCalorias()) + " kcal " + a->getNombre();
}

// El arbol se arma con las actividades del carrusel (no es dueno de ellas)
inline void CargarArbolActividades(Usuario* u, ArbolBinario<Actividad*>& arbol) {
    arbol.Vaciar();
    ListaCircular<Actividad*>* lst = u->obtener_Actividades();
    if (lst->EsVacia()) return;
    Nodo<Actividad*>* temp = lst->Get_Inicio();
    for (int i = 0; i < lst->longitud(); i++) {
        arbol.Insertar(temp->valor);
        temp = temp->siguiente;
    }
}

void ArbolActividades(Usuario*& u) {
    ArbolBinario<Actividad*> arbol([](Actividad* a) { return static_cast<float>(a->getCalorias()); });
    CargarArbolActividades(u, arbol);
    int op = -1;
    while (op != 0) {
        //  Fondo Arbol Binario - Actividades
        UIEncabezadoConFondo(m_arbol_act, "ARBOL BINARIO DE BUSQUEDA - ACTIVIDADES", "Clave de orden: calorias quemadas (kcal)");
        UIFila("Actividades en el arbol: " + to_string(arbol.Cantidad()) + "   |   Altura: " + to_string(arbol.Altura()), 1);
        UIBorde(UI_ML, UI_MR);
        UIOpcion(1, "Dibujar arbol (vista lateral)");
        UIOpcion(2, "Recorridos (in / pre / post / por niveles)");
        UIOpcion(3, "Buscar actividad por calorias exactas");
        UIOpcion(4, "Actividades dentro de un rango de calorias");
        UIOpcion(5, "Mayor y menor gasto calorico");
        UIOpcion(6, "Estadisticas y balance del arbol");
        UIOpcion(7, "Descartar actividad del arbol");
        UIOpcion(8, "Generar actividades de prueba (aleatorias)");
        UIOpcion(0, "Regresar");
        UIPie();
        op = LeerEntero("\t\t\t  Opcion: ");
        cout << "\n";

        if (op >= 1 && op <= 7 && arbol.EsVacio()) {
            UIError("No hay actividades. Use la opcion 8 para generar datos de prueba.");
        }
        else {
            switch (op) {
            case 1: {
                UITitulo("ARBOL (raiz a la izquierda, mayores calorias arriba)");
                arbol.Dibujar([](Actividad* a) { return TextoActividadCorto(a); }, "\t\t\t  ");
                break;
            }
            case 2: {
                cout << "\t\t\t  [1] In-orden   [2] Pre-orden   [3] Post-orden   [4] Por niveles\n";
                int r = LeerEntero("\t\t\t  Recorrido: ");
                auto mostrar = [](Actividad* a) { cout << "\t\t\t  " << TextoActividad(a) << "\n"; };
                if (r == 1) { UITitulo("IN-ORDEN (de menor a mayor calorias)"); arbol.InOrden(mostrar); }
                else if (r == 2) { UITitulo("PRE-ORDEN"); arbol.PreOrden(mostrar); }
                else if (r == 3) { UITitulo("POST-ORDEN"); arbol.PostOrden(mostrar); }
                else if (r == 4) {
                    UITitulo("POR NIVELES");
                    arbol.PorNiveles([](Actividad* a, int nivel) {
                        cout << "\t\t\t  Nivel " << nivel << ": " << TextoActividad(a) << "\n";
                        });
                }
                else UIError("Recorrido no valido.");
                break;
            }
            case 3: {
                int k = LeerEntero("\t\t\t  Calorias exactas a buscar: ");
                Actividad* a = arbol.Buscar(static_cast<float>(k));
                if (a != nullptr) {
                    UIOk("Actividad encontrada:");
                    cout << "\t\t\t  " << TextoActividad(a) << "\n";
                }
                else UIError("No existe una actividad con " + to_string(k) + " kcal.");
                break;
            }
            case 4: {
                int a = LeerEntero("\t\t\t  Calorias minimas: ");
                int b = LeerEntero("\t\t\t  Calorias maximas: ");
                if (a > b) { int tmp = a; a = b; b = tmp; }
                UITitulo("ACTIVIDADES ENTRE " + to_string(a) + " Y " + to_string(b) + " KCAL");
                int c = arbol.Rango(static_cast<float>(a), static_cast<float>(b),
                    [](Actividad* x) { cout << "\t\t\t  " << TextoActividad(x) << "\n"; });
                if (c == 0) UIInfo("Ninguna actividad dentro del rango.");
                else UIOk("Encontradas: " + to_string(c) + " de " + to_string(arbol.Cantidad()));
                break;
            }
            case 5: {
                UITitulo("EXTREMOS DEL ARBOL");
                cout << "\t\t\t  MAYOR gasto : " << TextoActividad(arbol.Maximo()) << "\n";
                cout << "\t\t\t  MENOR gasto : " << TextoActividad(arbol.Minimo()) << "\n";
                break;
            }
            case 6: {
                int h = arbol.Altura();
                int ho = arbol.AlturaOptima();
                UITitulo("ESTADISTICAS DEL ARBOL");
                cout << "\t\t\t  Nodos (actividades)        : " << arbol.Cantidad() << "\n";
                cout << "\t\t\t  Hojas                      : " << arbol.Hojas() << "\n";
                cout << "\t\t\t  Altura actual              : " << h << "\n";
                cout << "\t\t\t  Altura minima posible      : " << ho << "\n";
                if (h == ho) UIOk("Arbol compacto: las busquedas son lo mas rapidas posible.");
                else if (h <= ho + 1) UIInfo("Arbol casi compacto: desbalance leve.");
                else UIError("Arbol desbalanceado: un AVL (opcion 14 del menu) lo mantendria compacto.");
                break;
            }
            case 7: {
                int k = LeerEntero("\t\t\t  Calorias de la actividad a descartar: ");
                if (arbol.Eliminar(static_cast<float>(k)))
                    UIOk("Actividad descartada del arbol (el carrusel no se modifica).");
                else UIError("No existe una actividad con " + to_string(k) + " kcal.");
                break;
            }
            case 8: {
                int cant = LeerEntero("\t\t\t  Cuantas actividades generar (1-50): ");
                if (cant < 1 || cant > 50) { UIError("Cantidad fuera de rango."); break; }
                string nombres[] = { "Correr","Bailar","GYM","Bicicleta","Patinar","BOX","NATACION","BASKET","Yoga","Senderismo" };
                for (int i = 0; i < cant; i++) {
                    string fecha = to_string(rand() % 28 + 1) + "/11/2026";
                    u->obtener_Actividades()->Agregar_Inicio(new Actividad(
                        nombres[rand() % 10], fecha,
                        static_cast<float>(rand() % 100 + 10), rand() % 700 + 50, rand() % 90 + 15));
                }
                CargarArbolActividades(u, arbol);
                UIOk(to_string(cant) + " actividades generadas y cargadas en el arbol.");
                break;
            }
            case 0:
                break;
            default:
                UIError("Opcion no valida.");
                break;
            }
        }
        if (op != 0) UIPausa();
    }
}



// Generador de red GPS: crea puntos aleatorios y los conecta 
void GenerarRedGPS(Usuario*& u, int nodos) {
    u->LimpiarGrafoGPS();
    Grafo<PuntoGPS*>* g = u->obtener_GrafoGPS();
    string lugares[] = { "Mirador","Cumbre","Refugio","Laguna","Puente","Cascada",
                         "Bosque","Camping","Cruce","Valle","Cima","Mirador-Norte" };
    for (int i = 0; i < nodos; i++) {
        string nombre = lugares[rand() % 12] + "-" + to_string(i);
        float lat = -12.60f + (rand() % 1000) / 1000.0f;
        float lon = -77.40f + (rand() % 1000) / 1000.0f;
        int elev = rand() % 4500;
        g->AgregarVertice(new PuntoGPS(nombre, lat, lon, elev));
    }
    // 1) Cada punto se une con uno anterior: asegura una red conexa
    for (int i = 1; i < nodos; i++) {
        int j = rand() % i;
        g->AgregarArista(i, j, g->Dato(i)->distanciaKm(g->Dato(j)));
    }
    // 2) Senderos adicionales (los repetidos se descartan solos)
    for (int k = 0; k < nodos; k++) {
        int a = rand() % nodos;
        int b = rand() % nodos;
        if (a != b) g->AgregarArista(a, b, g->Dato(a)->distanciaKm(g->Dato(b)));
    }
}

inline void ListarPuntosGPS(Grafo<PuntoGPS*>* g) {
    int total = g->Vertices();
    if (total > 25) {
        UIInfo("Indices disponibles: 0 al " + to_string(total - 1) + " (use la opcion 4 para verlos).");
        return;
    }
    for (int i = 0; i < total; i++) {
        PuntoGPS* p = g->Dato(i);
        cout << "\t\t\t  [" << i << "] " << p->getNombre() << " (" << p->getElevacion() << " msnm)\n";
    }
}

inline int PedirPunto(Grafo<PuntoGPS*>* g, const string& mensaje) {
    int v = LeerEntero("\t\t\t  " + mensaje);
    if (v < 0 || v >= g->Vertices()) {
        UIError("El punto " + to_string(v) + " no existe.");
        return -1;
    }
    return v;
}

void RutasGPS(Usuario*& u) {
    int op = -1;
    while (op != 0) {
        Grafo<PuntoGPS*>* g = u->obtener_GrafoGPS();
        // [15] Fondo Red de Coordenadas - Rutas GPS
        UIEncabezadoConFondo(m_gps, "RED DE COORDENADAS - RUTAS GPS", "Grafo no dirigido: puntos = vertices, senderos = aristas (km)");
        UIFila("Puntos: " + to_string(g->Vertices()) + "   |   Senderos: " + to_string(g->Aristas())
            + "   |   Zonas conexas: " + to_string(g->ComponentesConexas()), 1);
        UIBorde(UI_ML, UI_MR);
        UIOpcion(1, "Generar red GPS aleatoria (dataset de grafos)");
        UIOpcion(2, "Agregar punto GPS");
        UIOpcion(3, "Conectar dos puntos con un sendero");
        UIOpcion(4, "Ver la red (lista de adyacencia)");
        UIOpcion(5, "Recorrido en anchura (BFS) desde un punto");
        UIOpcion(6, "Recorrido en profundidad (DFS) desde un punto");
        UIOpcion(7, "Ruta mas corta entre dos puntos (Dijkstra)");
        UIOpcion(8, "Red minima de senderos (Prim)");
        UIOpcion(9, "Ranking de puntos (MergeSort / HeapSort)");
        UIOpcion(10, "Analisis de conectividad");
        UIOpcion(0, "Regresar");
        UIPie();
        op = LeerEntero("\t\t\t  Opcion: ");
        cout << "\n";

        if (op >= 3 && op <= 10 && g->Vertices() == 0) {
            UIError("La red esta vacia. Use la opcion 1 o 2 primero.");
        }
        else {
            switch (op) {
            case 1: {
                cout << "\t\t\t  [1] Ligera (10 puntos)   [2] Media (25 puntos)   [3] Masiva (50 puntos)\n";
                int vol = LeerEntero("\t\t\t  Volumen: ");
                int nodos = (vol == 1) ? 10 : (vol == 2) ? 25 : (vol == 3) ? 50 : 0;
                if (nodos == 0) { UIError("Volumen no valido."); break; }
                GenerarRedGPS(u, nodos);
                g = u->obtener_GrafoGPS();
                UIOk("Red generada: " + to_string(g->Vertices()) + " puntos y " + to_string(g->Aristas())
                    + " senderos (" + to_string(g->ComponentesConexas()) + " zona conexa).");
                break;
            }
            case 2: {
                string nombre = LeerTexto("\t\t\t  Nombre del punto: ");
                int elev = LeerEntero("\t\t\t  Elevacion (msnm): ");
                float lat = LeerFlotante("\t\t\t  Latitud (ej. -12.04): ");
                float lon = LeerFlotante("\t\t\t  Longitud (ej. -77.03): ");
                if (nombre == "" || elev < 0) { UIError("Ingrese un nombre y una elevacion mayor o igual a 0."); break; }
                PuntoGPS* p = new PuntoGPS(nombre, lat, lon, elev);
                int idx = g->AgregarVertice(p);
                if (idx < 0) { delete p; UIError("La red esta llena (maximo " + to_string(g->Capacidad()) + " puntos)."); }
                else UIOk("Punto registrado con el indice " + to_string(idx) + ".");
                break;
            }
            case 3: {
                if (g->Vertices() < 2) { UIError("Se necesitan al menos 2 puntos."); break; }
                ListarPuntosGPS(g);
                int a = PedirPunto(g, "Punto A: ");
                if (a < 0) break;
                int b = PedirPunto(g, "Punto B: ");
                if (b < 0) break;
                if (a == b) { UIError("No se puede conectar un punto consigo mismo."); break; }
                if (g->ExisteArista(a, b)) { UIError("Esos puntos ya estan conectados."); break; }
                float km = g->Dato(a)->distanciaKm(g->Dato(b));
                g->AgregarArista(a, b, km);
                UIOk("Sendero creado: " + g->Dato(a)->getNombre() + " <-> " + g->Dato(b)->getNombre() + " (" + Km(km) + ")");
                break;
            }
            case 4: {
                UITitulo("LISTA DE ADYACENCIA");
                for (int i = 0; i < g->Vertices(); i++) {
                    cout << "\t\t\t  [" << i << "] " << g->Dato(i)->getNombre() << " -> ";
                    if (g->Grado(i) == 0) cout << "(sin senderos)";
                    g->ParaCadaVecino(i, [g](int d, float w) {
                        cout << g->Dato(d)->getNombre() << " (" << Km(w) << ")  ";
                        });
                    cout << "\n";
                }
                break;
            }
            case 5: {
                ListarPuntosGPS(g);
                int ini = PedirPunto(g, "Punto de partida: ");
                if (ini < 0) break;
                UITitulo("RECORRIDO EN ANCHURA (BFS) desde " + g->Dato(ini)->getNombre());
                int cant = g->BFS(ini, [g](int v, int saltos) {
                    cout << "\t\t\t  " << saltos << " salto(s) -> [" << v << "] " << g->Dato(v)->getNombre() << "\n";
                    });
                UIOk("Puntos alcanzados: " + to_string(cant) + " de " + to_string(g->Vertices()));
                break;
            }
            case 6: {
                ListarPuntosGPS(g);
                int ini = PedirPunto(g, "Punto de partida: ");
                if (ini < 0) break;
                UITitulo("RECORRIDO EN PROFUNDIDAD (DFS) desde " + g->Dato(ini)->getNombre());
                int cant = g->DFS(ini, [g](int v, int prof) {
                    int sangria = (prof > 15 ? 15 : prof) * 2;
                    cout << "\t\t\t  " << string(sangria, ' ') << "-> [" << v << "] " << g->Dato(v)->getNombre() << "\n";
                    });
                UIOk("Puntos alcanzados: " + to_string(cant) + " de " + to_string(g->Vertices()));
                break;
            }
            case 7: {
                ListarPuntosGPS(g);
                int a = PedirPunto(g, "Punto de origen: ");
                if (a < 0) break;
                int b = PedirPunto(g, "Punto de destino: ");
                if (b < 0) break;
                int* camino = new int[g->Vertices()];
                int largo = 0;
                float total = g->Dijkstra(a, b, camino, largo);
                if (total < 0) {
                    UIError("No existe ruta entre ambos puntos (zonas desconectadas).");
                }
                else {
                    UITitulo("RUTA MAS CORTA (Dijkstra)");
                    for (int i = 0; i < largo; i++) {
                        cout << "\t\t\t  " << (i + 1) << ". [" << camino[i] << "] " << g->Dato(camino[i])->getNombre();
                        if (i + 1 < largo) cout << "   --" << Km(g->PesoArista(camino[i], camino[i + 1])) << "-->";
                        cout << "\n";
                    }
                    UIOk("Distancia total: " + Km(total) + " en " + to_string(largo - 1) + " tramo(s).");
                }
                delete[] camino;
                break;
            }
            case 8: {
                int n = g->Vertices();
                int* ea = new int[n];
                int* eb = new int[n];
                float* ew = new float[n];
                int cnt = 0;
                float total = g->ArbolExpansionMinima(0, ea, eb, ew, cnt);
                float todos = 0;
                for (int v = 0; v < n; v++)
                    g->ParaCadaVecino(v, [&todos](int d, float w) { todos += w; });
                todos = todos / 2.0f;   // cada sendero se cuenta desde sus dos extremos
                UITitulo("RED MINIMA DE SENDEROS (Prim) desde " + g->Dato(0)->getNombre());
                for (int i = 0; i < cnt; i++)
                    cout << "\t\t\t  [" << ea[i] << "] " << g->Dato(ea[i])->getNombre() << " <-> ["
                    << eb[i] << "] " << g->Dato(eb[i])->getNombre() << "  (" << Km(ew[i]) << ")\n";
                UIOk("Senderos necesarios: " + to_string(cnt) + "  |  Longitud minima: " + Km(total));
                UIInfo("Longitud de toda la red actual: " + Km(todos));
                if (cnt < n - 1) UIInfo("La red no es conexa: solo se cubrio la zona del punto 0.");
                delete[] ea; delete[] eb; delete[] ew;
                break;
            }
            case 9: {
                int cant = 0;
                PuntoGPS** arr = g->Datos(cant);
                int tope = (cant > 10) ? 10 : cant;
                Ordenador<PuntoGPS*>::MergeSort(arr, 0, cant - 1,
                    [](PuntoGPS* a, PuntoGPS* b) { return a->getElevacion() > b->getElevacion(); });
                UITitulo("PUNTOS MAS ALTOS (MergeSort)");
                for (int i = 0; i < tope; i++)
                    cout << "\t\t\t  " << (i + 1) << ". " << arr[i]->getNombre() << "  -  " << arr[i]->getElevacion() << " msnm\n";
                Ordenador<PuntoGPS*>::HeapSort(arr, cant,
                    [g](PuntoGPS* a, PuntoGPS* b) { return g->Grado(g->IndiceDe(a)) > g->Grado(g->IndiceDe(b)); });
                UITitulo("PUNTOS MAS CONECTADOS (HeapSort)");
                for (int i = 0; i < tope; i++)
                    cout << "\t\t\t  " << (i + 1) << ". " << arr[i]->getNombre() << "  -  " << g->Grado(g->IndiceDe(arr[i])) << " sendero(s)\n";
                delete[] arr;
                break;
            }
            case 10: {
                int n = g->Vertices();
                int comp = g->ComponentesConexas();
                int gradoMax = -1, idMax = -1, sumaGrados = 0;
                for (int i = 0; i < n; i++) {
                    int gr = g->Grado(i);
                    sumaGrados += gr;
                    if (gr > gradoMax) { gradoMax = gr; idMax = i; }
                }
                float masLargo = 0.0f;
                int ma = -1, mb = -1;
                for (int v = 0; v < n; v++)
                    g->ParaCadaVecino(v, [&masLargo, &ma, &mb, v](int d, float w) {
                    if (w > masLargo) { masLargo = w; ma = v; mb = d; }
                        });
                UITitulo("ANALISIS DE CONECTIVIDAD");
                cout << "\t\t\t  Puntos (vertices)       : " << n << "\n";
                cout << "\t\t\t  Senderos (aristas)      : " << g->Aristas() << "\n";
                cout << "\t\t\t  Zonas conexas           : " << comp << (comp == 1 ? "  (red totalmente conectada)" : "  (hay zonas aisladas)") << "\n";
                cout << "\t\t\t  Grado promedio          : " << Dec(static_cast<float>(sumaGrados) / n) << " senderos por punto\n";
                cout << "\t\t\t  Punto mas conectado     : " << g->Dato(idMax)->getNombre() << " (" << gradoMax << " senderos)\n";
                if (ma >= 0)
                    cout << "\t\t\t  Sendero mas largo       : " << g->Dato(ma)->getNombre() << " <-> " << g->Dato(mb)->getNombre() << " (" << Km(masLargo) << ")\n";
                else cout << "\t\t\t  Sendero mas largo       : (aun no hay senderos)\n";
                break;
            }
            case 0:
                break;
            default:
                UIError("Opcion no valida.");
                break;
            }
        }
        if (op != 0) UIPausa();
    }
}


// Vertice del grafo "Circuito de estaciones" (una maquina o zona del gimnasio)
class Estacion {
private:
    string nombre;
    int kcalMin;
public:
    Estacion(string n, int k) : nombre(n), kcalMin(k) {}
    string getNombre() const { return nombre; }
    int getKcalMin() const { return kcalMin; }
};

// Peso entre dos amigos: diferencia de km acumulados
inline float PesoAmistad(Amigo* a, Amigo* b) {
    float d = a->getKmTotal() - b->getKmTotal();
    if (d < 0) d = -d;
    return (d < 1.0f) ? 1.0f : d;
}

// Peso entre dos estaciones: minutos de traslado 
inline float PesoTraslado(Estacion* a, Estacion* b) {
    int d = a->getKcalMin() - b->getKcalMin();
    if (d < 0) d = -d;
    return 1.0f + d / 2.0f;
}

// Generador: crea amigos aleatorios y los conecta 
inline void GenerarRedAmigos(Grafo<Amigo*>* g, int nodos) {
    string nombres[] = { "Carlos","Lucia","Mateo","Valeria","Diego","Camila",
                         "Andres","Sofia","Luis","Daniela","Jorge","Paula" };
    for (int i = 0; i < nodos; i++) {
        string n = nombres[rand() % 12] + "-" + to_string(i);
        g->AgregarVertice(new Amigo(n, static_cast<float>(50 + rand() % 2000)));
    }
    for (int i = 1; i < nodos; i++) {
        int j = rand() % i;
        g->AgregarArista(i, j, PesoAmistad(g->Dato(i), g->Dato(j)));
    }
    for (int k = 0; k < nodos; k++) {
        int a = rand() % nodos;
        int b = rand() % nodos;
        if (a != b) g->AgregarArista(a, b, PesoAmistad(g->Dato(a), g->Dato(b)));
    }
}

// Generador: crea estaciones de entrenamiento y las conecta 
inline void GenerarCircuito(Grafo<Estacion*>* g, int nodos) {
    string equipos[] = { "Cinta","Remo","Bici","Escaladora","Pesas","Barra",
                         "Yoga","Spinning","Boxeo","Eliptica","Kettlebell","Crossfit" };
    for (int i = 0; i < nodos; i++) {
        string n = equipos[rand() % 12] + "-" + to_string(i);
        g->AgregarVertice(new Estacion(n, 5 + rand() % 12));
    }
    for (int i = 1; i < nodos; i++) {
        int j = rand() % i;
        g->AgregarArista(i, j, PesoTraslado(g->Dato(i), g->Dato(j)));
    }
    for (int k = 0; k < nodos; k++) {
        int a = rand() % nodos;
        int b = rand() % nodos;
        if (a != b) g->AgregarArista(a, b, PesoTraslado(g->Dato(a), g->Dato(b)));
    }
}


template <typename T, typename FNombre, typename FPeso, typename FRanking, typename FGenerar>
void MenuGrafoExtra(int mapa[FILAS][COLUMNAS], const string& titulo, const string& subtitulo,
    const string& unidad, const string& textoRanking,
    FNombre nombre, FPeso peso, FRanking ranking, FGenerar generar) {

    Grafo<T>* g = new Grafo<T>(100);
    generar(g, 10);

    auto listar = [&]() {
        int total = g->Vertices();
        if (total > 25) {
            UIInfo("Indices disponibles: 0 al " + to_string(total - 1) + " (use la opcion 3 para verlos).");
            return;
        }
        for (int i = 0; i < total; i++)
            cout << "\t\t\t  [" << i << "] " << nombre(g->Dato(i)) << "\n";
        };
    auto pedir = [&](const string& mensaje) -> int {
        int v = LeerEntero("\t\t\t  " + mensaje);
        if (v < 0 || v >= g->Vertices()) {
            UIError("El vertice " + to_string(v) + " no existe.");
            return -1;
        }
        return v;
        };

    int op = -1;
    while (op != 0) {
        UIEncabezadoConFondo(mapa, titulo, subtitulo);
        UIFila("Vertices: " + to_string(g->Vertices()) + "   |   Aristas: " + to_string(g->Aristas())
            + "   |   Zonas conexas: " + to_string(g->ComponentesConexas()), 1);
        UIBorde(UI_ML, UI_MR);
        UIOpcion(1, "Generar red aleatoria (dataset de grafos)");
        UIOpcion(2, "Conectar dos vertices");
        UIOpcion(3, "Ver la red (lista de adyacencia)");
        UIOpcion(4, "Recorrido en anchura (BFS) desde un vertice");
        UIOpcion(5, "Recorrido en profundidad (DFS) desde un vertice");
        UIOpcion(6, "Camino de menor peso entre dos vertices (Dijkstra)");
        UIOpcion(7, "Red minima de conexiones (Prim)");
        UIOpcion(8, "Ranking (MergeSort / HeapSort)");
        UIOpcion(0, "Regresar");
        UIPie();
        op = LeerEntero("\t\t\t  Opcion: ");
        cout << "\n";

        if (op >= 2 && op <= 8 && g->Vertices() == 0) {
            UIError("La red esta vacia. Use la opcion 1 primero.");
        }
        else {
            switch (op) {
            case 1: {
                cout << "\t\t\t  [1] Ligera (10)   [2] Media (25)   [3] Masiva (50)\n";
                int vol = LeerEntero("\t\t\t  Volumen: ");
                int nodos = (vol == 1) ? 10 : (vol == 2) ? 25 : (vol == 3) ? 50 : 0;
                if (nodos == 0) { UIError("Volumen no valido."); break; }
                delete g;
                g = new Grafo<T>(100);
                generar(g, nodos);
                UIOk("Red generada: " + to_string(g->Vertices()) + " vertices y " + to_string(g->Aristas())
                    + " aristas (" + to_string(g->ComponentesConexas()) + " zona conexa).");
                break;
            }
            case 2: {
                if (g->Vertices() < 2) { UIError("Se necesitan al menos 2 vertices."); break; }
                listar();
                int a = pedir("Vertice A: ");
                if (a < 0) break;
                int b = pedir("Vertice B: ");
                if (b < 0) break;
                if (a == b) { UIError("No se puede conectar un vertice consigo mismo."); break; }
                if (g->ExisteArista(a, b)) { UIError("Ya estan conectados."); break; }
                float w = peso(g->Dato(a), g->Dato(b));
                g->AgregarArista(a, b, w);
                UIOk("Conexion creada: " + nombre(g->Dato(a)) + " <-> " + nombre(g->Dato(b)) + " (" + Dec(w) + " " + unidad + ")");
                break;
            }
            case 3: {
                UITitulo("LISTA DE ADYACENCIA");
                for (int i = 0; i < g->Vertices(); i++) {
                    cout << "\t\t\t  [" << i << "] " << nombre(g->Dato(i)) << " -> ";
                    if (g->Grado(i) == 0) cout << "(sin conexiones)";
                    g->ParaCadaVecino(i, [&](int d, float w) {
                        cout << nombre(g->Dato(d)) << " (" << Dec(w) << " " << unidad << ")  ";
                        });
                    cout << "\n";
                }
                break;
            }
            case 4: {
                listar();
                int ini = pedir("Vertice de partida: ");
                if (ini < 0) break;
                UITitulo("RECORRIDO EN ANCHURA (BFS) desde " + nombre(g->Dato(ini)));
                int cant = g->BFS(ini, [&](int v, int saltos) {
                    cout << "\t\t\t  " << saltos << " salto(s) -> [" << v << "] " << nombre(g->Dato(v)) << "\n";
                    });
                UIOk("Vertices alcanzados: " + to_string(cant) + " de " + to_string(g->Vertices()));
                break;
            }
            case 5: {
                listar();
                int ini = pedir("Vertice de partida: ");
                if (ini < 0) break;
                UITitulo("RECORRIDO EN PROFUNDIDAD (DFS) desde " + nombre(g->Dato(ini)));
                int cant = g->DFS(ini, [&](int v, int prof) {
                    int sangria = (prof > 15 ? 15 : prof) * 2;
                    cout << "\t\t\t  " << string(sangria, ' ') << "-> [" << v << "] " << nombre(g->Dato(v)) << "\n";
                    });
                UIOk("Vertices alcanzados: " + to_string(cant) + " de " + to_string(g->Vertices()));
                break;
            }
            case 6: {
                listar();
                int a = pedir("Vertice de origen: ");
                if (a < 0) break;
                int b = pedir("Vertice de destino: ");
                if (b < 0) break;
                int* camino = new int[g->Vertices()];
                int largo = 0;
                float total = g->Dijkstra(a, b, camino, largo);
                if (total < 0) {
                    UIError("No existe camino entre ambos vertices (zonas desconectadas).");
                }
                else {
                    UITitulo("CAMINO DE MENOR PESO (Dijkstra)");
                    for (int i = 0; i < largo; i++) {
                        cout << "\t\t\t  " << (i + 1) << ". [" << camino[i] << "] " << nombre(g->Dato(camino[i]));
                        if (i + 1 < largo) cout << "   --" << Dec(g->PesoArista(camino[i], camino[i + 1])) << " " << unidad << "-->";
                        cout << "\n";
                    }
                    UIOk("Peso total: " + Dec(total) + " " + unidad + " en " + to_string(largo - 1) + " tramo(s).");
                }
                delete[] camino;
                break;
            }
            case 7: {
                int n = g->Vertices();
                int* ea = new int[n];
                int* eb = new int[n];
                float* ew = new float[n];
                int cnt = 0;
                float total = g->ArbolExpansionMinima(0, ea, eb, ew, cnt);
                UITitulo("RED MINIMA (Prim) desde " + nombre(g->Dato(0)));
                for (int i = 0; i < cnt; i++)
                    cout << "\t\t\t  [" << ea[i] << "] " << nombre(g->Dato(ea[i])) << " <-> ["
                    << eb[i] << "] " << nombre(g->Dato(eb[i])) << "  (" << Dec(ew[i]) << " " << unidad << ")\n";
                UIOk("Conexiones necesarias: " + to_string(cnt) + "  |  Peso minimo: " + Dec(total) + " " + unidad);
                if (cnt < n - 1) UIInfo("La red no es conexa: solo se cubrio la zona del vertice 0.");
                delete[] ea; delete[] eb; delete[] ew;
                break;
            }
            case 8: {
                int cant = 0;
                T* arr = g->Datos(cant);
                int tope = (cant > 10) ? 10 : cant;
                Ordenador<T>::MergeSort(arr, 0, cant - 1,
                    [&](T a, T b) { return ranking(a) > ranking(b); });
                UITitulo("TOP POR " + textoRanking + " (MergeSort)");
                for (int i = 0; i < tope; i++)
                    cout << "\t\t\t  " << (i + 1) << ". " << nombre(arr[i]) << "  -  " << Dec(ranking(arr[i])) << "\n";
                Ordenador<T>::HeapSort(arr, cant,
                    [&](T a, T b) { return g->Grado(g->IndiceDe(a)) > g->Grado(g->IndiceDe(b)); });
                UITitulo("VERTICES MAS CONECTADOS (HeapSort)");
                for (int i = 0; i < tope; i++)
                    cout << "\t\t\t  " << (i + 1) << ". " << nombre(arr[i]) << "  -  " << g->Grado(g->IndiceDe(arr[i])) << " conexion(es)\n";
                delete[] arr;
                break;
            }
            case 0:
                break;
            default:
                UIError("Opcion no valida.");
                break;
            }
        }
        if (op != 0) UIPausa();
    }
    delete g;
}

// Grafo 2: red de amigos (vertice = Amigo, arista = diferencia de km entre ambos)
void RedAmigos() {
    MenuGrafoExtra<Amigo*>(m_arbol_act, "RED DE AMIGOS - GRAFO SOCIAL",
        "Grafo no dirigido: vertices = amigos, aristas = diferencia de km", "km", "KM TOTALES",
        [](Amigo* a) { return a->getNombre(); },
        [](Amigo* a, Amigo* b) { return PesoAmistad(a, b); },
        [](Amigo* a) { return a->getKmTotal(); },
        [](Grafo<Amigo*>* g, int n) { GenerarRedAmigos(g, n); });
}

// Grafo 3: circuito de estaciones (vertice = Estacion, arista = minutos de traslado)
void CircuitoEstaciones() {
    MenuGrafoExtra<Estacion*>(m_gps, "CIRCUITO DE ESTACIONES - GRAFO DE ENTRENAMIENTO",
        "Grafo no dirigido: vertices = estaciones, aristas = minutos de traslado", "min", "KCAL POR MINUTO",
        [](Estacion* e) { return e->getNombre(); },
        [](Estacion* a, Estacion* b) { return PesoTraslado(a, b); },
        [](Estacion* e) { return static_cast<float>(e->getKcalMin()); },
        [](Grafo<Estacion*>* g, int n) { GenerarCircuito(g, n); });
}

void MenuUsuario(Usuario*& u) {
    AnimarCorredor("SINCRONIZANDO PERFIL GARMIN...");
    string nombres[] = { "PonteFuerte","ConTODO","DalePana","Enfocado","King","COME/OUT","VENUS","BURN","THE-END-OF-TIME",
    "Correr","Bailar","Descansar","GYM","Bicicleta","Patinar","BOX","NATACION","BASKET" };
    string fechas[] = { "11/11/2026","30/01/2020","01/08/2017","08/09/2010","15/12/2025" };

    int minutos[] = { 0, 15, 30, 45 };

    if (u->obtener_Eventos()->EsVacia()) {
        for (int i = 0; i < 5; i++) {
            int dia = rand() % 28 + 1;
            int mes = rand() % 3 + 10;
            int fecha = dia * 1000000 + mes * 10000 + 2026;
            int hora = (rand() % 16 + 6) * 100 + minutos[rand() % 4];
            u->obtener_Eventos()->Agregar(new Evento(nombres[rand() % 18], fecha, hora));
        }
    }

    if (u->obtener_Actividades()->EsVacia()) {
        for (int i = 0; i < 5; i++) {
            u->obtener_Actividades()->Agregar_Inicio(new Actividad(
                nombres[rand() % 18],
                fechas[rand() % 5],
                static_cast<float>(rand() % 100 + 10),
                rand() % 300 + 100,
                rand() % 60 + 15
            ));
        }
    }

    if (u->obtener_Rutas()->EsVacia()) {
        for (int i = 0; i < 5; i++) {
            u->obtener_Rutas()->Agregar_Inicio(new Ruta(
                "Ruta_" + to_string(i + 1),
                static_cast<float>(rand() % 50 + 50),
                rand() % 600 + 60
            ));
            u->GuardarTiempo(u->obtener_Rutas()->longitud() - 1);
            u->GuardarDistancia(u->obtener_Rutas()->longitud() - 1);
        }
    }

    int op = -1;
    while (op != 0) {
        system("cls");
        Console::BackgroundColor = ConsoleColor::Yellow;
        Console::ForegroundColor = ConsoleColor::White;
        genera_mapa(m_menu_usuario);
        if (!u->obtener_Actividades()->EsVacia()) { //O(1)
            float totalCalorias = u->obtener_Actividades()->Sumar([](Actividad* a) { return static_cast<float>(a->getCalorias()); }); //O(n)
            float totalTiempo = u->obtener_Actividades()->Sumar([](Actividad* a) { return static_cast<float>(a->getTiempo()); }); //O(n)

            int sesionesIntensas = u->obtener_Actividades()->ContarSi([](Actividad* a) { //O(n)
                return a->getCalorias() >= 200;
                });
            float quemaPorMinuto = (totalTiempo > 0) ? (totalCalorias / totalTiempo) : 0; //O(1)
            cursor(13, 28); //sesiones
            cout << sesionesIntensas << " de " << u->obtener_Actividades()->longitud(); //O(1)
            cursor(37, 28); //tiempo
            cout << totalTiempo << " min"; //O(1)
            cursor(12, 36); //calorias
            cout << totalCalorias << " kcal"; //O(1)

            cursor(29, 11);
            if (quemaPorMinuto >= 8.0f) cout << "DIAGNOSTICO: [Excelente]"; //O(1)
            else if (quemaPorMinuto >= 4.0f) cout << "DIAGNOSTICO: [Moderado] "; //O(1)
            else cout << "DIAGNOSTICO: [Bajo]"; //O(1)
        }
        cursor(18, 3);
        cout << "  " << u->obtenerNOMBRE() << "   \n";
        cursor(0, 10);
        cout << "\t\t\t\t\t\t\t\t[1] Carrusel - Actividades\n";
        cout << "\t\t\t\t\t\t\t\t[2] Eventos - Entrenamientos\n";
        cout << "\t\t\t\t\t\t\t\t[3] Rutas - Actividades\n";
        cout << "\t\t\t\t\t\t\t\t[4] ESTADISTICAS\n";
        cout << "\t\t\t\t\t\t\t\t[5] Filtrar Rutas (distancia)\n";
        cout << "\t\t\t\t\t\t\t\t[6] Analisis Eficiencia Calorica\n";
        cout << "\t\t\t\t\t\t\t\t[7] Proyeccion Predictiva Metas\n";
        cout << "\t\t\t\t\t\t\t\t[8] Metas de distancia\n";
        cout << "\t\t\t\t\t\t\t\t[9] Patrones - Entrenamientos\n";
        cout << "\t\t\t\t\t\t\t\t[10] Rutas ordenadas\n";
        cout << "\t\t\t\t\t\t\t\t[11] Mi perfil Garmin\n";
        cout << "\t\t\t\t\t\t\t\t[12] DataSet\n";
        cout << "\t\t\t\t\t\t\t\t[13] Telemetria - Sensores\n";
        cout << "\t\t\t\t\t\t\t\t[14] Sesiones de Entrenamiento\n";
        cout << "\t\t\t\t\t\t\t\t[15] Red de Coordenadas - Rutas GPS\n";
        cout << "\t\t\t\t\t\t\t\t[16] Arbol Binario - Actividades\n";
        cout << "\t\t\t\t\t\t\t\t[17] Red de Amigos - Grafo\n";
        cout << "\t\t\t\t\t\t\t\t[18] Circuito de Estaciones - Grafo\n";
        cout << "\t\t\t\t\t\t\t\t[0] CERRAR SESION\n";
        cursor(0, 37);
        cout << "\t\t\t\t\t\t\t\t[Opcion: "; cin >> op; cout << "]";

        switch (op) {
        case 1: Actividades(u); break;
        case 2: Entrenamiento(u); break;
        case 3: GestorRutas(u); break;
        case 4: {
            system("cls");
            genera_mapa(m_estadisticas); 
            cursor(0, 8);
            Console::BackgroundColor = ConsoleColor::Yellow;
            Console::ForegroundColor = ConsoleColor::Black;
            cout << "\n\t\t\t\t--- ESTADISTICAS ---\n";
            cout << "\t\t\t\tActividades registradas: " << u->obtener_Actividades()->longitud() << "\n";
            cout << "\t\t\t\tRutas largas (75+ km): " << u->obtener_Rutas()->ContarSi([](Ruta* r) { return r->ladistancia() >= 75.0f; }) << "\n";
            float km = 0.0f;
            u->obtener_Rutas()->ParaCada([&km](Ruta* r) { km += r->ladistancia(); });
            cout << "\t\t\t\tDistancia total de rutas: " << km << " km\n";
            Ruta* rapida = u->obtener_Rutas()->BuscarSi([](Ruta* r) { return r->eltiempo() < 100; });
            if (rapida != nullptr) {
                cout << "\t\t\t\tPrimera ruta rapida (<100 min):\n";
                rapida->Mostrar();
            }
            system("pause>0");
            break;
        }
        case 5: {
            system("cls");
            genera_mapa(m_filtrar_rutas); 
            cursor(0, 8);
            Console::BackgroundColor = ConsoleColor::Yellow;
            Console::ForegroundColor = ConsoleColor::Black;
            float minKm = 0.0f;
            cout << "\n\t\t\t\tDistancia minima (km): "; cin >> minKm;
            int cant = u->obtener_Rutas()->ContarSi([minKm](Ruta* r) { return r->ladistancia() >= minKm; });
            cout << "\t\t\t\tRutas encontradas: " << cant << "\n\n";
            u->obtener_Rutas()->ParaCada([minKm](Ruta* r) {
                if (r->ladistancia() >= minKm) { r->Mostrar(); cout << endl; }
                });
            system("pause>0");
            break;
        }
        case 6: AnalisisEficienciaCalorica(u); break;
        case 7: TableroPredictivoMetas(u); break;
        case 8: Metas(u); break;
        case 9: PatronesEntrenamiento(u); break;
        case 10: RutasOrdenadas(u); break;
        case 11: PerfilGarmin(u); break;
        case 12: DataSet(u); break;
        case 13: MenuTelemetria(u); break;
        case 14: MenuSesionesEntrenamientoArbol(u); break;
        case 15: RutasGPS(u); break;
        case 16: ArbolActividades(u); break;
        case 17: RedAmigos(); break;
        case 18: CircuitoEstaciones(); break;
        case 0: break;
        default: cout << "OPCION NO VALIDA!\n"; system("pause>0"); break;
        }
    }
}

void Creditos() {
    UIPantalla();
    genera_mapa(m_creditos);
    cursor(0, 11);
    UIBorde(UI_TL, UI_TR);
    UIFilaCentrada("VIDA SALUDABLE - EQUIPO DE DESARROLLO", 10);
    UIFilaCentrada("Proyecto Academico | Algoritmos y Estructuras de Datos", 4);
    UIBorde(UI_ML, UI_MR);
    UIFilaCentrada("", 10);
    UIFilaCentrada("INTEGRANTES DEL PROYECTO", 1);
    UIFilaCentrada("", 10);
    UIFilaCentrada("[*]  Cesar Unchupaico", 10);
    UIFilaCentrada("[*]  Sebastian Solis", 10);
    UIFilaCentrada("[*]  Edic Micho", 10);
    UIFilaCentrada("", 10);
    UIBorde(UI_ML, UI_MR);
    UIFilaCentrada("Estructuras: Listas, Colas, Hash, AVL, ABB y Grafos", 4);
    UIFilaCentrada("C++ / Consola Grafica Matricial 40x120", 1);
    UIPie();

    cursor(36, 27);
    UIColor(10);
    cout << "Presione una tecla para volver al menu...";
    system("pause>0");
}