#pragma once
#include <sstream>
#include <iostream>
#include <vector>
#include <string>
#include "Estructuras.h"
using namespace std;


class Ruta {
private:
	string nombre;
	float distancia;
	int tiempo;
public:
	Ruta() : distancia(0.0f), tiempo(0) {}
	Ruta(string n, float d, int t) : nombre(n), distancia(d), tiempo(t) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [NOMBRE] " << nombre << " | [DISTANCIA] " << distancia << " | [TIEMPO] " << tiempo << " min.";
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t----------------";
		cout << "\n\t\t\t\t| [NOMBRE] " << nombre;
		cout << "\n\t\t\t\t| [DISTANCIA] " << distancia << " km";
		cout << "\n\t\t\t\t| [TIEMPO] " << tiempo << " min. |";
		cout << "\n\t\t\t\t----------------";
	}
	int eltiempo() const { return tiempo; }
	float ladistancia() const { return distancia; }
	string getNombre() const { return nombre; }

	void GuardarBin(ostream& os) const {
		EscribirString(os, nombre);
		EscribirValor(os, distancia);
		EscribirValor(os, tiempo);
	}
};

class Actividad {
private:
	string nombre;
	string fecha;
	float distancia;
	int calorias;
	int tiempo;
public:
	Actividad(string n, string f, float d, int c, int t) :
		nombre(n), fecha(f), distancia(d), calorias(c), tiempo(t) {
	}

	string toString() const {
		ostringstream ss;
		ss << "\n*** | [NOMBRE] " << nombre << " | [FECHA] " << fecha
			<< " | [DISTANCIA] " << distancia << " km | [CALORIAS] "
			<< calorias << " kcal | [TIEMPO] " << tiempo << " min |";
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t| [NOMBRE] " << nombre;
		cout << "\n\t\t\t\t| [FECHA] " << fecha;
		cout << "\n\t\t\t\t| [DISTANCIA] " << distancia << " km";
		cout << "\n\t\t\t\t| [CALORIAS] " << calorias << " kcal";
		cout << "\n\t\t\t\t| [TIEMPO] " << tiempo << " min |";
	}

	float getDistancia() const { return distancia; }
	int getCalorias() const { return calorias; }
	int getTiempo() const { return tiempo; }
	string getNombre() const { return nombre; }

	void GuardarBin(ostream& os) const {
		EscribirString(os, nombre);
		EscribirString(os, fecha);
		EscribirValor(os, distancia);
		EscribirValor(os, calorias);
		EscribirValor(os, tiempo);
	}
};

class Evento {
private:
	string nombre;
	string estado;
	int fecha;
	int hora;
public:
	Evento(string n, int f, int h) : nombre(n), estado("PENDIENTE"), fecha(f), hora(h) {}

	string toString() const {
		ostringstream ss;
		int dia = fecha / 1000000;
		int mes = (fecha / 10000) % 100;
		int anio = fecha % 10000;
		int h = hora / 100;
		int m = hora % 100;
		ss << "-> | [NOMBRE] " << nombre << ", [FECHA] " << dia << "/" << mes << "/" << anio
			<< ", [HORA] " << (h < 10 ? "0" : "") << h << ":" << (m < 10 ? "0" : "") << m
			<< ", [ESTADO] " << estado << " |";
		return ss.str();
	}
	void Mostrar() const {
		int dia = fecha / 1000000;
		int mes = (fecha / 10000) % 100;
		int anio = fecha % 10000;
		int h = hora / 100;
		int m = hora % 100;
		cout << "\t\t\t\t| [NOMBRE] " << nombre;
		cout << "\n\t\t\t\t| [FECHA] " << dia << "/" << mes << "/" << anio;
		cout << "\n\t\t\t\t| [HORA] " << (h < 10 ? "0" : "") << h << ":" << (m < 10 ? "0" : "") << m;
		cout << "\n\t\t\t\t| [ESTADO] " << estado << endl;
	}

	int obtener_Fecha() const { return fecha; }
	string getEstado() const { return estado; }
	string getNombre() const { return nombre; }
};


