// modelos/Lugar.h
#pragma once
#include <string>

using namespace std;

class Lugar {
private:
    int    id;
    string nombre;
    string tipo;
    float  altitud;
    string afluenciaHumana;
    string afluenciaAnimal;
    string horario;
    float  costoIngreso;
    string estado;

public:
    Lugar();
    Lugar(int id, string nombre, string tipo,
          float altitud, string afluenciaHumana,
          string afluenciaAnimal, string horario,
          float costoIngreso, string estado);

    int    getId()               const;
    string getNombre()           const;
    string getTipo()             const;
    float  getAltitud()          const;
    string getAfluenciaHumana()  const;
    string getAfluenciaAnimal()  const;
    string getHorario()          const;
    float  getCostoIngreso()     const;
    string getEstado()           const;

    // HU19: actualizar lugar
    void setNombre(string nombre);
    void setTipo(string tipo);
    void setAltitud(float altitud);
    void setAfluenciaHumana(string afluencia);
    void setAfluenciaAnimal(string afluencia);
    void setHorario(string horario);
    void setCostoIngreso(float costo);
    void setEstado(string estado);

    void mostrar() const;
};
