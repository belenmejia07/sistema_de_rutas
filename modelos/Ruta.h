// modelos/Ruta.h
#pragma once
#include <string>
#include "../estructuras/Lista.h"

using namespace std;

class Ruta {
private:
    int        id;
    string     nombre;
    string     estado;
    float      costoTotal;
    string     tipoCamino;
    string     dificultad;
    string     transabilidad;
    Lista<int> lugares;

public:
    Ruta();
    Ruta(int id, string nombre, string estado,
         string tipoCamino, string dificultad,
         string transabilidad);

    int        getId()             const;
    string     getNombre()         const;
    string     getEstado()         const;
    float      getCostoTotal()     const;
    string     getTipoCamino()     const;
    string     getDificultad()     const;
    string     getTransabilidad()  const;
    Lista<int> getLugares()        const;

    // HU18: actualizar ruta
    void setNombre(string nombre);
    void setEstado(string estado);
    void setCostoTotal(float costo);
    void setTipoCamino(string tipo);
    void setDificultad(string dificultad);
    void setTransabilidad(string transabilidad);

    void agregarLugar(int idLugar);
    void calcularCostoTotal(float costosLugares, float costosConexiones);

    void mostrar() const;
};