class Meta {
private:
	string nombre;
	float kmObjetivo;
public:
	Meta(string n, float km) : nombre(n), kmObjetivo(km) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [META] " << nombre << " | [OBJETIVO] " << kmObjetivo << " km";
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t----------------";
		cout << "\n\t\t\t\t| [META] " << nombre;
		cout << "\n\t\t\t\t| [OBJETIVO] " << kmObjetivo << " km";
		cout << "\n\t\t\t\t----------------";
	}

	string getNombre() const { return nombre; }
	float getKmObjetivo() const { return kmObjetivo; }


	float Progreso(float kmActual) const {
		if (kmObjetivo <= 0) return 0;
		float p = kmActual / kmObjetivo * 100;
		if (p > 100) p = 100;
		return p;
	}
	bool Cumplida(float kmActual) const { return kmActual >= kmObjetivo; }


	void MostrarConProgreso(float kmActual) const {
		float p = Progreso(kmActual);
		int bloques = static_cast<int>(p / 10);
		cout << "\t\t\t\t----------------";
		cout << "\n\t\t\t\t| [META] " << nombre;
		cout << "\n\t\t\t\t| [OBJETIVO] " << kmObjetivo << " km";
		cout << "\n\t\t\t\t| [PROGRESO] [";
		for (int i = 0; i < 10; i++) {
			if (i < bloques) cout << "#";
			else cout << "-";
		}
		cout << "] " << static_cast<int>(p) << "%";
		if (Cumplida(kmActual)) cout << "  META CUMPLIDA!";
		cout << "\n\t\t\t\t----------------";
	}

	void GuardarBin(ostream& os) const {
		EscribirString(os, nombre);
		EscribirValor(os, kmObjetivo);
	}
};

class Logro {
private:
	string nombre;
	string fecha;
public:
	Logro(string n, string f) : nombre(n), fecha(f) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [LOGRO] " << nombre << " | [FECHA] " << fecha;
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t| [LOGRO] " << nombre << " | [FECHA] " << fecha;
	}
	string getNombre() const { return nombre; }
	string getFecha() const { return fecha; }

	void GuardarBin(ostream& os) const {
		EscribirString(os, nombre);
		EscribirString(os, fecha);
	}
};


class Dispositivo {
private:
	string nombre;
	string modelo;
public:
	Dispositivo(string n, string m) : nombre(n), modelo(m) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [DISPOSITIVO] " << nombre << " | [MODELO] " << modelo;
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t| [DISPOSITIVO] " << nombre << " | [MODELO] " << modelo;
	}
	string getNombre() const { return nombre; }
	string getModelo() const { return modelo; }

	void GuardarBin(ostream& os) const {
		EscribirString(os, nombre);
		EscribirString(os, modelo);
	}
};


class Amigo {
private:
	string nombre;
	float kmTotal;
public:
	Amigo(string n, float km) : nombre(n), kmTotal(km) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [AMIGO] " << nombre << " | [KM TOTALES] " << kmTotal << " km";
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t| [AMIGO] " << nombre << " | [KM TOTALES] " << kmTotal << " km";
	}
	string getNombre() const { return nombre; }
	float getKmTotal() const { return kmTotal; }

	void GuardarBin(ostream& os) const {
		EscribirString(os, nombre);
		EscribirValor(os, kmTotal);
	}
};


class PlanEntrenamiento {
private:
	string nombre;
	int diasPorSemana;
public:
	PlanEntrenamiento(string n, int d) : nombre(n), diasPorSemana(d) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [PLAN] " << nombre << " | [DIAS POR SEMANA] " << diasPorSemana;
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t| [PLAN] " << nombre << " | [DIAS POR SEMANA] " << diasPorSemana;
	}
	string getNombre() const { return nombre; }
	int getDiasPorSemana() const { return diasPorSemana; }

	void GuardarBin(ostream& os) const {
		EscribirString(os, nombre);
		EscribirValor(os, diasPorSemana);
	}
};


