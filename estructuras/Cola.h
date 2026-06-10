// estructuras/Cola.h
#pragma once
#include <iostream>

using namespace std;

template <typename T>
class Cola {
private:
    struct Nodo {
        T dato;
        Nodo* siguiente;
        Nodo(T dato) : dato(dato), siguiente(nullptr) {}
    };

    Nodo* frente;
    Nodo* final;
    int   tamanio;

public:
    Cola() : frente(nullptr), final(nullptr), tamanio(0) {}

    ~Cola() {
        while (!estaVacia()) desencolar();
    }

    void encolar(T dato) {
        Nodo* nuevo = new Nodo(dato);
        if (final == nullptr) {
            frente = final = nuevo;
        } else {
            final->siguiente = nuevo;
            final = nuevo;
        }
        tamanio++;
    }

    T desencolar() {
        if (estaVacia()) {
            cout << "  Cola vacía." << endl;
            return T();
        }
        Nodo* temp = frente;
        T dato = frente->dato;
        frente = frente->siguiente;
        if (frente == nullptr) final = nullptr;
        delete temp;
        tamanio--;
        return dato;
    }

    T verFrente() const {
        if (estaVacia()) return T();
        return frente->dato;
    }

    bool estaVacia()  const { return tamanio == 0; }
    int  getTamanio() const { return tamanio; }
};
