// utils/Archivo.h
#pragma once
#include <iostream>
#include <fstream>
#include <sstream>

#ifdef _WIN32
    #include <direct.h>
    #define CREAR_DIR(path) _mkdir(path)
#else
    #include <sys/stat.h>
    #define CREAR_DIR(path) mkdir(path, 0777)
#endif

#include "../modelos/Usuario.h"
#include "../modelos/Lugar.h"
#include "../modelos/Conexion.h"
#include "../modelos/Ruta.h"
#include "../estructuras/Lista.h"
#include "../grafo/Grafo.h"

using namespace std;

class Archivo {
private:
    const string ARCHIVO_USUARIOS   = "data/usuarios.txt";
    const string ARCHIVO_LUGARES    = "data/lugares.txt";
    const string ARCHIVO_CONEXIONES = "data/conexiones.txt";
    const string ARCHIVO_RUTAS      = "data/rutas.txt";
    const char   SEP = '|';

public:

    // ─── USUARIOS ─────────────────────────────────────

    void guardarUsuarios(Lista<Usuario>& usuarios) {
        ofstream archivo(ARCHIVO_USUARIOS);
        if (!archivo.is_open()) {
            cout << "  Error al guardar usuarios." << endl;
            return;
        }
        for (int i = 0; i < usuarios.getTamanio(); i++) {
            Usuario u = usuarios.obtener(i);
            archivo << u.getId()           << SEP
                    << u.getNombre()       << SEP
                    << u.getContrasena()   << SEP
                    << u.getEdad()         << SEP
                    << u.getPeso()         << SEP
                    << u.getAltura()       << SEP
                    << u.getEstadoFisico() << "\n";
        }
        archivo.close();
    }

    void cargarUsuarios(Lista<Usuario>& usuarios, int& contadorId) {
        ifstream archivo(ARCHIVO_USUARIOS);
        if (!archivo.is_open()) return;

        string linea;
        int maxId = 0;
        while (getline(archivo, linea)) {
            if (linea.empty()) continue;
            stringstream ss(linea);
            string campos[7];
            string campo;
            int i = 0;
            while (getline(ss, campo, SEP) && i < 7)
                campos[i++] = campo;

            // campos: id|nombre|contrasena|edad|peso|altura|estadoFisico
            Usuario u(stoi(campos[0]), campos[1], campos[2],
                      stoi(campos[3]), stof(campos[4]),
                      stof(campos[5]), campos[6]);
            usuarios.agregar(u);
            if (stoi(campos[0]) > maxId) maxId = stoi(campos[0]);
        }
        contadorId = maxId + 1;
        archivo.close();
    }

    // ─── LUGARES ──────────────────────────────────────

    void guardarLugares(Grafo& grafo) {
        ofstream archivo(ARCHIVO_LUGARES);
        if (!archivo.is_open()) {
            cout << "  Error al guardar lugares." << endl;
            return;
        }
        Lista<Lugar> lugares = grafo.obtenerLugares();
        for (int i = 0; i < lugares.getTamanio(); i++) {
            Lugar l = lugares.obtener(i);
            archivo << l.getId()             << SEP
                    << l.getNombre()          << SEP
                    << l.getTipo()            << SEP
                    << l.getAltitud()         << SEP
                    << l.getAfluenciaHumana() << SEP
                    << l.getAfluenciaAnimal() << SEP
                    << l.getHorario()         << SEP
                    << l.getCostoIngreso()    << SEP
                    << l.getEstado()          << "\n";
        }
        archivo.close();
    }

    void cargarLugares(Grafo& grafo, int& contadorId) {
        ifstream archivo(ARCHIVO_LUGARES);
        if (!archivo.is_open()) return;

        string linea;
        int maxId = 0;
        while (getline(archivo, linea)) {
            if (linea.empty()) continue;
            stringstream ss(linea);
            string campos[9];
            string campo;
            int i = 0;
            while (getline(ss, campo, SEP) && i < 9)
                campos[i++] = campo;

            Lugar l(stoi(campos[0]), campos[1], campos[2],
                    stof(campos[3]), campos[4], campos[5],
                    campos[6], stof(campos[7]), campos[8]);
            grafo.agregarLugar(l);
            if (stoi(campos[0]) > maxId) maxId = stoi(campos[0]);
        }
        contadorId = maxId + 1;
        archivo.close();
    }

    // ─── CONEXIONES ───────────────────────────────────