class RegistroSalud {
private:
	string fecha;
	float pesoKg;
	int pulsoReposo;
public:
	RegistroSalud(string f, float p, int pr) : fecha(f), pesoKg(p), pulsoReposo(pr) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [FECHA] " << fecha << " | [PESO] " << pesoKg << " kg | [PULSO] " << pulsoReposo << " ppm";
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t| [FECHA] " << fecha << " | [PESO] " << pesoKg << " kg | [PULSO] " << pulsoReposo << " ppm";
	}
	string getFecha() const { return fecha; }
	float getPeso() const { return pesoKg; }
	int getPulsoReposo() const { return pulsoReposo; }

	void GuardarBin(ostream& os) const {
		EscribirString(os, fecha);
		EscribirValor(os, pesoKg);
		EscribirValor(os, pulsoReposo);
	}
};


class Zapatilla {
private:
	string modelo;
	float kmUsados;
public:
	Zapatilla(string m, float km) : modelo(m), kmUsados(km) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [ZAPATILLA] " << modelo << " | [KM USADOS] " << kmUsados << " km";
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t| [ZAPATILLA] " << modelo << " | [KM USADOS] " << kmUsados << " km";
	}
	string getModelo() const { return modelo; }
	float getKmUsados() const { return kmUsados; }

	void GuardarBin(ostream& os) const {
		EscribirString(os, modelo);
		EscribirValor(os, kmUsados);
	}
};


class Sueno {
private:
	string fecha;
	float horas;
public:
	Sueno(string f, float h) : fecha(f), horas(h) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [FECHA] " << fecha << " | [HORAS DE SUENO] " << horas << " h";
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t| [FECHA] " << fecha << " | [HORAS DE SUENO] " << horas << " h";
	}
	string getFecha() const { return fecha; }
	float getHoras() const { return horas; }

	void GuardarBin(ostream& os) const {
		EscribirString(os, fecha);
		EscribirValor(os, horas);
	}
};


class Hidratacion {
private:
	string fecha;
	float litros;
public:
	Hidratacion(string f, float l) : fecha(f), litros(l) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [FECHA] " << fecha << " | [AGUA] " << litros << " L";
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t| [FECHA] " << fecha << " | [AGUA] " << litros << " L";
	}
	string getFecha() const { return fecha; }
	float getLitros() const { return litros; }

	void GuardarBin(ostream& os) const {
		EscribirString(os, fecha);
		EscribirValor(os, litros);
	}
};


class RecordPersonal {
private:
	string prueba;
	int tiempoMin;
public:
	RecordPersonal(string p, int t) : prueba(p), tiempoMin(t) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [PRUEBA] " << prueba << " | [MEJOR TIEMPO] " << tiempoMin << " min";
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t| [PRUEBA] " << prueba << " | [MEJOR TIEMPO] " << tiempoMin << " min";
	}
	string getPrueba() const { return prueba; }
	int getTiempoMin() const { return tiempoMin; }

	void GuardarBin(ostream& os) const {
		EscribirString(os, prueba);
		EscribirValor(os, tiempoMin);
	}
};


class Comida {
private:
	string nombre;
	int calorias;
public:
	Comida(string n, int c) : nombre(n), calorias(c) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [COMIDA] " << nombre << " | [CALORIAS] " << calorias << " kcal";
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t| [COMIDA] " << nombre << " | [CALORIAS] " << calorias << " kcal";
	}
	string getNombre() const { return nombre; }
	int getCalorias() const { return calorias; }

	void GuardarBin(ostream& os) const {
		EscribirString(os, nombre);
		EscribirValor(os, calorias);
	}
};

// ----------------------------------------------------------------------- [TB2]

