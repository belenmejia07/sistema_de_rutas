// modelos/Usuario.cpp
#include "Usuario.h"
#include <iostream>

using namespace std;

Usuario::Usuario()
    : id(0), nombre(""), contrasena(""),
      edad(0), peso(0), altura(0), estadoFisico("") {}

Usuario::Usuario(int id, string nombre, string contrasena,
                 int edad, float peso, float altura, string estadoFisico)
    : id(id), nombre(nombre), contrasena(contrasena),
      edad(edad), peso(peso), altura(altura), estadoFisico(estadoFisico) {}

int    Usuario::getId()           const { return id; }
string Usuario::getNombre()       const { return nombre; }
string Usuario::getContrasena()   const { return contrasena; }
int    Usuario::getEdad()         const { return edad; }
float  Usuario::getPeso()         const { return peso; }
float  Usuario::getAltura()       const { return altura; }
string Usuario::getEstadoFisico() const { return estadoFisico; }

void Usuario::setNombre(string n)        { nombre = n; }
void Usuario::setContrasena(string c)    { contrasena = c; }
void Usuario::setEdad(int e)             { edad = e; }
void Usuario::setPeso(float p)           { peso = p; }
void Usuario::setAltura(float a)         { altura = a; }
void Usuario::setEstadoFisico(string e)  { estadoFisico = e; }

bool Usuario::verificarContrasena(string intento) const {
    return contrasena == intento;
}

void Usuario::agregarHistorial(string entrada) {
    historial.push(entrada);
}

void Usuario::mostrarHistorial() const {
    historial.mostrar();
}

void Usuario::agregarRutaFavorita(int idRuta) {
    rutasFavoritas.agregar(idRuta);
}

Lista<int> Usuario::getRutasFavoritas() const {
    return rutasFavoritas;
}

void Usuario::mostrar() const {
    cout << "  ------------------------------" << endl;
    cout << "  ID:            " << id            << endl;
    cout << "  Nombre:        " << nombre        << endl;
    cout << "  Edad:          " << edad          << endl;
    cout << "  Peso:          " << peso          << " kg" << endl;
    cout << "  Altura:        " << altura        << " m"  << endl;
    cout << "  Estado fisico: " << estadoFisico  << endl;
    cout << "  ------------------------------" << endl;
}
