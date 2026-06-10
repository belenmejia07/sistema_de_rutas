// modelos/Conexion.cpp
#include "Conexion.h"
#include <iostream>

using namespace std;

Conexion::Conexion()
    : idOrigen(0), idDestino(0), distanciaKm(0), costo(0),
      accesibilidad(""), dirigida(false),
      tipoCamino(""), dificultad(""), estado("transitable") {}

Conexion::Conexion(int idOrigen, int idDestino,
                   float distanciaKm, float costo,
                   string accesibilidad, bool dirigida,
                   string tipoCamino, string dificultad,
                   string estado)
    : idOrigen(idOrigen), idDestino(idDestino),
      distanciaKm(distanciaKm), costo(costo),
      accesibilidad(accesibilidad), dirigida(dirigida),
      tipoCamino(tipoCamino), dificultad(dificultad),
      estado(estado) {}

int    Conexion::getIdOrigen()      const { return idOrigen; }
int    Conexion::getIdDestino()     const { return idDestino; }
float  Conexion::getDistanciaKm()   const { return distanciaKm; }
float  Conexion::getCosto()         const { return costo; }
string Conexion::getAccesibilidad() const { return accesibilidad; }
bool   Conexion::getDirigida()      const { return dirigida; }
string Conexion::getTipoCamino()    const { return tipoCamino; }
string Conexion::getDificultad()    const { return dificultad; }
string Conexion::getEstado()        const { return estado; }

void Conexion::setDistanciaKm(float d)     { distanciaKm = d; }
void Conexion::setCosto(float c)           { costo = c; }
void Conexion::setAccesibilidad(string a)  { accesibilidad = a; }
void Conexion::setDirigida(bool d)         { dirigida = d; }
void Conexion::setTipoCamino(string t)     { tipoCamino = t; }
void Conexion::setDificultad(string d)     { dificultad = d; }
void Conexion::setEstado(string e)         { estado = e; }

void Conexion::mostrar() const {
    cout << "  ------------------------------" << endl;
    cout << "  Origen ID:     " << idOrigen                      << endl;
    cout << "  Destino ID:    " << idDestino                     << endl;
    cout << "  Distancia:     " << distanciaKm                   << " km" << endl;
    cout << "  Costo:         $" << costo                        << endl;
    cout << "  Accesibilidad: " << accesibilidad                 << endl;
    cout << "  Dirigida:      " << (dirigida ? "Si" : "No")      << endl;
    cout << "  Tipo camino:   " << tipoCamino                    << endl;
    cout << "  Dificultad:    " << dificultad                    << endl;
    cout << "  Estado:        " << estado                        << endl;
    cout << "  ------------------------------" << endl;
}

void Conexion::mostrarConNombres(string nombreOrigen,
                                  string nombreDestino) const {
    cout << "  ------------------------------" << endl;
    cout << "  Origen:        " << nombreOrigen                  << endl;
    cout << "  Destino:       " << nombreDestino                 << endl;
    cout << "  Distancia:     " << distanciaKm                   << " km" << endl;
    cout << "  Costo:         $" << costo                        << endl;
    cout << "  Accesibilidad: " << accesibilidad                 << endl;
    cout << "  Dirigida:      " << (dirigida ? "Si" : "No")      << endl;
    cout << "  Tipo camino:   " << tipoCamino                    << endl;
    cout << "  Dificultad:    " << dificultad                    << endl;
    cout << "  Estado:        " << estado                        << endl;
    cout << "  ------------------------------" << endl;
}