class Telemetria {
private:
	int ritmoCardiaco;
	int cadencia;
	int elevacionGPS;
	float velocidadInst;
	float tiempoResp;
public:
	Telemetria(int rc, int c, int eg, float vi, float tr) : ritmoCardiaco(rc), cadencia(c), elevacionGPS(eg), velocidadInst(vi), tiempoResp(tr) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [RITMO CARDIACO] " << ritmoCardiaco << " bpm | [CADENCIA] " << cadencia << " ppm | [ELEVACION GPS] " << elevacionGPS << " m.s.n.m. | [VELOCIDAD INST.] " << velocidadInst << " km/h | [TIEMPO RESP.] " << tiempoResp << " ms";
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t\t\t\t\t\t\t\t         \n";
		cout << "\t\t\t\t\t\t\t\t\t\t\t[RITMO CARDIACO] " << ritmoCardiaco << " bpm\n";
		cout << "\t\t\t\t\t\t\t\t\t\t\t[CADENCIA] " << cadencia << " ppm\n";
		cout << "\t\t\t\t\t\t\t\t\t\t\t[ELEVACION GPS] " << elevacionGPS << " m.s.n.m.\n";
		cout << "\t\t\t\t\t\t\t\t\t\t\t[VELOCIDAD INST.] " << velocidadInst << " km/h\n";
		cout << "\t\t\t\t\t\t\t\t\t\t\t[TIEMPO RESP.] " << tiempoResp << " ms\n";
		cout << "\t\t\t\t\t\t\t\t\t\t\t         \n";
	}
	int getRitmoCardiaco() const { return ritmoCardiaco; }
	int getCadencia() const { return cadencia; }
	int getElevacionGPS() const { return elevacionGPS; }
	float getVelocidadInst() const { return velocidadInst; }
	float getTiempoResp() const { return tiempoResp; }

	void GuardarBin(ostream& os) const {
		EscribirValor(os, ritmoCardiaco);
		EscribirValor(os, cadencia);
		EscribirValor(os, elevacionGPS);
		EscribirValor(os, velocidadInst);
		EscribirValor(os, tiempoResp);
	}
};

// ----------------------------------------------------------------------- [TB2]
class SesionEntrenamiento {
private:
	int codigo;
	int esfuerzo;
	float calorias;
	int FE;
public:
	SesionEntrenamiento(int c, int e, float cal, int fe) : codigo(c), esfuerzo(e), calorias(cal), FE(fe) {}
	void mostrarPorEsfuerzo() {
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t          ";
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t| [CODIGO]: # " << codigo;
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t| [TSS]: " << esfuerzo;
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t| [FE]: " << FE;
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t          ";
	}
	void mostrarPorCalorias() {
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t          ";
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t| [CODIGO]: # " << codigo;
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t| [CALORIAS]: " << calorias;
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t| [FE]: " << FE;
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t          ";
	}
	void mostrar() {
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t          ";
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t| [CODIGO]: # " << codigo;
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t| [TSS]: " << esfuerzo;
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t| [CALORIAS]: " << calorias;
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t| [FE]: " << FE;
		cout << "\n\t\t\t\t\t\t\t\t\t\t\t          ";
	}
	float getCalorias() const { return calorias; }
	int getEsfuerzo() { return esfuerzo; }
};

template<typename T>
void imprimir(T e) {
	e->mostrar();
}

// ----------------------------------------------------------------------- [TB2 - HITO 2]
#include <cmath>

class PuntoGPS {
private:
	string nombre;
	float latitud;
	float longitud;
	int elevacion;
public:
	PuntoGPS(string n, float lat, float lon, int elev) : nombre(n), latitud(lat), longitud(lon), elevacion(elev) {}

	string toString() const {
		ostringstream ss;
		ss << "*** | [PUNTO] " << nombre << " | [LAT] " << latitud << " | [LON] " << longitud << " | [ELEVACION] " << elevacion << " m.s.n.m.";
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t| [PUNTO] " << nombre << " | [LAT] " << latitud << " | [LON] " << longitud << " | [ELEVACION] " << elevacion << " m.s.n.m.";
	}
	string getNombre() const { return nombre; }
	float getLatitud() const { return latitud; }
	float getLongitud() const { return longitud; }
	int getElevacion() const { return elevacion; }

	// Distancia aproximada en km entre dos puntos (1 grado de latitud = 111 km)
	float distanciaKm(const PuntoGPS* otro) const {
		float dLat = (otro->latitud - latitud) * 111.0f;
		float dLon = (otro->longitud - longitud) * 108.0f;
		float d = std::sqrt(dLat * dLat + dLon * dLon);
		return (d < 0.1f) ? 0.1f : d;
	}

