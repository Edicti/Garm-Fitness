#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <functional>

using namespace std;

// Funciones Auxiliares

inline void EscribirString(ostream& os, const string& s) {
    int n = static_cast<int>(s.size());
    os.write(reinterpret_cast<const char*>(&n), sizeof(n));
    if (n > 0) {
        os.write(s.data(), n);
    }
}

inline void LeerString(istream& is, string& s) {
    int n = 0;
    is.read(reinterpret_cast<char*>(&n), sizeof(n));
    if (n > 0) {
        s.resize(n);
        is.read(&s[0], n);
    }
    else {
        s.clear();
    }
}

template <typename V>
inline void EscribirValor(ostream& os, const V& v) {
    os.write(reinterpret_cast<const char*>(&v), sizeof(v));
}

template <typename V>
inline void LeerValor(istream& is, V& v) {
    is.read(reinterpret_cast<char*>(&v), sizeof(v));
}



inline int LeerEntero(const string& mensaje = "Seleccione una opcion: ") {
    int opcion;
    while (true) {
        cout << mensaje;
        if (cin >> opcion) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return opcion;
        }
        else {
            cout << "Entrada invalida. Debe ingresar un numero entero.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

inline float LeerFlotante(const string& mensaje = "Ingrese un valor decimal: ") {
    float valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
        else {
            cout << "Entrada invalida. Debe ingresar un numero valido.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

inline string LeerTexto(const string& mensaje) {
    string texto;
    cout << mensaje;
    getline(cin, texto);
    if (!texto.empty() && texto.back() == '\r') {
        texto.pop_back();
    }
    return texto;
}



template <typename T>
struct ValorNulo {
    static T Obtener() { return T{}; }
};

template <typename T>
struct ValorNulo<T*> {
    static T* Obtener() { return nullptr; }
};



template <typename T>
inline void LiberarValor(T*& val) {
    delete val;
    val = nullptr;
}

template <typename T>
inline void LiberarValor(T& val) {

}

template <typename T>
inline void MostrarElemento(T* val) {
    if (val != nullptr) val->Mostrar();
}

template <typename T>
inline void MostrarElemento(const T& val) {
    val.Mostrar();
}

template <typename T>
inline void GuardarElemento(T* val, ofstream& archivo) {
    if (val != nullptr) val->GuardarBin(archivo);
}

template <typename T>
inline void GuardarElemento(const T& val, ofstream& archivo) {
    val.GuardarBin(archivo);
}

template <typename T>
inline string ElementoToString(T* val) {
    return (val != nullptr) ? val->toString() : "";
}

template <typename T>
inline string ElementoToString(const T& val) {
    return val.toString();
}

template <typename T>
inline int GetDNI(T* val) {
    return (val != nullptr) ? val->obtenerDNI() : -1;
}

template <typename T>
inline int GetDNI(const T& val) {
    return val.obtenerDNI();
}

template <typename T>
inline string GetClave(T* val) {
    return (val != nullptr) ? val->obtenerCLAVE() : "";
}

template <typename T>
inline string GetClave(const T& val) {
    return val.obtenerCLAVE();
}

template <typename T>
inline string GetNombre(T* val) {
    return (val != nullptr) ? val->obtenerNOMBRE() : "";
}

template <typename T>
inline string GetNombre(const T& val) {
    return val.obtenerNOMBRE();
}

template <typename T>
inline int GetTiempo(T* val) {
    return (val != nullptr) ? val->eltiempo() : -1;
}

template <typename T>
inline int GetTiempo(const T& val) {
    return val.eltiempo();
}

template <typename T>
inline float GetDistancia(T* val) {
    return (val != nullptr) ? val->ladistancia() : -1.0f;
}

template <typename T>
inline float GetDistancia(const T& val) {
    return val.ladistancia();
}

//Clase Nodo

template<typename T>
class Nodo {
public:
    T valor;
    Nodo<T>* siguiente;

    Nodo(T val, Nodo<T>* sig = nullptr) : valor(val), siguiente(sig) {}
};

//Lista Simplemente Enlazada 
template <typename T>
class Lista {
protected:
    Nodo<T>* inicio;
    int tam;
    string tipo;

public:
    Lista(string t) : inicio(nullptr), tam(0), tipo(t) {}

    virtual ~Lista() {
        Vaciar();
    }

    void Vaciar() {
        while (inicio != nullptr) {
            Nodo<T>* temp = inicio;
            inicio = inicio->siguiente;
            LiberarValor(temp->valor);
            delete temp;
        }
        tam = 0;
    }

    void Agregar_Inicio(T val) {
        Nodo<T>* nuevo = new Nodo<T>(val, inicio);
        inicio = nuevo;
        tam++;
        Guardar(nuevo);
    }


    void Agregar_SinGuardar(T val) {
        Nodo<T>* nuevo = new Nodo<T>(val, inicio);
        inicio = nuevo;
        tam++;
    }

    void Mostrar() const {
        Nodo<T>* temp = inicio;
        while (temp != nullptr) {
            MostrarElemento(temp->valor);
            cout << endl;
            temp = temp->siguiente;
        }
    }

    void Guardar(Nodo<T>* temp) {
        if (!temp) return;
        ofstream archivo(tipo + ".dat", ios::app | ios::binary);
        if (archivo.is_open()) {
            GuardarElemento(temp->valor, archivo);
            archivo.close();
        }
    }

    Nodo<T>* Buscar(Nodo<T>* nodo_a_buscar) {
        Nodo<T>* nodo = inicio;
        while (nodo != nullptr) {
            if (nodo == nodo_a_buscar) return nodo;
            nodo = nodo->siguiente;
        }
        return nullptr;
    }

    T Buscar_por_Tiempo(int dato) {
        Nodo<T>* nodo = inicio;
        while (nodo != nullptr) {
            if (GetTiempo(nodo->valor) == dato)
                return nodo->valor;
            nodo = nodo->siguiente;
        }
        return ValorNulo<T>::Obtener();
    }

    T Buscar_por_Distancia(float dato) {
        Nodo<T>* nodo = inicio;
        while (nodo != nullptr) {
            if (GetDistancia(nodo->valor) == dato)
                return nodo->valor;
            nodo = nodo->siguiente;
        }
        return ValorNulo<T>::Obtener();
    }

    void EliminarInicio() {
        if (inicio == nullptr) return;
        Nodo<T>* temp = inicio;
        inicio = inicio->siguiente;
        LiberarValor(temp->valor);
        delete temp;
        tam--;
    }

    void EliminarEnPos(int pos) {
        if (pos < 0 || pos >= tam || inicio == nullptr) return;
        if (pos == 0) {
            EliminarInicio();
            return;
        }
        Nodo<T>* temp = inicio;
        for (int i = 0; i < pos - 1; i++) {
            temp = temp->siguiente;
        }
        Nodo<T>* nodo_a_eliminar = temp->siguiente;
        temp->siguiente = nodo_a_eliminar->siguiente;
        LiberarValor(nodo_a_eliminar->valor);
        delete nodo_a_eliminar;
        tam--;
    }

    void EliminarFinal() {
        if (tam > 1) EliminarEnPos(tam - 1);
        else EliminarInicio();
    }

    template <typename F>
    int ContarSi(F condicion) {
        int cont = 0;
        Nodo<T>* nodo = inicio;
        while (nodo != nullptr) {
            if (condicion(nodo->valor)) cont++;
            nodo = nodo->siguiente;
        }
        return cont;
    }

    template <typename F>
    void ParaCada(F accion) {
        Nodo<T>* nodo = inicio;
        while (nodo != nullptr) {
            accion(nodo->valor);
            nodo = nodo->siguiente;
        }
    }

    template <typename F>
    T BuscarSi(F condicion) {
        Nodo<T>* nodo = inicio;
        while (nodo != nullptr) {
            if (condicion(nodo->valor)) return nodo->valor;
            nodo = nodo->siguiente;
        }
        return ValorNulo<T>::Obtener();
    }

    Nodo<T>* Get_Inicio() { return inicio; }
    int longitud() const { return tam; }
    bool EsVacia() const { return (inicio == nullptr); }
};

// Lista de Usuarios

template<typename T>
class ListaUsuarios : public Lista<T> {
public:
    ListaUsuarios(string t) : Lista<T>(t) {}

    Nodo<T>* Buscar_Por_DNI(int dni) {
        Nodo<T>* nodo = this->inicio;
        while (nodo != nullptr) {
            if (GetDNI(nodo->valor) == dni)
                return nodo;
            nodo = nodo->siguiente;
        }
        return nullptr;
    }

    Nodo<T>* Buscar_Por_CLAVE(const string& c) {
        Nodo<T>* nodo = this->inicio;
        while (nodo != nullptr) {
            if (GetClave(nodo->valor) == c)
                return nodo;
            nodo = nodo->siguiente;
        }
        return nullptr;
    }

    Nodo<T>* Buscar_Por_NOMBRE(const string& n) {
        Nodo<T>* nodo = this->inicio;
        while (nodo != nullptr) {
            if (GetNombre(nodo->valor) == n)
                return nodo;
            nodo = nodo->siguiente;
        }
        return nullptr;
    }

    bool Usuario_Encontrado(const string& n, const string& c, int d) {
        Nodo<T>* nodo = this->inicio;
        while (nodo != nullptr) {
            if (GetNombre(nodo->valor) == n &&
                GetClave(nodo->valor) == c &&
                GetDNI(nodo->valor) == d)
                return true;
            nodo = nodo->siguiente;
        }
        return false;
    }

    T Obtener_Usuario(const string& n, const string& c, int d) {
        Nodo<T>* nodo = this->inicio; //O(1)

        while (nodo != nullptr) { //O(n)
            if (GetNombre(nodo->valor) == n && //O(1)
                GetClave(nodo->valor) == c && //O(1)
                GetDNI(nodo->valor) == d) //O(1)
                return nodo->valor; //O(1)
            nodo = nodo->siguiente; //O(1)
        }

        return ValorNulo<T>::Obtener();
    }
};

//Lista Enlazada Circular

template<typename T>
class ListaCircular {
private:
    Nodo<T>* inicio;
    Nodo<T>* fin;
    int tam;
    string tipo;

public:
    ListaCircular(string t) : inicio(nullptr), fin(nullptr), tam(0), tipo(t) {}

    ~ListaCircular() {
        Vaciar();
    }

    void Vaciar() {
        if (inicio == nullptr) return;
        Nodo<T>* aux = inicio;
        for (int i = 0; i < tam; i++) {
            Nodo<T>* temp = aux;
            aux = aux->siguiente;
            LiberarValor(temp->valor);
            delete temp;
        }
        inicio = nullptr;
        fin = nullptr;
        tam = 0;
    }

    void Agregar_Inicio(T val) {
        Nodo<T>* nuevo = new Nodo<T>(val);
        if (inicio == nullptr) {
            inicio = nuevo;
            nuevo->siguiente = inicio;
            fin = nuevo;
        }
        else {

            nuevo->siguiente = inicio;
            fin->siguiente = nuevo;
            inicio = nuevo;
        }
        tam++;
        Guardar(nuevo);
    }

    void Mostrar() const {
        if (inicio == nullptr) return;
        Nodo<T>* temp = inicio;
        cout << "ACTIVIDADES REGISTRADAS\n";
        do {
            cout << ElementoToString(temp->valor) << endl;
            temp = temp->siguiente;
        } while (temp != inicio);
    }

    void MostrarUna(Nodo<T>* temp) const {
        if (temp == nullptr) return;
        MostrarElemento(temp->valor);
        cout << endl;
    }

    void Guardar(Nodo<T>* temp) {
        if (!temp) return;
        ofstream archivo(tipo + ".dat", ios::app | ios::binary);
        if (archivo.is_open()) {
            GuardarElemento(temp->valor, archivo);
            archivo.close();
        }
    }

    int longitud() const { return tam; }

    template <typename F>
    int ContarSi(F condicion) {
        if (inicio == nullptr) return 0; //O(1)
        int cont = 0; //O(1)
        Nodo<T>* temp = inicio; //O(1)
        do {
            if (condicion(temp->valor)) cont++; //O(1)
            temp = temp->siguiente; //O(1)
        } while (temp != inicio); //O(n)
        return cont; //O(1)
    }

    template <typename F>
    float Sumar(F selector) {
        if (inicio == nullptr) return 0; //O(1)
        float total = 0; //O(1)
        Nodo<T>* temp = inicio; //O(1)
        do {
            total += selector(temp->valor); //O(1)
            temp = temp->siguiente; //O(1)
        } while (temp != inicio); //O(n)
        return total; //O(1)
    }

    Nodo<T>* Get_Inicio() { return inicio; }
    bool EsVacia() const { return (inicio == nullptr); }
};

// Cola 

template<typename E>
class Cola {
private:
    Nodo<E>* inicio;
    Nodo<E>* fin;
    int tam;

public:
    Cola() : inicio(nullptr), fin(nullptr), tam(0) {}

    ~Cola() {
        Vaciar();
    }

    void Agregar(E v) {
        Nodo<E>* nodo = new Nodo<E>(v);
        if (EsVacia()) {
            inicio = nodo;
            fin = inicio;
        }
        else {
            fin->siguiente = nodo;
            fin = nodo;
        }
        tam++;
    }

    E Sacar() {
        if (inicio == nullptr) {
            return ValorNulo<E>::Obtener();
        }
        Nodo<E>* temp = inicio;
        E dato = temp->valor;
        if (inicio == fin) {
            inicio = nullptr;
            fin = nullptr;
        }
        else {
            inicio = inicio->siguiente;
        }
        delete temp;
        tam--;
        return dato;
    }

    void Ver() const {
        cout << "EVENTOS REGISTRADOS\n";
        Nodo<E>* temp = inicio;
        while (temp != nullptr) {
            cout << ElementoToString(temp->valor) << endl;
            temp = temp->siguiente;
        }
    }

    bool EsVacia() const { return (inicio == nullptr); }

    void VerPrimero() const {
        if (EsVacia()) return;
        MostrarElemento(inicio->valor);
        cout << endl;
    }

    E Frente() {
        if (EsVacia()) {
            return ValorNulo<E>::Obtener();
        }
        return inicio->valor;
    }

    template <typename F>
    int ContarSi(F condicion) {
        int cont = 0;
        Nodo<E>* temp = inicio;
        while (temp != nullptr) {
            if (condicion(temp->valor)) cont++;
            temp = temp->siguiente;
        }
        return cont;
    }

    void Vaciar() {
        while (inicio != nullptr) {
            Nodo<E>* temp = inicio;
            inicio = inicio->siguiente;
            LiberarValor(temp->valor);
            delete temp;
        }
        fin = nullptr;
        tam = 0;
    }

    Nodo<E>* Inicio() { return inicio; }
    int longitud() const { return tam; }
};

// TABLA HASH ---------------------------------------------

template<typename T>
struct HashNode {
    string key;
    T value;
    HashNode* next;
    HashNode(string& key, T value)
        : key(key), value(value), next(nullptr) {
    }
};

template<typename T>
class HashTable {
private:
    HashNode<T>** tabla;
    size_t capacidad;
    size_t numElements;

    size_t hashFunction(string& key) {
        size_t hash = 0;
        size_t prime = 31;
        for (char ch : key) {
            hash = hash * prime + ch;
        }

        return hash % capacidad;
    }

public:
    HashTable(size_t capacidad = 17) : capacidad(capacidad), numElements(0) {
        tabla = new HashNode<T>*[capacidad];
        for (size_t i = 0; i < capacidad; ++i) {
            tabla[i] = nullptr;
        }
    }
    ~HashTable() {
        for (size_t i = 0; i < capacidad; ++i) {
            HashNode<T>* current = tabla[i];
            while (current != nullptr) {
                HashNode<T>* toDelete = current;
                current = current->next;
                delete toDelete;
            }
        }
        delete[] tabla;
    }

    void insertar(string& key, T value) {
        size_t index = hashFunction(key);
        HashNode<T>* temp = tabla[index];

        //STRING
        //while (temp != nullptr) {
        //    if (temp->key == key) {
        //        temp->value = value;
        //        return;
        //    }
        //    temp = temp->next;
        //
        //}

        //INT
        if (tabla[index] != nullptr) {
            for (int i = (index + 1) % capacidad; i != index; i = (i + 1) % capacidad) {
                if (temp->key == key) {
                    temp->value = value;
                    return;
                }
            }
        }
        else {
            temp->value = value;
            return;
        }

        HashNode<T>* newNode = new HashNode<T>(key, value);
        newNode->next = tabla[index];
        tabla[index] = newNode;
        numElements++;
    }

    T buscar(string& _key) {
        size_t index = hashFunction(_key);
        HashNode<T>* temp = tabla[index];

        while (temp != nullptr) {
            if (temp->key == _key) {
                return (temp->value);
            }
            temp = temp->next;
        }
        return nullptr;
    }

    bool eliminar(string& _key) {
        size_t index = hashFunction(_key);
        HashNode<T>* actual = tabla[index];
        HashNode<T>* prev = nullptr;

        while (actual != nullptr) {
            if (actual->key == _key) {
                if (prev == nullptr) {
                    tabla[index] = actual->next;
                }
                else {
                    prev->next = actual->next;
                }
                delete actual;
                numElements--;
                return true;
            }
            prev = actual;
            actual = actual->next;
        }
        return false;
    }

    void imprimir() {
        for (size_t i = 0; i < capacidad; ++i) {
            Console::BackgroundColor = ConsoleColor::Yellow;
            Console::ForegroundColor = ConsoleColor::Black;
            HashNode<T>* temp = tabla[i];
            cout << "        \n";
            if (temp == nullptr) continue;
            cout << "\t\t\t\t| > ID: " << i << " |\n";
            while (temp != nullptr) {
                cout << "\t\t\t\t| > Key: " << temp->key << " |\n";
                temp->value->Mostrar();
                temp = temp->next;
                cout << "        \n";
            }
        }
    }
    bool EsVacia() { return numElements == 0; }
    void Filtrar(function<bool(T)> condicion) {
        for (size_t i = 0; i < capacidad; ++i) {
            HashNode<T>* temp = tabla[i];
            while (temp != nullptr) {
                if (condicion(temp->value)) {
                    cout << "\nID: " << i << " | Key: " << temp->key << endl;
                    temp->value->Mostrar();
                    cout << endl;
                }
                temp = temp->next;
            }
        }
    }
    size_t Contar() { return numElements; }

    bool Contiene(string& key) { return buscar(key) != nullptr; }

    void Vaciar() {
        for (size_t i = 0; i < capacidad; ++i) {
            HashNode<T>* actual = tabla[i];
            while (actual != nullptr) {
                HashNode<T>* borrar = actual;
                actual = actual->next;
                delete borrar;
            }
            tabla[i] = nullptr;
        }
        numElements = 0;
    }
    float FactorDeCarga() { return (float)numElements / capacidad; }

    bool Actualizar(string& key, T nuevoValor) {
        for (HashNode<T>* t = tabla[hashFunction(key)]; t != nullptr; t = t->next)
            if (t->key == key) { t->value = nuevoValor; return true; }
        return false;
    }

    int ContarSi(function<bool(T)> condicion) {
        int c = 0;
        for (size_t i = 0; i < capacidad; ++i)
            for (HashNode<T>* t = tabla[i]; t != nullptr; t = t->next)
                if (condicion(t->value)) c++;
        return c;
    }

};

//ARBOL BINARIO BALANCEADO
template<typename T>
class NodoAVL {
public:
    T elemento;
    NodoAVL* izq;
    NodoAVL* der;
    int altura;
    NodoAVL() {
        izq = nullptr;
        der = nullptr;
        altura = 0;
    }
};

template <typename T, typename U>
class ArbolAVL {
private:
    NodoAVL<T>* raiz;
    void (*procesar)(T);
    typedef function<U(U, U)> Comp;       //    Lambda1.1 -> comparar por esfuerzo
    typedef function<bool(U, U)> Filt;       //    Lambda2 -> filtrar
    Comp comparar;
    Filt filtrar;

    bool _buscarTSS(NodoAVL<T>* nodo, U e) {
        if (nodo == nullptr) return false;
        else {
            U r = comparar(static_cast<U>(nodo->elemento->getEsfuerzo()), e);
            if (r == 0) return true;
            else if (r < 0) {
                return _buscarTSS(nodo->der, e);
            }
            else {
                return _buscarTSS(nodo->izq, e);
            }
        }
    }
    NodoAVL<T>* _obtenerTSS(NodoAVL<T>* nodo, U e) {
        if (nodo == nullptr) return nullptr;
        else {
            U r = comparar(static_cast<U>(nodo->elemento->getEsfuerzo()), e);
            if (r == 0) return nodo;
            else if (r < 0) {
                return _obtenerTSS(nodo->der, e);
            }
            else {
                return _obtenerTSS(nodo->izq, e);
            }
        }
    }

    bool _buscarCal(NodoAVL<T>* nodo, U e) {
        if (nodo == nullptr) return false;
        else {
            U r = comparar(static_cast<U>(nodo->elemento->getCalorias()), e);
            if (r == 0) return true;
            else if (r < 0) {
                return _buscarCal(nodo->der, e);
            }
            else {
                return _buscarCal(nodo->izq, e);
            }
        }
    }

    NodoAVL<T>* _obtenerCal(NodoAVL<T>* nodo, U e) {
        if (nodo == nullptr) return nullptr;
        else {
            U r = comparar(static_cast<U>(nodo->elemento->getCalorias()), e);
            if (r == 0) return nodo;
            else if (r < 0) {
                return _obtenerCal(nodo->der, e);
            }
            else {
                return _obtenerCal(nodo->izq, e);
            }
        }
    }

    int _cantidad(NodoAVL<T>* nodo) {
        if (nodo == nullptr)
            return 0;
        else
        {
            int ci, cd;
            ci = _cantidad(nodo->izq);
            cd = _cantidad(nodo->der);
            return 1 + ci + cd;
        }
    }

    int _altura(NodoAVL<T>* nodo) {
        if (nodo == nullptr)return 0;
        return nodo->altura;
    }
    void _rotarDerecha(NodoAVL<T>*& nodo) {
        NodoAVL<T>* p = nodo->izq;
        nodo->izq = p->der;
        p->der = nodo;
        nodo = p;
    }
    void _rotarIzquierda(NodoAVL<T>*& nodo) {
        NodoAVL<T>* p = nodo->der;
        nodo->der = p->izq;
        p->izq = nodo;
        nodo = p;
    }
    void _balanceo(NodoAVL<T>*& nodo) {
        int hizq = _altura(nodo->izq);
        int hder = _altura(nodo->der);
        int fb = hder - hizq;

        if (fb > 1) {   //rotar a la izquierda
            int hhizq = _altura(nodo->der->izq);
            int hhder = _altura(nodo->der->der);
            if (hhizq > hhder) {    //verificar si aplica doble rotación
                _rotarDerecha(nodo->der);
            }
            _rotarIzquierda(nodo);
        }
        if (fb < -1) {//rotar a La derecha
            int hhizq = _altura(nodo->izq->izq);
            int hhder = _altura(nodo->izq->der);
            if (hhizq < hhder) {//verificar si aplica doble rotación
                _rotarIzquierda(nodo->izq);
            }
            _rotarDerecha(nodo);
        }
        //Actualizar la altura del nodo raiz
        hizq = _altura(nodo->izq);
        hder = _altura(nodo->der);
        nodo->altura = 1 + ((hizq > hder) ? hizq : hder);
    }
    bool _insertarTSS(NodoAVL<T>*& nodo, T e) {
        if (nodo == nullptr) {
            //nuevo elemento
            nodo = new NodoAVL<T>();
            nodo->elemento = e;
            return 1;
        }
        else if (e->getEsfuerzo() == nodo->elemento->getEsfuerzo()) return 0;
        else if (e->getEsfuerzo() < nodo->elemento->getEsfuerzo()) _insertarTSS(nodo->izq, e);
        else if (e->getEsfuerzo() > nodo->elemento->getEsfuerzo()) _insertarTSS(nodo->der, e);
        _balanceo(nodo);
        return 1;
    }
    bool _insertarCal(NodoAVL<T>*& nodo, T e) {
        if (nodo == nullptr) {
            //nuevo elemento
            nodo = new NodoAVL<T>();
            nodo->elemento = e;
            return 1;
        }
        else if (e->getCalorias() == nodo->elemento->getCalorias()) return 0;
        else if (e->getCalorias() < nodo->elemento->getCalorias()) _insertarCal(nodo->izq, e);
        else if (e->getCalorias() > nodo->elemento->getCalorias()) _insertarCal(nodo->der, e);
        _balanceo(nodo);
        return 1;
    }
    void _inOrden(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return;
        _inOrden(nodo->izq);
        procesar(nodo->elemento);
        _inOrden(nodo->der);
    }
    void _finOrdenCal(NodoAVL<T>* nodo, U s, int& c) {
        if (nodo == nullptr) return;
        _finOrdenCal(nodo->izq, s, c);
        if (filtrar(static_cast<U>(nodo->elemento->getCalorias()), s)) {
            procesar(nodo->elemento);
            c++;
        }
        _finOrdenCal(nodo->der, s, c);
    }
    void _finOrdenTSS(NodoAVL<T>* nodo, U s, int& c) {
        if (nodo == nullptr) return;
        _finOrdenTSS(nodo->izq, s, c);
        if (filtrar(static_cast<U>(nodo->elemento->getEsfuerzo()), s)) {
            procesar(nodo->elemento);
            c++;
        }
        _finOrdenTSS(nodo->der, s, c);
    }
    void _inOrdenH(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return;
        _inOrdenH(nodo->izq);
        procesar(nodo->altura);
        _inOrdenH(nodo->der);
    }
    void _preOrden(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return;
        procesar(nodo->elemento);
        _preOrden(nodo->izq);
        _preOrden(nodo->der);
    }
    void _preOrdenH(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return;
        procesar(nodo->altura);
        _preOrdenH(nodo->izq);
        _preOrdenH(nodo->der);
    }
    void _postOrden(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return;
        _postOrden(nodo->izq);
        _postOrden(nodo->der);
        procesar(nodo->elemento);
    }
    void _postOrdenH(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return;
        _postOrdenH(nodo->izq);
        _postOrdenH(nodo->der);
        procesar(nodo->altura);
    }

public:
    ArbolAVL(void(*nuevaFuncion)(T)) :
        procesar(nuevaFuncion), raiz(nullptr) {
        this->comparar = [](U a, U b) {return a - b; };
        this->filtrar = [](U a, U b) { return a > b; };
    }
    bool insertarTSS(T e) { return _insertarTSS(raiz, e); }
    bool insertarCal(T e) { return _insertarCal(raiz, e); }

    void preOrden() { _preOrden(raiz); }
    void preOrdenH() { _preOrdenH(raiz); }
    void inOrden() { _inOrden(raiz); }
    void inOrdenH() { _inOrdenH(raiz); }
    void postOrden() { _postOrden(raiz); }
    void postOrdenH() { _postOrdenH(raiz); }

    int altura() { return _altura(raiz); }
    void rotarDerecha() { _rotarDerecha(raiz); }
    void rotarIzquierda() { _rotarIzquierda(raiz); }

    int cantidad() { return _cantidad(raiz); }
    bool buscarTSS(U e) { return _buscarTSS(raiz, e); }
    bool buscarCal(U e) { return _buscarCal(raiz, e); }
    NodoAVL<T>* obtenerTSS(U e) { return _obtenerTSS(raiz, e); }
    NodoAVL<T>* obtenerCal(U e) { return _obtenerCal(raiz, e); }

    void filtrarCal(U s) {
        cout << "Filtrar por calorias\n";
        int c = 0;
        _finOrdenCal(raiz, s, c);
        cout << "Cantidad filtrada: " << c << "/" << cantidad() << endl;
    }
    void filtrarTSS(U s) {
        cout << "Filtrar por TSS\n";
        int c = 0;
        _finOrdenTSS(raiz, s, c);
        cout << "Cantidad filtrada: " << c << "/" << cantidad() << endl;
    }
    

    //  Recorrido por niveles (en anchura) usando la Cola propia
    void porNiveles() {
        if (raiz == nullptr) {
            cout << "\t\t\t\t(arbol vacio)\n";
            return;
        }
        Cola<NodoAVL<T>*> cola;
        cola.Agregar(raiz);
        while (!cola.EsVacia()) {
            NodoAVL<T>* actual = cola.Sacar();
            procesar(actual->elemento);
            if (actual->izq != nullptr) cola.Agregar(actual->izq);
            if (actual->der != nullptr) cola.Agregar(actual->der);
        }
    }

    //  Consulta por rango [a, b] de TSS (poda las ramas que no aplican)
    int rangoTSS(U a, U b) {
        cout << "Filtrar por rango de TSS [" << a << " - " << b << "]\n";
        int c = 0;
        _rangoTSS(raiz, a, b, c);
        cout << "Cantidad en rango: " << c << "/" << cantidad() << endl;
        return c;
    }

    //  Elemento menor y mayor (extremo izquierdo y extremo derecho del arbol)
    void mostrarExtremos() {
        if (raiz == nullptr) {
            cout << "\t\t\t\t(arbol vacio)\n";
            return;
        }
        NodoAVL<T>* menor = raiz;
        while (menor->izq != nullptr) menor = menor->izq;
        NodoAVL<T>* mayor = raiz;
        while (mayor->der != nullptr) mayor = mayor->der;
        cout << "MENOR:";
        procesar(menor->elemento);
        cout << "\nMAYOR:";
        procesar(mayor->elemento);
        cout << endl;
    }

private:
    void _rangoTSS(NodoAVL<T>* nodo, U a, U b, int& c) {
        if (nodo == nullptr) return;
        U k = static_cast<U>(nodo->elemento->getEsfuerzo());
        if (a < k) _rangoTSS(nodo->izq, a, b, c);
        if (a <= k && k <= b) {
            procesar(nodo->elemento);
            c++;
        }
        if (k < b) _rangoTSS(nodo->der, a, b, c);
    }
};


template<typename T>
class NodoABB {
public:
    T elemento;
    NodoABB<T>* izq;
    NodoABB<T>* der;
    NodoABB(T e) : elemento(e), izq(nullptr), der(nullptr) {}
};

template<typename T>
class ArbolBinario {
private:
    NodoABB<T>* raiz;
    int tam;
    function<float(T)> clave;   // Lambda: define por que campo se ordena el arbol

    void _insertar(NodoABB<T>*& nodo, T e) {
        if (nodo == nullptr) {
            nodo = new NodoABB<T>(e);
            tam++;
        }
        else if (clave(e) < clave(nodo->elemento)) _insertar(nodo->izq, e);
        else _insertar(nodo->der, e);
    }

    NodoABB<T>* _buscar(NodoABB<T>* nodo, float k) {
        if (nodo == nullptr) return nullptr;
        float kn = clave(nodo->elemento);
        if (k == kn) return nodo;
        if (k < kn) return _buscar(nodo->izq, k);
        return _buscar(nodo->der, k);
    }

    // Extrae (y devuelve) el menor elemento del subarbol
    T _extraerMinimo(NodoABB<T>*& nodo) {
        if (nodo->izq != nullptr) return _extraerMinimo(nodo->izq);
        T e = nodo->elemento;
        NodoABB<T>* aBorrar = nodo;
        nodo = nodo->der;
        delete aBorrar;
        return e;
    }

    bool _eliminar(NodoABB<T>*& nodo, float k) {
        if (nodo == nullptr) return false;
        float kn = clave(nodo->elemento);
        if (k < kn) return _eliminar(nodo->izq, k);
        if (k > kn) return _eliminar(nodo->der, k);
        // Nodo encontrado: 3 casos
        if (nodo->izq == nullptr) {                 // sin hijo izquierdo
            NodoABB<T>* aBorrar = nodo;
            nodo = nodo->der;
            delete aBorrar;
        }
        else if (nodo->der == nullptr) {            // sin hijo derecho
            NodoABB<T>* aBorrar = nodo;
            nodo = nodo->izq;
            delete aBorrar;
        }
        else {                                      // dos hijos: sucesor in-orden
            nodo->elemento = _extraerMinimo(nodo->der);
        }
        tam--;
        return true;
    }

    int _altura(NodoABB<T>* nodo) {
        if (nodo == nullptr) return 0;
        int hi = _altura(nodo->izq);
        int hd = _altura(nodo->der);
        return 1 + ((hi > hd) ? hi : hd);
    }

    int _hojas(NodoABB<T>* nodo) {
        if (nodo == nullptr) return 0;
        if (nodo->izq == nullptr && nodo->der == nullptr) return 1;
        return _hojas(nodo->izq) + _hojas(nodo->der);
    }

    void _vaciar(NodoABB<T>*& nodo) {
        if (nodo == nullptr) return;
        _vaciar(nodo->izq);
        _vaciar(nodo->der);
        delete nodo;
        nodo = nullptr;
    }

    template <typename F>
    void _inOrden(NodoABB<T>* nodo, F& f) {
        if (nodo == nullptr) return;
        _inOrden(nodo->izq, f);
        f(nodo->elemento);
        _inOrden(nodo->der, f);
    }

    template <typename F>
    void _preOrden(NodoABB<T>* nodo, F& f) {
        if (nodo == nullptr) return;
        f(nodo->elemento);
        _preOrden(nodo->izq, f);
        _preOrden(nodo->der, f);
    }

    template <typename F>
    void _postOrden(NodoABB<T>* nodo, F& f) {
        if (nodo == nullptr) return;
        _postOrden(nodo->izq, f);
        _postOrden(nodo->der, f);
        f(nodo->elemento);
    }

    template <typename F>
    int _rango(NodoABB<T>* nodo, float a, float b, F& f) {
        if (nodo == nullptr) return 0;
        float k = clave(nodo->elemento);
        int c = 0;
        if (a < k) c += _rango(nodo->izq, a, b, f);   // a la izquierda solo hay claves < k
        if (a <= k && k <= b) {
            f(nodo->elemento);
            c++;
        }
        if (k <= b) c += _rango(nodo->der, a, b, f);  // a la derecha hay claves >= k
        return c;
    }

    template <typename F>
    void _dibujar(NodoABB<T>* nodo, int nivel, F& texto, const string& margen) {
        if (nodo == nullptr) return;
        _dibujar(nodo->der, nivel + 1, texto, margen);
        cout << margen << string(nivel * 4, ' ') << ((nivel == 0) ? "R-" : "+-") << texto(nodo->elemento) << "\n";
        _dibujar(nodo->izq, nivel + 1, texto, margen);
    }

public:
    ArbolBinario(function<float(T)> k) : raiz(nullptr), tam(0), clave(k) {}
    ~ArbolBinario() { Vaciar(); }
    ArbolBinario(const ArbolBinario&) = delete;
    ArbolBinario& operator=(const ArbolBinario&) = delete;

    void Vaciar() { _vaciar(raiz); tam = 0; }
    void Insertar(T e) { _insertar(raiz, e); }
    bool Eliminar(float k) { return _eliminar(raiz, k); }

    T Buscar(float k) {
        NodoABB<T>* n = _buscar(raiz, k);
        return (n != nullptr) ? n->elemento : ValorNulo<T>::Obtener();
    }
    bool Existe(float k) { return _buscar(raiz, k) != nullptr; }

    T Minimo() {
        if (raiz == nullptr) return ValorNulo<T>::Obtener();
        NodoABB<T>* n = raiz;
        while (n->izq != nullptr) n = n->izq;
        return n->elemento;
    }
    T Maximo() {
        if (raiz == nullptr) return ValorNulo<T>::Obtener();
        NodoABB<T>* n = raiz;
        while (n->der != nullptr) n = n->der;
        return n->elemento;
    }

    int Cantidad() const { return tam; }
    bool EsVacio() const { return raiz == nullptr; }
    int Altura() { return _altura(raiz); }
    int Hojas() { return _hojas(raiz); }

    // Altura minima que tendria un arbol con la misma cantidad de nodos
    int AlturaOptima() const {
        int h = 0;
        for (int x = tam; x > 0; x /= 2) h++;
        return h;
    }

    template <typename F> void InOrden(F f) { _inOrden(raiz, f); }
    template <typename F> void PreOrden(F f) { _preOrden(raiz, f); }
    template <typename F> void PostOrden(F f) { _postOrden(raiz, f); }

    // Elementos con clave en [a, b]
    template <typename F> int Rango(float a, float b, F f) { return _rango(raiz, a, b, f); }

    // Recorrido por niveles
    template <typename F>
    void PorNiveles(F f) {
        if (raiz == nullptr) return;
        Cola<NodoABB<T>*> cola;
        cola.Agregar(raiz);
        int nivel = 0;
        while (!cola.EsVacia()) {
            int cantidad = cola.longitud();
            for (int i = 0; i < cantidad; i++) {
                NodoABB<T>* actual = cola.Sacar();
                f(actual->elemento, nivel);
                if (actual->izq != nullptr) cola.Agregar(actual->izq);
                if (actual->der != nullptr) cola.Agregar(actual->der);
            }
            nivel++;
        }
    }

    // Dibuja el arbol de lado (raiz a la izquierda, mayores arriba)
    template <typename F>
    void Dibujar(F texto, const string& margen = "") { _dibujar(raiz, 0, texto, margen); }
};



template<typename T>
class Grafo {
private:
    struct Arista {
        int destino;
        float peso;
        Arista* sig;
        Arista(int d, float p) : destino(d), peso(p), sig(nullptr) {}
    };

    T* datos;
    Arista** ady;
    int n;
    int cap;
    int numAristas;

    bool _valido(int v) const { return v >= 0 && v < n; }

    // Inserta la arista a -> b al final de la lista de a
    void _enlazar(int a, int b, float peso) {
        Arista* nueva = new Arista(b, peso);
        if (ady[a] == nullptr) ady[a] = nueva;
        else {
            Arista* t = ady[a];
            while (t->sig != nullptr) t = t->sig;
            t->sig = nueva;
        }
    }

    template <typename F>
    void _dfs(int v, bool* vis, int prof, int& cont, F& visitar) {
        vis[v] = true;
        cont++;
        visitar(v, prof);
        for (Arista* a = ady[v]; a != nullptr; a = a->sig)
            if (!vis[a->destino]) _dfs(a->destino, vis, prof + 1, cont, visitar);
    }

    void _marcar(int v, bool* vis) {
        vis[v] = true;
        for (Arista* a = ady[v]; a != nullptr; a = a->sig)
            if (!vis[a->destino]) _marcar(a->destino, vis);
    }

public:
    Grafo(int capacidad = 100) : n(0), cap(capacidad), numAristas(0) {
        datos = new T[cap];
        ady = new Arista * [cap];
        for (int i = 0; i < cap; i++) ady[i] = nullptr;
    }

    ~Grafo() {
        for (int i = 0; i < n; i++) {
            Arista* a = ady[i];
            while (a != nullptr) {
                Arista* t = a;
                a = a->sig;
                delete t;
            }
            LiberarValor(datos[i]);
        }
        delete[] ady;
        delete[] datos;
    }
    Grafo(const Grafo&) = delete;
    Grafo& operator=(const Grafo&) = delete;

    int Vertices() const { return n; }
    int Aristas() const { return numAristas; }
    int Capacidad() const { return cap; }
    bool EsVacio() const { return n == 0; }
    T Dato(int v) { return _valido(v) ? datos[v] : ValorNulo<T>::Obtener(); }

    // Devuelve el indice del vertice o -1 si el grafo esta lleno
    int AgregarVertice(T dato) {
        if (n >= cap) return -1;
        datos[n] = dato;
        ady[n] = nullptr;
        n++;
        return n - 1;
    }

    bool ExisteArista(int a, int b) {
        if (!_valido(a) || !_valido(b)) return false;
        for (Arista* t = ady[a]; t != nullptr; t = t->sig)
            if (t->destino == b) return true;
        return false;
    }

    // Peso de la arista a-b o -1 si no existe
    float PesoArista(int a, int b) {
        if (!_valido(a) || !_valido(b)) return -1.0f;
        for (Arista* t = ady[a]; t != nullptr; t = t->sig)
            if (t->destino == b) return t->peso;
        return -1.0f;
    }

    // Arista no dirigida. Rechaza lazos, repetidas, pesos <= 0 e indices invalidos
    bool AgregarArista(int a, int b, float peso) {
        if (!_valido(a) || !_valido(b) || a == b || peso <= 0) return false;
        if (ExisteArista(a, b)) return false;
        _enlazar(a, b, peso);
        _enlazar(b, a, peso);
        numAristas++;
        return true;
    }

    int Grado(int v) {
        if (!_valido(v)) return 0;
        int g = 0;
        for (Arista* t = ady[v]; t != nullptr; t = t->sig) g++;
        return g;
    }

    int IndiceDe(T dato) {
        for (int i = 0; i < n; i++)
            if (datos[i] == dato) return i;
        return -1;
    }

    
    T* Datos(int& cant) {
        cant = n;
        if (n == 0) return nullptr;
        T* copia = new T[n];
        for (int i = 0; i < n; i++) copia[i] = datos[i];
        return copia;
    }

    
    template <typename F>
    void ParaCadaVecino(int v, F f) {
        if (!_valido(v)) return;
        for (Arista* t = ady[v]; t != nullptr; t = t->sig) f(t->destino, t->peso);
    }

    
    template <typename F>
    int BFS(int inicio, F visitar) {
        if (!_valido(inicio)) return 0;
        bool* vis = new bool[n];
        int* niv = new int[n];
        for (int i = 0; i < n; i++) { vis[i] = false; niv[i] = 0; }
        Cola<int> cola;
        cola.Agregar(inicio);
        vis[inicio] = true;
        int cont = 0;
        while (!cola.EsVacia()) {
            int v = cola.Sacar();
            visitar(v, niv[v]);
            cont++;
            for (Arista* a = ady[v]; a != nullptr; a = a->sig) {
                if (!vis[a->destino]) {
                    vis[a->destino] = true;
                    niv[a->destino] = niv[v] + 1;
                    cola.Agregar(a->destino);
                }
            }
        }
        delete[] vis;
        delete[] niv;
        return cont;
    }

    
    template <typename F>
    int DFS(int inicio, F visitar) {
        if (!_valido(inicio)) return 0;
        bool* vis = new bool[n];
        for (int i = 0; i < n; i++) vis[i] = false;
        int cont = 0;
        _dfs(inicio, vis, 0, cont, visitar);
        delete[] vis;
        return cont;
    }

    int ComponentesConexas() {
        if (n == 0) return 0;
        bool* vis = new bool[n];
        for (int i = 0; i < n; i++) vis[i] = false;
        int comp = 0;
        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                comp++;
                _marcar(i, vis);
            }
        }
        delete[] vis;
        return comp;
    }

    bool EsConexo() { return n > 0 && ComponentesConexas() == 1; }

    
    float Dijkstra(int origen, int destino, int* camino, int& largo) {
        largo = 0;
        if (!_valido(origen) || !_valido(destino)) return -1.0f;
        const float INF = 1e30f;
        float* dist = new float[n];
        int* prev = new int[n];
        bool* fijo = new bool[n];
        for (int i = 0; i < n; i++) { dist[i] = INF; prev[i] = -1; fijo[i] = false; }
        dist[origen] = 0;
        for (int it = 0; it < n; it++) {
            int u = -1;
            float mejor = INF;
            for (int i = 0; i < n; i++)
                if (!fijo[i] && dist[i] < mejor) { mejor = dist[i]; u = i; }
            if (u == -1) break;
            fijo[u] = true;
            if (u == destino) break;
            for (Arista* a = ady[u]; a != nullptr; a = a->sig) {
                if (!fijo[a->destino] && dist[u] + a->peso < dist[a->destino]) {
                    dist[a->destino] = dist[u] + a->peso;
                    prev[a->destino] = u;
                }
            }
        }
        float total = dist[destino];
        if (total >= INF) {
            delete[] dist; delete[] prev; delete[] fijo;
            return -1.0f;
        }
        int cant = 0;
        for (int v = destino; v != -1; v = prev[v]) camino[cant++] = v;
        for (int i = 0; i < cant / 2; i++) {
            int tmp = camino[i];
            camino[i] = camino[cant - 1 - i];
            camino[cant - 1 - i] = tmp;
        }
        largo = cant;
        delete[] dist; delete[] prev; delete[] fijo;
        return total;
    }

    
    float ArbolExpansionMinima(int inicio, int* ea, int* eb, float* ew, int& cnt) {
        cnt = 0;
        if (!_valido(inicio)) return 0.0f;
        const float INF = 1e30f;
        bool* dentro = new bool[n];
        float* costo = new float[n];
        int* padre = new int[n];
        for (int i = 0; i < n; i++) { dentro[i] = false; costo[i] = INF; padre[i] = -1; }
        costo[inicio] = 0;
        float total = 0;
        for (int it = 0; it < n; it++) {
            int u = -1;
            float mejor = INF;
            for (int i = 0; i < n; i++)
                if (!dentro[i] && costo[i] < mejor) { mejor = costo[i]; u = i; }
            if (u == -1) break;
            dentro[u] = true;
            if (padre[u] != -1) {
                ea[cnt] = padre[u];
                eb[cnt] = u;
                ew[cnt] = costo[u];
                cnt++;
                total += costo[u];
            }
            for (Arista* a = ady[u]; a != nullptr; a = a->sig) {
                if (!dentro[a->destino] && a->peso < costo[a->destino]) {
                    costo[a->destino] = a->peso;
                    padre[a->destino] = u;
                }
            }
        }
        delete[] dentro; delete[] costo; delete[] padre;
        return total;
    }
};
