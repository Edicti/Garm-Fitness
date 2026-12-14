#pragma once
#include "Interfaz.h"
class GestorGym {
private:
    ListaUsuarios<Usuario*> lst_U;
    Usuario* user;

public:
    GestorGym() : lst_U("usuarios"), user(nullptr) {
        CargarUsuarios();
    }


    void CargarUsuarios() {
        ifstream archivo("usuarios.dat", ios::binary);
        if (!archivo.is_open()) return;
        while (archivo.peek() != EOF) {
            string n = "", c = "";
            int d = 0;
            LeerString(archivo, n);
            LeerString(archivo, c);
            LeerValor(archivo, d);
            if (archivo.fail()) break;
            if (lst_U.Buscar_Por_DNI(d) == nullptr) {
                lst_U.Agregar_SinGuardar(new Usuario(n, c, d));
            }
        }
        archivo.close();
    }

    void IniciarSesionUsuario() {
        user = IniciarSesion(lst_U);
        if (!user) {
            cout << "\nUSUARIO Y/O CLAVE Y/O DNI INCORRECTOS!!!\n";
            system("pause>0");
        }
        else {
            MenuUsuario(user);
        }
    }


    void MostrarRegistro() {
        system("cls");
        lst_U.Mostrar();
        system("pause>0");
    }


    void Ejecutar() {
        system("cls");
        Console::ForegroundColor = ConsoleColor::White;
        Console::BackgroundColor = ConsoleColor::DarkCyan;

        int op = -1;
        while (op != 0) {
            Console::ForegroundColor = ConsoleColor::White;
            Console::BackgroundColor = ConsoleColor::DarkCyan;
            system("cls");
            SetConsoleOutputCP(437);
            op = Menu(op);

            switch (op) {
            case 1:
                IniciarSesionUsuario();
                break;
            case 2:
                Creditos();
                break;
            case 3:
                MostrarRegistro();
                break;
            case 0:
                cout << "SALIENDO..\n";
                break;
            default:
                cout << "[mensaje: ERROR! Opcion no valida]\n";
                system("pause>0");
                break;
            }
        }
    }
};