// modelos/Ruta.cpp
#include "Ruta.h"
#include <iostream>

using namespace std;

Ruta::Ruta()
    : id(0), nombre(""), estado("activa"),
      costoTotal(0), tipoCamino(""),
      dificultad(""), transabilidad("") {}

Ruta::Ruta(int id, string nombre, string estado,
           string tipoCamino, string dificultad,
           string transabilidad)
    : id(id), nombre(nombre), estado(estado),
      costoTotal(0), tipoCamino(tipoCamino),
      dificultad(dificultad), transabilidad(transabilidad) {}

int        Ruta::getId()            const { return id; }
string     Ruta::getNombre()        const { return nombre; }
string     Ruta::getEstado()        const { return estado; }
float      Ruta::getCostoTotal()    const { return costoTotal; }
string     Ruta::getTipoCamino()    const { return tipoCamino; }
string     Ruta::getDificultad()    const { return dificultad; }
string     Ruta::getTransabilidad() const { return transabilidad; }
Lista<int> Ruta::getLugares()       const { return lugares; }

void Ruta::setNombre(string n)        { nombre = n; }
void Ruta::setEstado(string e)        { estado = e; }
void Ruta::setCostoTotal(float c)     { costoTotal = c; }
void Ruta::setTipoCamino(string t)    { tipoCamino = t; }
void Ruta::setDificultad(string d)    { dificultad = d; }
void Ruta::setTransabilidad(string t) { transabilidad = t; }

void Ruta::agregarLugar(int idLugar) {
    lugares.agregar(idLugar);
}

void Ruta::calcularCostoTotal(float costosLugares,
                               float costosConexiones) {
    costoTotal = costosLugares + costosConexiones;
}

void Ruta::mostrar() const {
    cout << "  ------------------------------" << endl;
    cout << "  ID:            " << id            << endl;
    cout << "  Nombre:        " << nombre        << endl;
    cout << "  Estado:        " << estado        << endl;
    cout << "  Costo total:   $" << costoTotal   << endl;
    cout << "  Tipo camino:   " << tipoCamino    << endl;
    cout << "  Dificultad:    " << dificultad    << endl;
    cout << "  Transitabilidad: " << transabilidad << endl;
    cout << "  Lugares (ids): ";
    for (int i = 0; i < lugares.getTamanio(); i++) {
        cout << lugares.obtener(i);
        if (i < lugares.getTamanio() - 1) cout << " → ";
    }
    cout << endl;
    cout << "  ------------------------------" << endl;
}
