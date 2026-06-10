// estructuras/Lista.h
#pragma once
#include <iostream>

using namespace std;

template <typename T>
class Lista {
private:
    struct Nodo {
        T dato;
        Nodo* siguiente;
        Nodo(T dato) : dato(dato), siguiente(nullptr) {}
    };

    Nodo* cabeza;
    int   tamanio;

public:
    Lista() : cabeza(nullptr), tamanio(0) {}

    ~Lista() {
        Nodo* actual = cabeza;
        while (actual != nullptr) {
            Nodo* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        }
    }

    // constructor de copia
    Lista(const Lista& otra) : cabeza(nullptr), tamanio(0) {
        Nodo* actual = otra.cabeza;
        while (actual != nullptr) {
            agregar(actual->dato);
            actual = actual->siguiente;
        }
    }

    // operador de asignación
    Lista& operator=(const Lista& otra) {
        if (this == &otra) return *this;
        Nodo* actual = cabeza;
        while (actual != nullptr) {
            Nodo* sig = actual->siguiente;
            delete actual;
            actual = sig;
        }
        cabeza = nullptr;
        tamanio = 0;
        Nodo* src = otra.cabeza;
        while (src != nullptr) {
            agregar(src->dato);
            src = src->siguiente;
        }
        return *this;
    }

    void agregar(T dato) {
        Nodo* nuevo = new Nodo(dato);
        if (cabeza == nullptr) {
            cabeza = nuevo;
        } else {
            Nodo* actual = cabeza;
            while (actual->siguiente != nullptr)
                actual = actual->siguiente;
            actual->siguiente = nuevo;
        }
        tamanio++;
    }

    bool eliminar(int posicion) {
        if (posicion < 0 || posicion >= tamanio) return false;
        if (posicion == 0) {
            Nodo* temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
            tamanio--;
            return true;
        }
        Nodo* actual = cabeza;
        for (int i = 0; i < posicion - 1; i++)
            actual = actual->siguiente;
        Nodo* temp = actual->siguiente;
        actual->siguiente = temp->siguiente;
        delete temp;
        tamanio--;
        return true;
    }

    T obtener(int posicion) const {
        Nodo* actual = cabeza;
        for (int i = 0; i < posicion; i++)
            actual = actual->siguiente;
        return actual->dato;
    }

    bool modificar(int posicion, T nuevoDato) {
        if (posicion < 0 || posicion >= tamanio) return false;
        Nodo* actual = cabeza;
        for (int i = 0; i < posicion; i++)
            actual = actual->siguiente;
        actual->dato = nuevoDato;
        return true;
    }

    bool estaVacia()  const { return tamanio == 0; }
    int  getTamanio() const { return tamanio; }
};