    void guardarConexiones(Grafo& grafo) {
        ofstream archivo(ARCHIVO_CONEXIONES);
        if (!archivo.is_open()) {
            cout << "  Error al guardar conexiones." << endl;
            return;
        }
        Lista<Lugar> lugares = grafo.obtenerLugares();
        // formato: idOrigen|nombreOrigen|idDestino|nombreDestino|costo|...
        // solo guardamos idOrigen < idDestino para no duplicar no dirigidas
        for (int i = 0; i < lugares.getTamanio(); i++) {
            int    idOrigen     = lugares.obtener(i).getId();
            string nombreOrigen = lugares.obtener(i).getNombre();
            for (int j = 0; j < lugares.getTamanio(); j++) {
                int    idDestino     = lugares.obtener(j).getId();
                string nombreDestino = lugares.obtener(j).getNombre();
                if (idOrigen >= idDestino) continue;
                if (grafo.existeConexion(idOrigen, idDestino)) {
                    Conexion c = grafo.obtenerConexion(idOrigen, idDestino);
                    archivo << idOrigen               << SEP
                            << nombreOrigen          << SEP
                            << idDestino             << SEP
                            << nombreDestino         << SEP
                            << c.getDistanciaKm()   << SEP
                            << c.getCosto()          << SEP
                            << c.getAccesibilidad()  << SEP
                            << c.getDirigida()       << SEP
                            << c.getTipoCamino()     << SEP
                            << c.getDificultad()     << SEP
                            << c.getEstado()         << "\n";
                }
            }
        }
        // guardar conexiones dirigidas
        for (int i = 0; i < lugares.getTamanio(); i++) {
            int    idOrigen     = lugares.obtener(i).getId();
            string nombreOrigen = lugares.obtener(i).getNombre();
            for (int j = 0; j < lugares.getTamanio(); j++) {
                int    idDestino     = lugares.obtener(j).getId();
                string nombreDestino = lugares.obtener(j).getNombre();
                if (idOrigen == idDestino) continue;
                if (grafo.existeConexion(idOrigen, idDestino)) {
                    Conexion c = grafo.obtenerConexion(idOrigen, idDestino);
                    if (c.getDirigida()) {
                        archivo << idOrigen               << SEP
                                << nombreOrigen          << SEP
                                << idDestino             << SEP
                                << nombreDestino         << SEP
                                << c.getDistanciaKm()   << SEP
                                << c.getCosto()          << SEP
                                << c.getAccesibilidad()  << SEP
                                << c.getDirigida()       << SEP
                                << c.getTipoCamino()     << SEP
                                << c.getDificultad()     << SEP
                                << c.getEstado()         << "\n";
                    }
                }
            }
        }
        archivo.close();
    }

    void cargarConexiones(Grafo& grafo) {
        ifstream archivo(ARCHIVO_CONEXIONES);
        if (!archivo.is_open()) return;

        string linea;
        while (getline(archivo, linea)) {
            if (linea.empty()) continue;
            stringstream ss(linea);
            // formato: idOrigen|nombreOrigen|idDestino|nombreDestino|
            //          costo|accesibilidad|dirigida|tipoCamino|dificultad|estado
            string campos[11];
            string campo;
            int i = 0;
            while (getline(ss, campo, SEP) && i < 11)
                campos[i++] = campo;

            // campos[0]=idOrigen, campos[1]=nombreOrigen (ignorado)
            // campos[2]=idDestino, campos[3]=nombreDestino (ignorado)
            // campos[4]=distanciaKm, campos[5]=costo, campos[6..10]=resto
            Conexion c(stoi(campos[0]), stoi(campos[2]),
                       stof(campos[4]), stof(campos[5]),
                       campos[6], campos[7] == "1",
                       campos[8], campos[9], campos[10]);
            grafo.agregarConexion(c);
        }
        archivo.close();
    }

    // ─── RUTAS ────────────────────────────────────────

    void guardarRutas(Lista<Ruta>& rutas) {
        ofstream archivo(ARCHIVO_RUTAS);
        if (!archivo.is_open()) {
            cout << "  Error al guardar rutas." << endl;
            return;
        }
        for (int i = 0; i < rutas.getTamanio(); i++) {
            Ruta r = rutas.obtener(i);
            archivo << r.getId()            << SEP
                    << r.getNombre()        << SEP
                    << r.getEstado()        << SEP
                    << r.getCostoTotal()    << SEP
                    << r.getTipoCamino()    << SEP
                    << r.getDificultad()    << SEP
                    << r.getTransabilidad() << SEP;

            Lista<int> lugares = r.getLugares();
            for (int j = 0; j < lugares.getTamanio(); j++) {
                archivo << lugares.obtener(j);
                if (j < lugares.getTamanio() - 1) archivo << ",";
            }
            archivo << "\n";
        }
        archivo.close();
    }

    void cargarRutas(Lista<Ruta>& rutas, int& contadorId) {
        ifstream archivo(ARCHIVO_RUTAS);
        if (!archivo.is_open()) return;

        string linea;
        int maxId = 0;
        while (getline(archivo, linea)) {
            if (linea.empty()) continue;
            stringstream ss(linea);
            string campos[8];
            string campo;
            int i = 0;
            while (getline(ss, campo, SEP) && i < 8)
                campos[i++] = campo;

            Ruta r(stoi(campos[0]), campos[1], campos[2],
                   campos[4], campos[5], campos[6]);
            r.setCostoTotal(stof(campos[3]));

            stringstream ssLugares(campos[7]);
            string idStr;
            while (getline(ssLugares, idStr, ','))
                if (!idStr.empty())
                    r.agregarLugar(stoi(idStr));

            rutas.agregar(r);
            if (stoi(campos[0]) > maxId) maxId = stoi(campos[0]);
        }
        contadorId = maxId + 1;
        archivo.close();
    }

    // ─── guardar y cargar todo ────────────────────────

    void guardarTodo(Lista<Usuario>& usuarios,
                     Grafo& grafo,
                     Lista<Ruta>& rutas) {
        // crear carpeta data/ automáticamente si no existe
        CREAR_DIR("data");

        guardarUsuarios(usuarios);
        guardarLugares(grafo);
        guardarConexiones(grafo);
        guardarRutas(rutas);
        cout << "  Datos guardados correctamente." << endl;
    }

    void cargarTodo(Lista<Usuario>& usuarios,
                    Grafo& grafo,
                    Lista<Ruta>& rutas,
                    int& contUsuarios,
                    int& contLugares,
                    int& contRutas) {
        cargarUsuarios(usuarios, contUsuarios);
        cargarLugares(grafo, contLugares);
        cargarConexiones(grafo);
        cargarRutas(rutas, contRutas);
    }
};
