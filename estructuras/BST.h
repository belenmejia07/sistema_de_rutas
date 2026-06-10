// estructuras/BST.h
#pragma once
#include <iostream>
#include <string>

using namespace std;

// BST ordenado por nombre para índice de lugares
class BST {
private:
    struct Nodo {
        int    id;
        string nombre;
        Nodo*  izquierda;
        Nodo*  derecha;

        Nodo(int id, string nombre)
            : id(id), nombre(nombre),
              izquierda(nullptr), derecha(nullptr) {}
    };

    Nodo* raiz;

    Nodo* insertar(Nodo* nodo, int id, string nombre) {
        if (nodo == nullptr) return new Nodo(id, nombre);
        if (nombre < nodo->nombre)
            nodo->izquierda = insertar(nodo->izquierda, id, nombre);
        else if (nombre > nodo->nombre)
            nodo->derecha = insertar(nodo->derecha, id, nombre);
        return nodo;
    }

    Nodo* buscar(Nodo* nodo, string nombre) const {
        if (nodo == nullptr || nodo->nombre == nombre) return nodo;
        if (nombre < nodo->nombre)
            return buscar(nodo->izquierda, nombre);
        return buscar(nodo->derecha, nombre);
    }

    Nodo* minimo(Nodo* nodo) const {
        while (nodo->izquierda != nullptr)
            nodo = nodo->izquierda;
        return nodo;
    }

    Nodo* eliminar(Nodo* nodo, string nombre) {
        if (nodo == nullptr) return nullptr;
        if (nombre < nodo->nombre)
            nodo->izquierda = eliminar(nodo->izquierda, nombre);
        else if (nombre > nodo->nombre)
            nodo->derecha = eliminar(nodo->derecha, nombre);
        else {
            if (nodo->izquierda == nullptr) {
                Nodo* temp = nodo->derecha;
                delete nodo;
                return temp;
            }
            if (nodo->derecha == nullptr) {
                Nodo* temp = nodo->izquierda;
                delete nodo;
                return temp;
            }
            Nodo* sucesor = minimo(nodo->derecha);
            nodo->id     = sucesor->id;
            nodo->nombre = sucesor->nombre;
            nodo->derecha = eliminar(nodo->derecha, sucesor->nombre);
        }
        return nodo;
    }

    void destruir(Nodo* nodo) {
        if (nodo == nullptr) return;
        destruir(nodo->izquierda);
        destruir(nodo->derecha);
        delete nodo;
    }

public:
    BST() : raiz(nullptr) {}
    ~BST() { destruir(raiz); }

    // HU6: insertar lugar en índice
    void insertar(int id, string nombre) {
        raiz = insertar(raiz, id, nombre);
    }

    // HU7, HU12: buscar id por nombre — retorna -1 si no existe
    int buscar(string nombre) const {
        Nodo* resultado = buscar(raiz, nombre);
        if (resultado == nullptr) return -1;
        return resultado->id;
    }

    // HU12: verificar existencia
    bool existe(string nombre) const {
        return buscar(nombre) != -1;
    }

    // HU10: eliminar del índice
    void eliminar(string nombre) {
        raiz = eliminar(raiz, nombre);
    }
};