	void GuardarBin(ostream& os) const {
		EscribirString(os, nombre);
		EscribirValor(os, latitud);
		EscribirValor(os, longitud);
		EscribirValor(os, elevacion);
	}
};


class Usuario {
private:
	string nombre;
	string clave;
	int dni;
	Lista<Ruta*>* lst_rutas;
	ListaCircular<Actividad*>* lst_actividades;
	Cola<Evento*>* c_eventos;
	Lista<Meta*>* lst_metas;
	Lista<Logro*>* lst_logros;
	Lista<Dispositivo*>* lst_dispositivos;
	Lista<Amigo*>* lst_amigos;
	Lista<PlanEntrenamiento*>* lst_planes;
	Lista<RegistroSalud*>* lst_salud;
	Lista<Zapatilla*>* lst_zapatillas;
	Lista<Sueno*>* lst_suenos;
	Lista<Hidratacion*>* lst_hidrataciones;
	Lista<RecordPersonal*>* lst_records;
	Lista<Comida*>* lst_comidas;
	int tiempos[500];
	float distancias[500];
	int tam_t;
	int tam_d;
	HashTable<Telemetria*>* hash_tele;
	ArbolAVL<SesionEntrenamiento*, int>* arbol_entrenamientos_TSS;
	ArbolAVL<SesionEntrenamiento*, float>* arbol_entrenamientos_Cal;
	Grafo<PuntoGPS*>* grafo_gps;

public:
	Usuario(string n, string c, int d) : nombre(n), clave(c), dni(d), tam_t(0), tam_d(0) {
		lst_rutas = new Lista<Ruta*>("rutas");
		lst_actividades = new ListaCircular<Actividad*>("actividades");
		c_eventos = new Cola<Evento*>();
		lst_metas = new Lista<Meta*>("metas");
		lst_logros = new Lista<Logro*>("logros");
		lst_dispositivos = new Lista<Dispositivo*>("dispositivos");
		lst_amigos = new Lista<Amigo*>("amigos");
		lst_planes = new Lista<PlanEntrenamiento*>("planes");
		lst_salud = new Lista<RegistroSalud*>("salud");
		lst_zapatillas = new Lista<Zapatilla*>("zapatillas");
		lst_suenos = new Lista<Sueno*>("suenos");
		lst_hidrataciones = new Lista<Hidratacion*>("hidratacion");
		lst_records = new Lista<RecordPersonal*>("records");
		lst_comidas = new Lista<Comida*>("comidas");
		hash_tele = new HashTable<Telemetria*>(1000);
		arbol_entrenamientos_TSS = new ArbolAVL<SesionEntrenamiento*, int>(imprimir);
		arbol_entrenamientos_Cal = new ArbolAVL<SesionEntrenamiento*, float>(imprimir);
		grafo_gps = new Grafo<PuntoGPS*>(100);
	}
	~Usuario() {
		delete lst_rutas;
		delete lst_actividades;
		delete c_eventos;
		delete lst_metas;
		delete lst_logros;
		delete lst_dispositivos;
		delete lst_amigos;
		delete lst_planes;
		delete lst_salud;
		delete lst_zapatillas;
		delete lst_suenos;
		delete lst_hidrataciones;
		delete lst_records;
		delete lst_comidas;
		delete hash_tele;
		delete arbol_entrenamientos_TSS;
		delete arbol_entrenamientos_Cal;
		delete grafo_gps;
	}
	Usuario(const Usuario&) = delete;
	Usuario& operator=(const Usuario&) = delete;

	string toString() const {
		ostringstream ss;
		ss << "*** | [NOMBRE] " << nombre << ", [CLAVE] " << clave << ", [DNI] " << dni << " |";
		return ss.str();
	}
	void Mostrar() const {
		cout << "\t\t\t\t----------------";
		cout << "\n\t\t\t\t| [NOMBRE] " << nombre;
		cout << "\n\t\t\t\t| [CLAVE] " << clave;
		cout << "\n\t\t\t\t| [DNI] " << dni;
		cout << "\n\t\t\t\t----------------";
	}
	int obtenerDNI() const { return dni; }
	string obtenerCLAVE() const { return clave; }
	string obtenerNOMBRE() const { return nombre; }

