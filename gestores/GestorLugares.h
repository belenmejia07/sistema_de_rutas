// gestores/GestorLugares.h
#pragma once
#include <iostream>
#include "../modelos/Lugar.h"
#include "../estructuras/Lista.h"
#include "../estructuras/BST.h"
#include "../grafo/Grafo.h"

using namespace std;

class GestorLugares {
private:
    Grafo& grafo;
    BST    indiceBST;
    int    contadorId;

public:
    GestorLugares(Grafo& grafo) : grafo(grafo), contadorId(1) {}

    // HU6
    bool registrar(string nombre, string tipo,
                   float altitud, string afluenciaHumana,
                   string afluenciaAnimal, string horario,
                   float costoIngreso, string estado) {
        if (indiceBST.existe(nombre)) {
            cout << "  El lugar '" << nombre << "' ya existe." << endl;
            return false;
        }
        Lugar nuevo(contadorId, nombre, tipo, altitud,
                    afluenciaHumana, afluenciaAnimal,
                    horario, costoIngreso, estado);
        grafo.agregarLugar(nuevo);
        indiceBST.insertar(contadorId, nombre);
        contadorId++;
        cout << "  Lugar '" << nombre << "' registrado." << endl;
        return true;
    }

    // HU7: buscar por nombre (BST)
    void buscarPorNombre(string nombre) const {
        int id = indiceBST.buscar(nombre);
        if (id == -1) {
            cout << "  Lugar '" << nombre << "' no encontrado." << endl;
            return;
        }
        grafo.obtenerLugar(id).mostrar();
    }

    // HU7: buscar por tipo
    Lista<Lugar> buscarPorTipo(string tipo) const {
        Lista<Lugar> resultado;
        Lista<Lugar> todos = grafo.obtenerLugares();
        for (int i = 0; i < todos.getTamanio(); i++) {
            Lugar l = todos.obtener(i);
            if (l.getTipo() == tipo)
                resultado.agregar(l);
        }
        return resultado;
    }

    // HU7: buscar por rango de altitud
    Lista<Lugar> buscarPorAltitud(float min, float max) const {
        Lista<Lugar> resultado;
        Lista<Lugar> todos = grafo.obtenerLugares();
        for (int i = 0; i < todos.getTamanio(); i++) {
            Lugar l = todos.obtener(i);
            if (l.getAltitud() >= min && l.getAltitud() <= max)
                resultado.agregar(l);
        }
        return resultado;
    }

    // HU7: buscar por costo máximo
    Lista<Lugar> buscarPorCosto(float costoMax) const {
        Lista<Lugar> resultado;
        Lista<Lugar> todos = grafo.obtenerLugares();
        for (int i = 0; i < todos.getTamanio(); i++) {
            Lugar l = todos.obtener(i);
            if (l.getCostoIngreso() <= costoMax)
                resultado.agregar(l);
        }
        return resultado;
    }

    void mostrarLista(Lista<Lugar> lista) const {
        if (lista.estaVacia()) {
            cout << "  No se encontraron lugares." << endl;
            return;
        }
        for (int i = 0; i < lista.getTamanio(); i++)
            lista.obtener(i).mostrar();
    }

    // HU10
    bool eliminar(string nombre) {
        int id = indiceBST.buscar(nombre);
        if (id == -1) {
            cout << "  Lugar '" << nombre << "' no encontrado." << endl;
            return false;
        }
        grafo.eliminarLugar(id);
        indiceBST.eliminar(nombre);
        cout << "  Lugar '" << nombre << "' eliminado." << endl;
        return true;
    }

    // HU12
    bool existe(string nombre) const {
        return indiceBST.existe(nombre);
    }

    int obtenerIdPorNombre(string nombre) const {
        return indiceBST.buscar(nombre);
    }

    // HU19
    bool actualizar(string nombre) {
        int id = indiceBST.buscar(nombre);
        if (id == -1) {
            cout << "  Lugar '" << nombre << "' no encontrado." << endl;
            return false;
        }
        Lugar l = grafo.obtenerLugar(id);
        string input;
        cout << "  Deja en blanco para mantener valor actual." << endl;

        cout << "  Nuevo tipo (" << l.getTipo() << "): ";
        getline(cin, input);
        if (!input.empty()) l.setTipo(input);

        cout << "  Nueva altitud (" << l.getAltitud() << "): ";
        getline(cin, input);
        if (!input.empty()) l.setAltitud(stof(input));

        cout << "  Afluencia humana (" << l.getAfluenciaHumana() << "): ";
        getline(cin, input);
        if (!input.empty()) l.setAfluenciaHumana(input);

        cout << "  Afluencia animal (" << l.getAfluenciaAnimal() << "): ";
        getline(cin, input);
        if (!input.empty()) l.setAfluenciaAnimal(input);

        cout << "  Horario (" << l.getHorario() << "): ";
        getline(cin, input);
        if (!input.empty()) l.setHorario(input);

        cout << "  Costo ingreso (" << l.getCostoIngreso() << "): ";
        getline(cin, input);
        if (!input.empty()) l.setCostoIngreso(stof(input));

        cout << "  Estado (" << l.getEstado() << "): ";
        getline(cin, input);
        if (!input.empty()) l.setEstado(input);

        grafo.actualizarLugar(id, l);
        cout << "  Lugar actualizado correctamente." << endl;
        return true;
    }

    void mostrarTodos() const {
        Lista<Lugar> todos = grafo.obtenerLugares();
        if (todos.estaVacia()) {
            cout << "  No hay lugares registrados." << endl;
            return;
        }
        for (int i = 0; i < todos.getTamanio(); i++)
            todos.obtener(i).mostrar();
    }

    void setContadorId(int id) { contadorId = id; }

    // reconstruir BST desde lugares ya cargados en el grafo
    // llamar despues de cargarTodo() en Menu::iniciar()
    void reconstruirIndice() {
        Lista<Lugar> todos = grafo.obtenerLugares();
        for (int i = 0; i < todos.getTamanio(); i++) {
            Lugar l = todos.obtener(i);
            indiceBST.insertar(l.getId(), l.getNombre());
        }
    }
};
