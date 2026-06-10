// modelos/Usuario.h
#pragma once
#include <string>
#include "../estructuras/Pila.h"
#include "../estructuras/Lista.h"

using namespace std;

class Usuario {
private:
    int    id;
    string nombre;
    string contrasena;
    int    edad;
    float  peso;
    float  altura;
    string estadoFisico;
    Pila<string>  historial;
    Lista<int>    rutasFavoritas;

public:
    Usuario();
    Usuario(int id, string nombre, string contrasena,
            int edad, float peso, float altura, string estadoFisico);

    int    getId()            const;
    string getNombre()        const;
    string getContrasena()    const;  // necesario para persistencia
    int    getEdad()          const;
    float  getPeso()          const;
    float  getAltura()        const;
    string getEstadoFisico()  const;

    void setNombre(string nombre);
    void setContrasena(string contrasena);
    void setEdad(int edad);
    void setPeso(float peso);
    void setAltura(float altura);
    void setEstadoFisico(string estado);

    bool verificarContrasena(string intento) const;

    void agregarHistorial(string entrada);
    void mostrarHistorial() const;

    void       agregarRutaFavorita(int idRuta);
    Lista<int> getRutasFavoritas() const;

    void mostrar() const;
};