	void GuardarBin(ostream& os) const {
		EscribirString(os, nombre);
		EscribirString(os, clave);
		EscribirValor(os, dni);
	}

	Lista<Ruta*>* obtener_Rutas() const { return lst_rutas; }
	ListaCircular<Actividad*>* obtener_Actividades() const { return lst_actividades; }
	Cola<Evento*>* obtener_Eventos() const { return c_eventos; }
	Lista<Meta*>* obtener_Metas() const { return lst_metas; }
	Lista<Logro*>* obtener_Logros() const { return lst_logros; }
	Lista<Dispositivo*>* obtener_Dispositivos() const { return lst_dispositivos; }
	Lista<Amigo*>* obtener_Amigos() const { return lst_amigos; }
	Lista<PlanEntrenamiento*>* obtener_Planes() const { return lst_planes; }
	Lista<RegistroSalud*>* obtener_Salud() const { return lst_salud; }
	Lista<Zapatilla*>* obtener_Zapatillas() const { return lst_zapatillas; }
	Lista<Sueno*>* obtener_Suenos() const { return lst_suenos; }
	Lista<Hidratacion*>* obtener_Hidrataciones() const { return lst_hidrataciones; }
	Lista<RecordPersonal*>* obtener_Records() const { return lst_records; }
	Lista<Comida*>* obtener_Comidas() const { return lst_comidas; }
	HashTable<Telemetria*>* obtener_HashTelemetria() const { return hash_tele; }
	ArbolAVL<SesionEntrenamiento*, int>* obtener_ArbolEntrenamientos_TSS() const { return arbol_entrenamientos_TSS; }
	ArbolAVL<SesionEntrenamiento*, float>* obtener_ArbolEntrenamientos_Cal() const { return arbol_entrenamientos_Cal; }
	Grafo<PuntoGPS*>* obtener_GrafoGPS() const { return grafo_gps; }

	float DistanciaTotalRutas() const {
		float total = 0;
		Nodo<Ruta*>* temp = lst_rutas->Get_Inicio();
		while (temp != nullptr) {
			total += temp->valor->ladistancia();
			temp = temp->siguiente;
		}
		return total;
	}

	void GuardarTiempo(int index) { tiempos[index] = lst_rutas->Get_Inicio()->valor->eltiempo(); tam_t++; }
	void GuardarDistancia(int index) { distancias[index] = lst_rutas->Get_Inicio()->valor->ladistancia(); tam_d++; }
	//---------------------------------------------------------
	void LimpiarHashTable() {
		delete hash_tele;
		hash_tele = nullptr;
		hash_tele = new HashTable<Telemetria*>(1000);
	}
	void LimpiarArbolAVL() {
		delete arbol_entrenamientos_TSS;
		arbol_entrenamientos_TSS = nullptr;
		arbol_entrenamientos_TSS = new ArbolAVL<SesionEntrenamiento*, int>(imprimir);
		delete arbol_entrenamientos_Cal;
		arbol_entrenamientos_Cal = nullptr;
		arbol_entrenamientos_Cal = new ArbolAVL<SesionEntrenamiento*, float>(imprimir);
	}
	void LimpiarGrafoGPS() {
		delete grafo_gps;
		grafo_gps = nullptr;
		grafo_gps = new Grafo<PuntoGPS*>(100);
	}
};



class AnalizadorPatrones {
private:

	template <typename F>
	int RachaRec(Nodo<Actividad*>* nodo, int restantes, int actual, int mejor, F condicion) {
		if (nodo == nullptr || restantes == 0) {
			return (actual > mejor) ? actual : mejor;
		}
		if (condicion(nodo->valor)) {
			actual++;
			if (actual > mejor) mejor = actual;
		}
		else {
			actual = 0;
		}
		return RachaRec(nodo->siguiente, restantes - 1, actual, mejor, condicion);
	}


