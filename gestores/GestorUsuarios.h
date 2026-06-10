// gestores/GestorUsuarios.h
#pragma once
#include <iostream>
#include "../modelos/Usuario.h"
#include "../estructuras/Lista.h"

using namespace std;

class GestorUsuarios {
private:
    Lista<Usuario> usuarios;
    int            contadorId;

    int buscarPosicion(string nombre) const {
        for (int i = 0; i < usuarios.getTamanio(); i++)
            if (usuarios.obtener(i).getNombre() == nombre)
                return i;
        return -1;
    }

public:
    GestorUsuarios() : contadorId(1) {}

    // HU1: registrar usuario
    bool registrar(string nombre, string contrasena,
                   int edad, float peso,
                   float altura, string estadoFisico) {
        // HU3: verificar nombre único
        if (buscarPosicion(nombre) != -1) {
            cout << "  El usuario '" << nombre << "' ya existe." << endl;
            return false;
        }
        Usuario nuevo(contadorId++, nombre, contrasena,
                      edad, peso, altura, estadoFisico);
        usuarios.agregar(nuevo);
        cout << "  Usuario registrado exitosamente." << endl;
        return true;
    }

    // HU2: iniciar sesión — llena el usuario si es correcto
    bool iniciarSesion(string nombre, string contrasena, Usuario& usuarioOut) {
        int pos = buscarPosicion(nombre);
        if (pos == -1) {
            cout << "  Usuario no encontrado." << endl;
            return false;
        }
        if (!usuarios.obtener(pos).verificarContrasena(contrasena)) {
            cout << "  Contrasena incorrecta." << endl;
            return false;
        }
        usuarioOut = usuarios.obtener(pos);
        cout << "  Bienvenido, " << usuarioOut.getNombre() << "!" << endl;
        return true;
    }

    // HU3: verificar si existe
    bool existe(string nombre) const {
        return buscarPosicion(nombre) != -1;
    }

    // HU17: actualizar datos
    bool actualizar(string nombreActual, string contrasenaActual,
                    string nuevoNombre,  string nuevaContrasena) {
        int pos = buscarPosicion(nombreActual);
        if (pos == -1) {
            cout << "  Usuario no encontrado." << endl;
            return false;
        }
        Usuario u = usuarios.obtener(pos);
        if (!u.verificarContrasena(contrasenaActual)) {
            cout << "  Contraseña incorrecta." << endl;
            return false;
        }
        if (nuevoNombre != nombreActual &&
            buscarPosicion(nuevoNombre) != -1) {
            cout << "  El nombre '" << nuevoNombre
                 << "' ya está en uso." << endl;
            return false;
        }
        u.setNombre(nuevoNombre);
        u.setContrasena(nuevaContrasena);
        usuarios.modificar(pos, u);
        cout << "  Datos actualizados correctamente." << endl;
        return true;
    }

    // HU15: historial
    void agregarHistorial(string nombreUsuario, string entrada) {
        int pos = buscarPosicion(nombreUsuario);
        if (pos == -1) return;
        Usuario u = usuarios.obtener(pos);
        u.agregarHistorial(entrada);
        usuarios.modificar(pos, u);
    }

    void mostrarHistorial(string nombreUsuario) const {
        int pos = buscarPosicion(nombreUsuario);
        if (pos == -1) {
            cout << "  Usuario no encontrado." << endl;
            return;
        }
        cout << "  Historial de "
             << nombreUsuario << ":" << endl;
        usuarios.obtener(pos).mostrarHistorial();
    }

    void mostrarTodos() const {
        if (usuarios.estaVacia()) {
            cout << "  No hay usuarios registrados." << endl;
            return;
        }
        for (int i = 0; i < usuarios.getTamanio(); i++)
            usuarios.obtener(i).mostrar();
    }

    Lista<Usuario>& getLista() { return usuarios; }

    void setContadorId(int id) { contadorId = id; }

    int getCantidad() const { return usuarios.getTamanio(); }

    // devuelve copia del usuario en esa posición
    Usuario obtenerCopia(int pos) const {
        return usuarios.obtener(pos);
    }

    // buscar y devolver usuario por nombre (para login)
    bool obtenerUsuario(string nombre, Usuario& resultado) const {
        int pos = buscarPosicion(nombre);
        if (pos == -1) return false;
        resultado = usuarios.obtener(pos);
        return true;
    }
};
