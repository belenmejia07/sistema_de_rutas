// grafo/Grafo.h
#pragma once
#include <iostream>
#include "../estructuras/Lista.h"
#include "../estructuras/Cola.h"
#include "../modelos/Lugar.h"
#include "../modelos/Conexion.h"

using namespace std;

class Grafo {
private:
    struct NodoAdyacencia {
        int      idDestino;
        Conexion conexion;
        NodoAdyacencia(int idDestino, Conexion conexion)
            : idDestino(idDestino), conexion(conexion) {}
    };

    struct NodoGrafo {
        Lugar                 lugar;
        Lista<NodoAdyacencia> adyacentes;
        NodoGrafo(Lugar lugar) : lugar(lugar) {}
    };

    Lista<NodoGrafo> nodos;
    int              cantidadNodos;

    int buscarPosicion(int id) const {
        for (int i = 0; i < nodos.getTamanio(); i++)
            if (nodos.obtener(i).lugar.getId() == id)
                return i;
        return -1;
    }

public:
    Grafo() : cantidadNodos(0) {}

    // ─── LUGARES ──────────────────────────────────────

    // HU6
    bool agregarLugar(Lugar lugar) {
        if (buscarPosicion(lugar.getId()) != -1) {
            cout << "  El lugar ya existe en el grafo." << endl;
            return false;
        }
        nodos.agregar(NodoGrafo(lugar));
        cantidadNodos++;
        return true;
    }

    // HU10
    bool eliminarLugar(int id) {
        int pos = buscarPosicion(id);
        if (pos == -1) return false;

        // eliminar aristas que apunten a este nodo
        for (int i = 0; i < nodos.getTamanio(); i++) {
            NodoGrafo ng = nodos.obtener(i);
            for (int j = 0; j < ng.adyacentes.getTamanio(); j++) {
                if (ng.adyacentes.obtener(j).idDestino == id) {
                    ng.adyacentes.eliminar(j);
                    nodos.modificar(i, ng);
                    break;
                }
            }
        }
        nodos.eliminar(pos);
        cantidadNodos--;
        return true;
    }

    // HU12
    bool existeLugar(int id) const {
        return buscarPosicion(id) != -1;
    }

    // HU19
    bool actualizarLugar(int id, Lugar lugarActualizado) {
        int pos = buscarPosicion(id);
        if (pos == -1) return false;
        NodoGrafo ng = nodos.obtener(pos);
        ng.lugar = lugarActualizado;
        nodos.modificar(pos, ng);
        return true;
    }

    // HU7
    Lugar obtenerLugar(int id) const {
        int pos = buscarPosicion(id);
        return nodos.obtener(pos).lugar;
    }

    Lista<Lugar> obtenerLugares() const {
        Lista<Lugar> resultado;
        for (int i = 0; i < nodos.getTamanio(); i++)
            resultado.agregar(nodos.obtener(i).lugar);
        return resultado;
    }

    // ─── CONEXIONES ───────────────────────────────────

    // HU8
    bool agregarConexion(Conexion conexion) {
        int posOrigen  = buscarPosicion(conexion.getIdOrigen());
        int posDestino = buscarPosicion(conexion.getIdDestino());

        if (posOrigen == -1 || posDestino == -1) {
            cout << "  Uno o ambos lugares no existen." << endl;
            return false;
        }

        NodoGrafo ngOrigen = nodos.obtener(posOrigen);
        ngOrigen.adyacentes.agregar(
            NodoAdyacencia(conexion.getIdDestino(), conexion)
        );
        nodos.modificar(posOrigen, ngOrigen);

        // si no es dirigida, agregar en ambos sentidos
        if (!conexion.getDirigida()) {
            NodoGrafo ngDestino = nodos.obtener(posDestino);
            ngDestino.adyacentes.agregar(
                NodoAdyacencia(conexion.getIdOrigen(), conexion)
            );
            nodos.modificar(posDestino, ngDestino);
        }
        return true;
    }

    // HU9
    bool eliminarConexion(int idOrigen, int idDestino) {
        int posOrigen = buscarPosicion(idOrigen);
        if (posOrigen == -1) return false;

        NodoGrafo ng = nodos.obtener(posOrigen);
        for (int i = 0; i < ng.adyacentes.getTamanio(); i++) {
            if (ng.adyacentes.obtener(i).idDestino == idDestino) {
                ng.adyacentes.eliminar(i);
                nodos.modificar(posOrigen, ng);
                return true;
            }
        }
        return false;
    }

    // HU13
    bool existeConexion(int idOrigen, int idDestino) const {
        int pos = buscarPosicion(idOrigen);
        if (pos == -1) return false;
        Lista<NodoAdyacencia> adyacentes = nodos.obtener(pos).adyacentes;
        for (int i = 0; i < adyacentes.getTamanio(); i++)
            if (adyacentes.obtener(i).idDestino == idDestino)
                return true;
        return false;
    }

    // HU14
    Conexion obtenerConexion(int idOrigen, int idDestino) const {
        int pos = buscarPosicion(idOrigen);
        Lista<NodoAdyacencia> adyacentes = nodos.obtener(pos).adyacentes;
        for (int i = 0; i < adyacentes.getTamanio(); i++)
            if (adyacentes.obtener(i).idDestino == idDestino)
                return adyacentes.obtener(i).conexion;
        return Conexion();
    }

