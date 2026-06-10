// estructuras/Pila.h
#pragma once
#include <iostream>

using namespace std;

template <typename T>
class Pila {
private:
    struct Nodo {
        T dato;
        Nodo* siguiente;
        Nodo(T dato) : dato(dato), siguiente(nullptr) {}
    };

    Nodo* tope;
    int   tamanio;

public:
    Pila() : tope(nullptr), tamanio(0) {}

    ~Pila() {
        while (!estaVacia()) pop();
    }

    // constructor de copia — copia nodo a nodo en orden
    Pila(const Pila& otra) : tope(nullptr), tamanio(0) {
        if (otra.estaVacia()) return;
        // recolectar datos en arreglo temporal
        T buffer[1024];
        int n = 0;
        Nodo* actual = otra.tope;
        while (actual != nullptr && n < 1024) {
            buffer[n++] = actual->dato;
            actual = actual->siguiente;
        }
        // insertar en orden inverso para mantener el mismo tope
        for (int i = n - 1; i >= 0; i--)
            push(buffer[i]);
    }

    // operador de asignación
    Pila& operator=(const Pila& otra) {
        if (this == &otra) return *this;
        while (!estaVacia()) pop();
        Pila temp(otra);
        Nodo* t = tope; tope = temp.tope; temp.tope = t;
        int s = tamanio; tamanio = temp.tamanio; temp.tamanio = s;
        return *this;
    }

    void push(T dato) {
        Nodo* nuevo = new Nodo(dato);
        nuevo->siguiente = tope;
        tope = nuevo;
        tamanio++;
    }

    T pop() {
        if (estaVacia()) {
            cout << "  Pila vacía." << endl;
            return T();
        }
        Nodo* temp = tope;
        T dato = tope->dato;
        tope = tope->siguiente;
        delete temp;
        tamanio--;
        return dato;
    }

    T peek() const {
        if (estaVacia()) return T();
        return tope->dato;
    }

    // HU15: mostrar historial completo
    void mostrar() const {
        if (estaVacia()) {
            cout << "  Historial vacío." << endl;
            return;
        }
        Nodo* actual = tope;
        int i = 1;
        while (actual != nullptr) {
            cout << "  " << i++ << ". " << actual->dato << endl;
            actual = actual->siguiente;
        }
    }

    bool estaVacia()  const { return tamanio == 0; }
    int  getTamanio() const { return tamanio; }
};