	float DistanciaRec(Nodo<Actividad*>* nodo, int restantes) {
		if (nodo == nullptr || restantes == 0) return 0.0f;
		return nodo->valor->getDistancia() + DistanciaRec(nodo->siguiente, restantes - 1);
	}


	Actividad* MayorCaloriasRec(Nodo<Actividad*>* nodo, int restantes, Actividad* mejor) {
		if (nodo == nullptr || restantes == 0) return mejor;
		if (mejor == nullptr || nodo->valor->getCalorias() > mejor->getCalorias()) {
			mejor = nodo->valor;
		}
		return MayorCaloriasRec(nodo->siguiente, restantes - 1, mejor);
	}

public:

	int RachaIntensa(ListaCircular<Actividad*>* lista, int caloriasMin) {
		if (lista == nullptr || lista->EsVacia()) return 0;
		return RachaRec(lista->Get_Inicio(), lista->longitud(), 0, 0,
			[caloriasMin](Actividad* a) { return a->getCalorias() >= caloriasMin; });
	}

	float DistanciaTotal(ListaCircular<Actividad*>* lista) {
		if (lista == nullptr || lista->EsVacia()) return 0.0f;
		return DistanciaRec(lista->Get_Inicio(), lista->longitud());
	}

	Actividad* ActividadMasExigente(ListaCircular<Actividad*>* lista) {
		if (lista == nullptr || lista->EsVacia()) return nullptr;
		return MayorCaloriasRec(lista->Get_Inicio(), lista->longitud(), nullptr);
	}

	void MostrarPatrones(ListaCircular<Actividad*>* lista, int caloriasMin) {
		if (lista == nullptr || lista->EsVacia()) {
			cout << "\t\t\t\tNo hay actividades para analizar.\n";
			return;
		}
		cout << "\t\t\t\t - Actividades analizadas       : " << lista->longitud() << "\n";
		cout << "\t\t\t\t - Distancia total (recursivo)  : " << DistanciaTotal(lista) << " km\n";
		cout << "\t\t\t\t - Racha de sesiones intensas   : " << RachaIntensa(lista, caloriasMin)
			<< " seguidas (>= " << caloriasMin << " kcal)\n";
		cout << "\t\t\t\t - Actividad mas exigente:\n";
		MostrarElemento(ActividadMasExigente(lista));
		cout << endl;
	}
};


template <typename T>
class Ordenador {
public:

	static T* ListaAArreglo(Lista<T>* lista, int& n) {
		n = 0; //O(1)
		if (lista == nullptr || lista->EsVacia()) return nullptr; //O(1)

		std::vector<T> temp; //O(1)
		Nodo<T>* nodo = lista->Get_Inicio(); //O(1)
		while (nodo != nullptr) { //O(n)
			temp.push_back(nodo->valor); //O(1)
			nodo = nodo->siguiente; //O(1)
		}
		if (temp.empty()) return nullptr; //O(1)

		n = static_cast<int>(temp.size()); //O(1)
		T* arr = new T[n]; //O(n)
		for (int i = 0; i < n; ++i) arr[i] = temp[i]; //O(n)
		return arr; //O(1)
	}


	template <typename F>
	static int Particionar(T arr[], int bajo, int alto, F antes) { //O(n)
		T pivote = arr[alto]; //O(1)
		int i = bajo - 1; //O(1)
		for (int j = bajo; j <= alto - 1; j++) { //O(n)
			if (antes(arr[j], pivote)) { //O(1)
				i++; //O(1)
				swap(arr[i], arr[j]); //O(1)
			}
		}
		swap(arr[i + 1], arr[alto]); //O(1)
		return i + 1; //O(1)
	}