    // HU21
    bool actualizarConexion(int idOrigen, int idDestino, Conexion nueva) {
        int pos = buscarPosicion(idOrigen);
        if (pos == -1) return false;
        NodoGrafo ng = nodos.obtener(pos);
        for (int i = 0; i < ng.adyacentes.getTamanio(); i++) {
            if (ng.adyacentes.obtener(i).idDestino == idDestino) {
                ng.adyacentes.modificar(i, NodoAdyacencia(idDestino, nueva));
                nodos.modificar(pos, ng);
                return true;
            }
        }
        return false;
    }

    // ─── ALGORITMOS ───────────────────────────────────

    // HU4, HU5: BFS con Cola — retorna camino como lista de ids
    Lista<int> BFS(int idOrigen, int idDestino) const {
        Lista<int> camino;

        if (!existeLugar(idOrigen) || !existeLugar(idDestino)) {
            cout << "  Uno o ambos lugares no existen." << endl;
            return camino;
        }
        if (idOrigen == idDestino) {
            camino.agregar(idOrigen);
            return camino;
        }

        Lista<int> visitados;
        Lista<int> nodosPadre;
        Lista<int> padres;

        Cola<int> cola;
        cola.encolar(idOrigen);
        visitados.agregar(idOrigen);
        nodosPadre.agregar(idOrigen);
        padres.agregar(-1);

        bool encontrado = false;

        while (!cola.estaVacia() && !encontrado) {
            int actual    = cola.desencolar();
            int posActual = buscarPosicion(actual);

            Lista<NodoAdyacencia> adyacentes =
                nodos.obtener(posActual).adyacentes;

            for (int i = 0; i < adyacentes.getTamanio(); i++) {
                int vecino = adyacentes.obtener(i).idDestino;

                bool yaVisitado = false;
                for (int j = 0; j < visitados.getTamanio(); j++) {
                    if (visitados.obtener(j) == vecino) {
                        yaVisitado = true;
                        break;
                    }
                }
                if (yaVisitado) continue;

                visitados.agregar(vecino);
                nodosPadre.agregar(vecino);
                padres.agregar(actual);
                cola.encolar(vecino);

                if (vecino == idDestino) {
                    encontrado = true;
                    break;
                }
            }
        }

        if (!encontrado) {
            cout << "  No existe ruta entre los lugares." << endl;
            return camino;
        }

        // reconstruir camino inverso
        Lista<int> caminoInverso;
        int actual = idDestino;
        while (actual != -1) {
            caminoInverso.agregar(actual);
            int padre = -1;
            for (int i = 0; i < nodosPadre.getTamanio(); i++) {
                if (nodosPadre.obtener(i) == actual) {
                    padre = padres.obtener(i);
                    break;
                }
            }
            actual = padre;
        }

        // invertir
        for (int i = caminoInverso.getTamanio() - 1; i >= 0; i--)
            camino.agregar(caminoInverso.obtener(i));

        return camino;
    }

    float calcularCosto(Lista<int> camino) const {
        float total = 0;
        for (int i = 0; i < camino.getTamanio() - 1; i++) {
            int origen  = camino.obtener(i);
            int destino = camino.obtener(i + 1);
            if (existeConexion(origen, destino))
                total += obtenerConexion(origen, destino).getCosto();
            total += obtenerLugar(destino).getCostoIngreso();
        }
        return total;
    }

    void mostrarCamino(Lista<int> camino) const {
        if (camino.estaVacia()) {
            cout << "  Sin camino." << endl;
            return;
        }
        cout << "  Ruta: ";
        for (int i = 0; i < camino.getTamanio(); i++) {
            cout << obtenerLugar(camino.obtener(i)).getNombre();
            if (i < camino.getTamanio() - 1) cout << " -> ";
        }
        cout << endl;
    }

    int getCantidadNodos() const { return cantidadNodos; }

    // mostrar todas las conexiones con nombres de lugares
    void mostrarTodasConexiones() const {
        bool hayConexiones = false;
        Lista<Lugar> lugares = obtenerLugares();
        for (int i = 0; i < lugares.getTamanio(); i++) {
            int idOrigen = lugares.obtener(i).getId();
            string nombreOrigen = lugares.obtener(i).getNombre();
            for (int j = 0; j < lugares.getTamanio(); j++) {
                int idDestino = lugares.obtener(j).getId();
                if (idOrigen >= idDestino) continue;
                if (existeConexion(idOrigen, idDestino)) {
                    string nombreDestino = lugares.obtener(j).getNombre();
                    Conexion c = obtenerConexion(idOrigen, idDestino);
                    c.mostrarConNombres(nombreOrigen, nombreDestino);
                    hayConexiones = true;
                }
            }
        }
        if (!hayConexiones)
            cout << "  No hay conexiones registradas." << endl;
    }

    // mostrar conexiones de un lugar especifico con nombres
    void mostrarConexionesLugar(int id) const {
        int pos = buscarPosicion(id);
        if (pos == -1) {
            cout << "  Lugar no encontrado." << endl;
            return;
        }
        string nombreOrigen = nodos.obtener(pos).lugar.getNombre();
        Lista<NodoAdyacencia> adyacentes = nodos.obtener(pos).adyacentes;
        if (adyacentes.estaVacia()) {
            cout << "  El lugar no tiene conexiones." << endl;
            return;
        }
        cout << "  Conexiones de " << nombreOrigen << ":" << endl;
        for (int i = 0; i < adyacentes.getTamanio(); i++) {
            NodoAdyacencia na = adyacentes.obtener(i);
            int posDestino = buscarPosicion(na.idDestino);
            string nombreDestino = nodos.obtener(posDestino).lugar.getNombre();
            na.conexion.mostrarConNombres(nombreOrigen, nombreDestino);
        }
    }
};
