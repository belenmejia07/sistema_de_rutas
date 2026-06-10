// modelos/Lugar.cpp
#include "Lugar.h"
#include <iostream>

using namespace std;

Lugar::Lugar()
    : id(0), nombre(""), tipo(""),
      altitud(0), afluenciaHumana(""), afluenciaAnimal(""),
      horario(""), costoIngreso(0), estado("activo") {}

Lugar::Lugar(int id, string nombre, string tipo,
             float altitud, string afluenciaHumana,
             string afluenciaAnimal, string horario,
             float costoIngreso, string estado)
    : id(id), nombre(nombre), tipo(tipo),
      altitud(altitud), afluenciaHumana(afluenciaHumana),
      afluenciaAnimal(afluenciaAnimal), horario(horario),
      costoIngreso(costoIngreso), estado(estado) {}

int    Lugar::getId()              const { return id; }
string Lugar::getNombre()          const { return nombre; }
string Lugar::getTipo()            const { return tipo; }
float  Lugar::getAltitud()         const { return altitud; }
string Lugar::getAfluenciaHumana() const { return afluenciaHumana; }
string Lugar::getAfluenciaAnimal() const { return afluenciaAnimal; }
string Lugar::getHorario()         const { return horario; }
float  Lugar::getCostoIngreso()    const { return costoIngreso; }
string Lugar::getEstado()          const { return estado; }

void Lugar::setNombre(string n)          { nombre = n; }
void Lugar::setTipo(string t)            { tipo = t; }
void Lugar::setAltitud(float a)          { altitud = a; }
void Lugar::setAfluenciaHumana(string a) { afluenciaHumana = a; }
void Lugar::setAfluenciaAnimal(string a) { afluenciaAnimal = a; }
void Lugar::setHorario(string h)         { horario = h; }
void Lugar::setCostoIngreso(float c)     { costoIngreso = c; }
void Lugar::setEstado(string e)          { estado = e; }

void Lugar::mostrar() const {
    cout << "  ------------------------------" << endl;
    cout << "  ID:               " << id              << endl;
    cout << "  Nombre:           " << nombre          << endl;
    cout << "  Tipo:             " << tipo            << endl;
    cout << "  Altitud:          " << altitud         << " m"  << endl;
    cout << "  Afluencia humana: " << afluenciaHumana << endl;
    cout << "  Afluencia animal: " << afluenciaAnimal << endl;
    cout << "  Horario:          " << horario         << endl;
    cout << "  Costo ingreso:    $" << costoIngreso   << endl;
    cout << "  Estado:           " << estado          << endl;
    cout << "  ------------------------------" << endl;
}