	template <typename F>
	static void QuickSort(T arr[], int bajo, int alto, F antes) { //O(n^2)
		if (bajo < alto) { //O(1)
			int pi = Particionar(arr, bajo, alto, antes); //O(n)
			QuickSort(arr, bajo, pi - 1, antes); //Recursiva
			QuickSort(arr, pi + 1, alto, antes); //Recursiva
		}
	}
	//  MERGESORT 
	template <typename F>
	static void Mezclar(T arr[], int izq, int medio, int der, F antes) { //O(n)
		int tam = der - izq + 1;
		T* aux = new T[tam];                                   //O(n) espacio auxiliar
		int i = izq, j = medio + 1, k = 0;
		while (i <= medio && j <= der) {                       //O(n)
			if (!antes(arr[j], arr[i])) aux[k++] = arr[i++];
			else aux[k++] = arr[j++];
		}
		while (i <= medio) aux[k++] = arr[i++];
		while (j <= der)   aux[k++] = arr[j++];
		for (int m = 0; m < tam; m++) arr[izq + m] = aux[m];   //O(n)
		delete[] aux;
	}

	template <typename F>
	static void MergeSort(T arr[], int izq, int der, F antes) { //O(n log n) siempre
		if (izq < der) {
			int medio = izq + (der - izq) / 2;
			MergeSort(arr, izq, medio, antes);
			MergeSort(arr, medio + 1, der, antes);
			Mezclar(arr, izq, medio, der, antes);              //O(n)
		}
	}

	//HEAPSORT 
	template <typename F>
	static void Hundir(T arr[], int n, int i, F antes) {       //O(log n)
		int mayor = i, izq = 2 * i + 1, der = 2 * i + 2;
		if (izq < n && antes(arr[mayor], arr[izq])) mayor = izq;
		if (der < n&& antes(arr[mayor], arr[der])) mayor = der;
		if (mayor != i) {
			swap(arr[i], arr[mayor]);
			Hundir(arr, n, mayor, antes);                      //Recursiva
		}
	}

	template <typename F>
	static void HeapSort(T arr[], int n, F antes) {            //O(n log n) siempre
		for (int i = n / 2 - 1; i >= 0; i--) Hundir(arr, n, i, antes);  //O(n) construir heap
		for (int i = n - 1; i > 0; i--) {                      //O(n log n) extraer maximos
			swap(arr[0], arr[i]);
			Hundir(arr, i, 0, antes);
		}
	}

	// Igual que MostrarOrdenado, pero usando MergeSort
	template <typename F>
	static void MostrarOrdenadoMerge(Lista<T>* lista, F antes) { //O(n log n)
		int n = 0;
		T* arr = ListaAArreglo(lista, n);                      //O(n)
		if (arr == nullptr) {
			cout << "\t\t\t\tNo hay elementos para ordenar.\n";
			return;
		}
		MergeSort(arr, 0, n - 1, antes);                       //O(n log n)
		for (int i = 0; i < n; i++) {                          //O(n)
			MostrarElemento(arr[i]);
			cout << endl;
		}
		delete[] arr;
	}

	// Igual que MostrarOrdenado, pero usando HeapSort
	template <typename F>
	static void MostrarOrdenadoHeap(Lista<T>* lista, F antes) { //O(n log n)
		int n = 0;
		T* arr = ListaAArreglo(lista, n);                      //O(n)
		if (arr == nullptr) {
			cout << "\t\t\t\tNo hay elementos para ordenar.\n";
			return;
		}
		HeapSort(arr, n, antes);                               //O(n log n)
		for (int i = 0; i < n; i++) {                          //O(n)
			MostrarElemento(arr[i]);
			cout << endl;
		}
		delete[] arr;
	}


	template <typename F>
	static void MostrarOrdenado(Lista<T>* lista, F antes) { //O(n^2)
		int n = 0; //O(1)
		T* arr = ListaAArreglo(lista, n); //O(n)
		if (arr == nullptr) { //O(1)
			cout << "\t\t\t\tNo hay elementos para ordenar.\n"; //O(1)
			return; //O(1)
		}
		QuickSort(arr, 0, n - 1, antes); //O(n^2)
		for (int i = 0; i < n; i++) { //O(n)
			MostrarElemento(arr[i]); //O(1)
			cout << endl; //O(1)
		}
		delete[] arr; //O(n)
	}
};

