// modelos/Conexion.h
#pragma once
#include <string>

using namespace std;

class Conexion {
private:
    int    idOrigen;
    int    idDestino;
    float  distanciaKm;   // distancia real entre los lugares
    float  costo;
    string accesibilidad;
    bool   dirigida;
    string tipoCamino;
    string dificultad;
    string estado;

public:
    Conexion();
    Conexion(int idOrigen, int idDestino,
             float distanciaKm, float costo,
             string accesibilidad, bool dirigida,
             string tipoCamino, string dificultad,
             string estado);

    int    getIdOrigen()      const;
    int    getIdDestino()     const;
    float  getDistanciaKm()   const;
    float  getCosto()         const;
    string getAccesibilidad() const;
    bool   getDirigida()      const;
    string getTipoCamino()    const;
    string getDificultad()    const;
    string getEstado()        const;

    void setDistanciaKm(float distancia);
    void setCosto(float costo);
    void setAccesibilidad(string accesibilidad);
    void setDirigida(bool dirigida);
    void setTipoCamino(string tipoCamino);
    void setDificultad(string dificultad);
    void setEstado(string estado);

    void mostrar() const;
    void mostrarConNombres(string nombreOrigen, string nombreDestino) const;
};
