// gestores/GestorConexiones.h
#pragma once
#include <iostream>
#include "../modelos/Conexion.h"
#include "../grafo/Grafo.h"
#include "../gestores/GestorLugares.h"

using namespace std;

class GestorConexiones {
private:
    Grafo&         grafo;
    GestorLugares& gestorLugares;

public:
    GestorConexiones(Grafo& grafo, GestorLugares& gestorLugares)
        : grafo(grafo), gestorLugares(gestorLugares) {}

    // HU8
    bool crear(string nombreOrigen, string nombreDestino,
               float distanciaKm, float costo,
               string accesibilidad, bool dirigida,
               string tipoCamino, string dificultad,
               string estado) {
        if (!gestorLugares.existe(nombreOrigen)) {
            cout << "  El lugar '" << nombreOrigen << "' no existe." << endl;
            return false;
        }
        if (!gestorLugares.existe(nombreDestino)) {
            cout << "  El lugar '" << nombreDestino << "' no existe." << endl;
            return false;
        }
        int idOrigen  = gestorLugares.obtenerIdPorNombre(nombreOrigen);
        int idDestino = gestorLugares.obtenerIdPorNombre(nombreDestino);

        if (grafo.existeConexion(idOrigen, idDestino)) {
            cout << "  Ya existe una conexion entre esos lugares." << endl;
            return false;
        }
        Conexion nueva(idOrigen, idDestino, distanciaKm, costo,
                       accesibilidad, dirigida,
                       tipoCamino, dificultad, estado);
        grafo.agregarConexion(nueva);
        cout << "  Conexion creada: " << nombreOrigen
             << " -> " << nombreDestino << endl;
        return true;
    }

    // HU9
    bool eliminar(string nombreOrigen, string nombreDestino) {
        if (!gestorLugares.existe(nombreOrigen) ||
            !gestorLugares.existe(nombreDestino)) {
            cout << "  Uno o ambos lugares no existen." << endl;
            return false;
        }
        int idOrigen  = gestorLugares.obtenerIdPorNombre(nombreOrigen);
        int idDestino = gestorLugares.obtenerIdPorNombre(nombreDestino);

        if (!grafo.existeConexion(idOrigen, idDestino)) {
            cout << "  No existe conexion entre esos lugares." << endl;
            return false;
        }
        grafo.eliminarConexion(idOrigen, idDestino);
        cout << "  Conexion eliminada." << endl;
        return true;
    }

    // HU13
    bool existe(string nombreOrigen, string nombreDestino) const {
        if (!gestorLugares.existe(nombreOrigen) ||
            !gestorLugares.existe(nombreDestino))
            return false;
        int idOrigen  = gestorLugares.obtenerIdPorNombre(nombreOrigen);
        int idDestino = gestorLugares.obtenerIdPorNombre(nombreDestino);
        return grafo.existeConexion(idOrigen, idDestino);
    }

    // HU14
    void buscar(string nombreOrigen, string nombreDestino) const {
        if (!existe(nombreOrigen, nombreDestino)) {
            cout << "  No existe conexion entre esos lugares." << endl;
            return;
        }
        int idOrigen  = gestorLugares.obtenerIdPorNombre(nombreOrigen);
        int idDestino = gestorLugares.obtenerIdPorNombre(nombreDestino);
        grafo.obtenerConexion(idOrigen, idDestino).mostrar();
    }

    // HU21
    bool actualizar(string nombreOrigen, string nombreDestino) {
        if (!existe(nombreOrigen, nombreDestino)) {
            cout << "  No existe conexion entre esos lugares." << endl;
            return false;
        }
        int idOrigen  = gestorLugares.obtenerIdPorNombre(nombreOrigen);
        int idDestino = gestorLugares.obtenerIdPorNombre(nombreDestino);
        Conexion c = grafo.obtenerConexion(idOrigen, idDestino);
        string input;
        cout << "  Deja en blanco para mantener valor actual." << endl;

        cout << "  Nueva distancia km (" << c.getDistanciaKm() << "): ";
        getline(cin, input);
        if (!input.empty()) c.setDistanciaKm(stof(input));

        cout << "  Nuevo costo (" << c.getCosto() << "): ";
        getline(cin, input);
        if (!input.empty()) c.setCosto(stof(input));

        cout << "  Accesibilidad (" << c.getAccesibilidad() << "): ";
        getline(cin, input);
        if (!input.empty()) c.setAccesibilidad(input);

        cout << "  Dirigida 1=si 0=no (" << c.getDirigida() << "): ";
        getline(cin, input);
        if (!input.empty()) c.setDirigida(input == "1");

        cout << "  Tipo camino (" << c.getTipoCamino() << "): ";
        getline(cin, input);
        if (!input.empty()) c.setTipoCamino(input);

        cout << "  Dificultad (" << c.getDificultad() << "): ";
        getline(cin, input);
        if (!input.empty()) c.setDificultad(input);

        cout << "  Estado (" << c.getEstado() << "): ";
        getline(cin, input);
        if (!input.empty()) c.setEstado(input);

        grafo.actualizarConexion(idOrigen, idDestino, c);
        cout << "  Conexion actualizada correctamente." << endl;
        return true;
    }
    // mostrar todas las conexiones con nombres
    void mostrarTodas() const {
        grafo.mostrarTodasConexiones();
    }

    // mostrar conexiones de un lugar especifico
    void mostrarDeUnLugar(string nombreLugar) const {
        if (!gestorLugares.existe(nombreLugar)) {
            cout << "  El lugar '" << nombreLugar << "' no existe." << endl;
            return;
        }
        int id = gestorLugares.obtenerIdPorNombre(nombreLugar);
        grafo.mostrarConexionesLugar(id);
    }
};