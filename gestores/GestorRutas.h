// gestores/GestorRutas.h
#pragma once
#include <iostream>
#include "../modelos/Ruta.h"
#include "../estructuras/Lista.h"
#include "../grafo/Grafo.h"
#include "../gestores/GestorLugares.h"

using namespace std;

class GestorRutas {
private:
    Lista<Ruta>    rutas;
    Grafo&         grafo;
    GestorLugares& gestorLugares;
    int            contadorId;

    int buscarPosicion(string nombre) const {
        for (int i = 0; i < rutas.getTamanio(); i++)
            if (rutas.obtener(i).getNombre() == nombre)
                return i;
        return -1;
    }

public:
    GestorRutas(Grafo& grafo, GestorLugares& gestorLugares)
        : grafo(grafo), gestorLugares(gestorLugares), contadorId(1) {}

    // HU4
    bool crear(string nombre, string estado,
               string tipoCamino, string dificultad,
               string transabilidad,
               string nombreOrigen, string nombreDestino) {
        if (buscarPosicion(nombre) != -1) {
            cout << "  La ruta '" << nombre << "' ya existe." << endl;
            return false;
        }
        if (!gestorLugares.existe(nombreOrigen)) {
            cout << "  Lugar origen no existe." << endl;
            return false;
        }
        if (!gestorLugares.existe(nombreDestino)) {
            cout << "  Lugar destino no existe." << endl;
            return false;
        }
        int idOrigen  = gestorLugares.obtenerIdPorNombre(nombreOrigen);
        int idDestino = gestorLugares.obtenerIdPorNombre(nombreDestino);

        Lista<int> camino = grafo.BFS(idOrigen, idDestino);
        if (camino.estaVacia()) {
            cout << "  No existe camino entre esos lugares." << endl;
            return false;
        }

        float costoTotal = grafo.calcularCosto(camino);
        Ruta nueva(contadorId++, nombre, estado,
                   tipoCamino, dificultad, transabilidad);
        nueva.setCostoTotal(costoTotal);
        for (int i = 0; i < camino.getTamanio(); i++)
            nueva.agregarLugar(camino.obtener(i));

        rutas.agregar(nueva);
        cout << "  Ruta '" << nombre << "' creada exitosamente." << endl;
        grafo.mostrarCamino(camino);
        cout << "  Costo total: $" << costoTotal << endl;
        return true;
    }

    // HU5: buscar por nombre
    void buscarPorNombre(string nombre) const {
        int pos = buscarPosicion(nombre);
        if (pos == -1) {
            cout << "  Ruta '" << nombre << "' no encontrada." << endl;
            return;
        }
        rutas.obtener(pos).mostrar();
    }

    // HU5: buscar por tipo camino
    Lista<Ruta> buscarPorTipoCamino(string tipo) const {
        Lista<Ruta> resultado;
        for (int i = 0; i < rutas.getTamanio(); i++) {
            Ruta r = rutas.obtener(i);
            if (r.getTipoCamino() == tipo)
                resultado.agregar(r);
        }
        return resultado;
    }

    // HU5: buscar por dificultad
    Lista<Ruta> buscarPorDificultad(string dificultad) const {
        Lista<Ruta> resultado;
        for (int i = 0; i < rutas.getTamanio(); i++) {
            Ruta r = rutas.obtener(i);
            if (r.getDificultad() == dificultad)
                resultado.agregar(r);
        }
        return resultado;
    }

    // HU5: buscar por transabilidad
    Lista<Ruta> buscarPorTransabilidad(string trans) const {
        Lista<Ruta> resultado;
        for (int i = 0; i < rutas.getTamanio(); i++) {
            Ruta r = rutas.obtener(i);
            if (r.getTransabilidad() == trans)
                resultado.agregar(r);
        }
        return resultado;
    }

    // HU5: buscar por costo máximo
    Lista<Ruta> buscarPorCosto(float costoMax) const {
        Lista<Ruta> resultado;
        for (int i = 0; i < rutas.getTamanio(); i++) {
            Ruta r = rutas.obtener(i);
            if (r.getCostoTotal() <= costoMax)
                resultado.agregar(r);
        }
        return resultado;
    }

    void mostrarLista(Lista<Ruta> lista) const {
        if (lista.estaVacia()) {
            cout << "  No se encontraron rutas." << endl;
            return;
        }
        for (int i = 0; i < lista.getTamanio(); i++)
            lista.obtener(i).mostrar();
    }

    // HU11
    bool existe(string nombre) const {
        return buscarPosicion(nombre) != -1;
    }

    bool existeCamino(string nombreOrigen, string nombreDestino) const {
        if (!gestorLugares.existe(nombreOrigen) ||
            !gestorLugares.existe(nombreDestino))
            return false;
        int idOrigen  = gestorLugares.obtenerIdPorNombre(nombreOrigen);
        int idDestino = gestorLugares.obtenerIdPorNombre(nombreDestino);
        Lista<int> camino = grafo.BFS(idOrigen, idDestino);
        return !camino.estaVacia();
    }

    // HU18
    bool actualizar(string nombre) {
        int pos = buscarPosicion(nombre);
        if (pos == -1) {
            cout << "  Ruta '" << nombre << "' no encontrada." << endl;
            return false;
        }
        Ruta r = rutas.obtener(pos);
        string input;
        cout << "  Deja en blanco para mantener valor actual." << endl;

        cout << "  Nuevo nombre (" << r.getNombre() << "): ";
        getline(cin, input);
        if (!input.empty()) r.setNombre(input);

        cout << "  Nuevo estado (" << r.getEstado() << "): ";
        getline(cin, input);
        if (!input.empty()) r.setEstado(input);

        cout << "  Tipo camino (" << r.getTipoCamino() << "): ";
        getline(cin, input);
        if (!input.empty()) r.setTipoCamino(input);

        cout << "  Dificultad (" << r.getDificultad() << "): ";
        getline(cin, input);
        if (!input.empty()) r.setDificultad(input);

        cout << "  Transabilidad (" << r.getTransabilidad() << "): ";
        getline(cin, input);
        if (!input.empty()) r.setTransabilidad(input);

        rutas.modificar(pos, r);
        cout << "  Ruta actualizada correctamente." << endl;
        return true;
    }

    // HU20
    bool eliminar(string nombre) {
        int pos = buscarPosicion(nombre);
        if (pos == -1) {
            cout << "  Ruta '" << nombre << "' no encontrada." << endl;
            return false;
        }
        rutas.eliminar(pos);
        cout << "  Ruta '" << nombre << "' eliminada." << endl;
        return true;
    }

    void mostrarTodas() const {
        if (rutas.estaVacia()) {
            cout << "  No hay rutas registradas." << endl;
            return;
        }
        for (int i = 0; i < rutas.getTamanio(); i++)
            rutas.obtener(i).mostrar();
    }

    Lista<Ruta>& getLista() { return rutas; }

    void setContadorId(int id) { contadorId = id; }
};
