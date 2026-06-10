// utils/Menu.h
#pragma once
#include <iostream>
#include <limits>
#include "../gestores/GestorUsuarios.h"
#include "../gestores/GestorLugares.h"
#include "../gestores/GestorConexiones.h"
#include "../gestores/GestorRutas.h"
#include "../utils/Archivo.h"

using namespace std;

class Menu {
private:
    Grafo            grafo;
    GestorUsuarios   gestorUsuarios;
    GestorLugares    gestorLugares;
    GestorConexiones gestorConexiones;
    GestorRutas      gestorRutas;
    Archivo          archivo;
    Usuario          usuarioActivo;   // por valor, no puntero
    bool             hayUsuarioActivo;

    // ─── helpers ──────────────────────────────────────

    void limpiarPantalla() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    void pausar() {
        cout << "\n  Presiona Enter para continuar...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int leerOpcion(int min, int max) {
        int opcion;
        while (true) {
            cout << "  Opcion: ";
            if (cin >> opcion && opcion >= min && opcion <= max) {
                cin.ignore();
                return opcion;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Opcion invalida. Intenta de nuevo." << endl;
        }
    }

    string leerString(string campo) {
        string valor;
        cout << "  " << campo << ": ";
        getline(cin, valor);
        return valor;
    }

    float leerFloat(string campo) {
        float valor;
        cout << "  " << campo << ": ";
        while (!(cin >> valor)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Valor invalido. " << campo << ": ";
        }
        cin.ignore();
        return valor;
    }

    int leerInt(string campo) {
        int valor;
        cout << "  " << campo << ": ";
        while (!(cin >> valor)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Valor invalido. " << campo << ": ";
        }
        cin.ignore();
        return valor;
    }

    void encabezado(string titulo) {
        cout << endl;
        cout << "  ==============================" << endl;
        cout << "    " << titulo << endl;
        cout << "  ==============================" << endl;
    }

    // ─── login ────────────────────────────────────────

    void menuLogin() {
        while (true) {
            limpiarPantalla();
            encabezado("SISTEMA DE RUTAS");
            cout << "  [1] Registrarse"   << endl;
            cout << "  [2] Iniciar sesion" << endl;
            cout << "  [0] Salir"         << endl;

            int op = leerOpcion(0, 2);
            if (op == 0) {
                guardarYSalir();
            }
            if (op == 1) menuRegistro();
            if (op == 2) {
                menuIniciarSesion();
                if (hayUsuarioActivo)
                    menuPrincipal();
            }
        }
    }

    void guardarYSalir() {
        archivo.guardarTodo(
            gestorUsuarios.getLista(),
            grafo,
            gestorRutas.getLista()
        );
        cout << "  Hasta luego." << endl;
        exit(0);
    }

    // ─── HU1 ──────────────────────────────────────────

    void menuRegistro() {
        limpiarPantalla();
        encabezado("REGISTRAR USUARIO");
        string nombre       = leerString("Nombre");
        string contrasena   = leerString("Contrasena");
        int    edad         = leerInt("Edad");
        float  peso         = leerFloat("Peso (kg)");
        float  altura       = leerFloat("Altura (m)");
        string estadoFisico = leerString("Estado fisico");

        gestorUsuarios.registrar(nombre, contrasena,
                                 edad, peso, altura, estadoFisico);
        pausar();
    }

    // ─── HU2 ──────────────────────────────────────────

    void menuIniciarSesion() {
        limpiarPantalla();
        encabezado("INICIAR SESION");
        string nombre     = leerString("Nombre");
        string contrasena = leerString("Contrasena");
        hayUsuarioActivo = gestorUsuarios.iniciarSesion(
            nombre, contrasena, usuarioActivo
        );
        pausar();
    }

    // ─── menú principal ───────────────────────────────

    void menuPrincipal() {
        while (true) {
            limpiarPantalla();
            encabezado("MENU PRINCIPAL");
            cout << "  Bienvenido, "
                 << usuarioActivo.getNombre() << endl << endl;
            cout << "  [1] Gestion de lugares"    << endl;
            cout << "  [2] Gestion de conexiones" << endl;
            cout << "  [3] Gestion de rutas"      << endl;
            cout << "  [4] Mi perfil"             << endl;
            cout << "  [0] Cerrar sesion"         << endl;

            int op = leerOpcion(0, 4);
            switch (op) {
                case 1: menuLugares();    break;
                case 2: menuConexiones(); break;
                case 3: menuRutas();      break;
                case 4: menuPerfil();     break;
                case 0:
                    hayUsuarioActivo = false;
                    return;
            }
        }
    }

    // ─── LUGARES ──────────────────────────────────────

    void menuLugares() {
        while (true) {
            limpiarPantalla();
            encabezado("GESTION DE LUGARES");
            cout << "  [1] Registrar lugar"  << endl;
            cout << "  [2] Buscar lugar"     << endl;
            cout << "  [3] Ver todos"        << endl;
            cout << "  [4] Actualizar lugar" << endl;
            cout << "  [5] Eliminar lugar"   << endl;
            cout << "  [0] Volver"           << endl;

            int op = leerOpcion(0, 5);
            if (op == 0) return;
            switch (op) {
                case 1: menuRegistrarLugar();  break;
                case 2: menuBuscarLugar();     break;
                case 3:
                    gestorLugares.mostrarTodos();
                    pausar();
                    break;
                case 4: menuActualizarLugar(); break;
                case 5: menuEliminarLugar();   break;
            }
        }
    }

    void menuRegistrarLugar() {
        limpiarPantalla();
        encabezado("REGISTRAR LUGAR");
        string nombre   = leerString("Nombre");
        string tipo     = leerString("Tipo");
        float  altitud  = leerFloat("Altitud (m)");
        string afHumana = leerString("Afluencia humana");
        string afAnimal = leerString("Afluencia animal");
        string horario  = leerString("Horario");
        float  costo    = leerFloat("Costo ingreso ($)");
        string estado   = leerString("Estado");

        gestorLugares.registrar(nombre, tipo, altitud,
                                afHumana, afAnimal,
                                horario, costo, estado);
        gestorUsuarios.agregarHistorial(
            usuarioActivo.getNombre(),
            "Registro lugar: " + nombre
        );
        pausar();
    }

    void menuBuscarLugar() {
        limpiarPantalla();
        encabezado("BUSCAR LUGAR");
        cout << "  [1] Por nombre"  << endl;
        cout << "  [2] Por tipo"    << endl;
        cout << "  [3] Por altitud" << endl;
        cout << "  [4] Por costo"   << endl;
        cout << "  [0] Volver"      << endl;

        int op = leerOpcion(0, 4);
        if (op == 0) return;
        limpiarPantalla();

        switch (op) {
            case 1: {
                string nombre = leerString("Nombre del lugar");
                gestorLugares.buscarPorNombre(nombre);
                gestorUsuarios.agregarHistorial(
                    usuarioActivo.getNombre(),
                    "Busco lugar: " + nombre
                );
                break;
            }
            case 2: {
                string tipo = leerString("Tipo de lugar");
                gestorLugares.mostrarLista(
                    gestorLugares.buscarPorTipo(tipo));
                break;
            }
            case 3: {
                float min = leerFloat("Altitud minima (m)");
                float max = leerFloat("Altitud maxima (m)");
                gestorLugares.mostrarLista(
                    gestorLugares.buscarPorAltitud(min, max));
                break;
            }
            case 4: {
                float costo = leerFloat("Costo maximo ($)");
                gestorLugares.mostrarLista(
                    gestorLugares.buscarPorCosto(costo));
                break;
            }
        }
        pausar();
    }

    void menuActualizarLugar() {
        limpiarPantalla();
        encabezado("ACTUALIZAR LUGAR");
        string nombre = leerString("Nombre del lugar");
        gestorLugares.actualizar(nombre);
        gestorUsuarios.agregarHistorial(
            usuarioActivo.getNombre(),
            "Actualizo lugar: " + nombre
        );
        pausar();
    }

    void menuEliminarLugar() {
        limpiarPantalla();
        encabezado("ELIMINAR LUGAR");
        string nombre = leerString("Nombre del lugar a eliminar");
        gestorLugares.eliminar(nombre);
        gestorUsuarios.agregarHistorial(
            usuarioActivo.getNombre(),
            "Elimino lugar: " + nombre
        );
        pausar();
    }

    // ─── CONEXIONES ───────────────────────────────────

    void menuConexiones() {
        while (true) {
            limpiarPantalla();
            encabezado("GESTION DE CONEXIONES");
            cout << "  [1] Crear conexion"               << endl;
            cout << "  [2] Buscar conexion"              << endl;
            cout << "  [3] Verificar conexion"           << endl;
            cout << "  [4] Actualizar conexion"          << endl;
            cout << "  [5] Eliminar conexion"            << endl;
            cout << "  [6] Ver todas las conexiones"     << endl;
            cout << "  [7] Ver conexiones de un lugar"   << endl;
            cout << "  [0] Volver"                       << endl;

            int op = leerOpcion(0, 7);
            if (op == 0) return;
            switch (op) {
                case 1: menuCrearConexion();          break;
                case 2: menuBuscarConexion();         break;
                case 3: menuVerificarConexion();      break;
                case 4: menuActualizarConexion();     break;
                case 5: menuEliminarConexion();       break;
                case 6:
                    limpiarPantalla();
                    encabezado("TODAS LAS CONEXIONES");
                    gestorConexiones.mostrarTodas();
                    pausar();
                    break;
                case 7:
                    menuConexionesDeUnLugar();
                    break;
            }
        }
    }

    void menuConexionesDeUnLugar() {
        limpiarPantalla();
        encabezado("CONEXIONES DE UN LUGAR");
        string nombre = leerString("Nombre del lugar");
        gestorConexiones.mostrarDeUnLugar(nombre);
        gestorUsuarios.agregarHistorial(
            usuarioActivo.getNombre(),
            "Vio conexiones de: " + nombre
        );
        pausar();
    }

    void menuCrearConexion() {
        limpiarPantalla();
        encabezado("CREAR CONEXION");
        string origen      = leerString("Lugar origen");
        string destino     = leerString("Lugar destino");
        float  distanciaKm = leerFloat("Distancia (km)");
        float  costo       = leerFloat("Costo ($)");
        string accesib     = leerString("Accesibilidad");
        cout << "  Dirigida? 1=si 0=no: ";
        int d; cin >> d; cin.ignore();
        string tipoCamino  = leerString("Tipo camino");
        string dificultad  = leerString("Dificultad");
        string estado      = leerString("Estado");

        gestorConexiones.crear(origen, destino, distanciaKm,
                               costo, accesib, d == 1,
                               tipoCamino, dificultad, estado);
        gestorUsuarios.agregarHistorial(
            usuarioActivo.getNombre(),
            "Creo conexion: " + origen + " -> " + destino
        );
        pausar();
    }

    void menuBuscarConexion() {
        limpiarPantalla();
        encabezado("BUSCAR CONEXION");
        string origen  = leerString("Lugar origen");
        string destino = leerString("Lugar destino");
        gestorConexiones.buscar(origen, destino);
        gestorUsuarios.agregarHistorial(
            usuarioActivo.getNombre(),
            "Busco conexion: " + origen + " -> " + destino
        );
        pausar();
    }

    void menuVerificarConexion() {
        limpiarPantalla();
        encabezado("VERIFICAR CONEXION");
        string origen  = leerString("Lugar origen");
        string destino = leerString("Lugar destino");
        if (gestorConexiones.existe(origen, destino))
            cout << "  OK Existe conexion entre '"
                 << origen << "' y '" << destino << "'." << endl;
        else
            cout << "  X No existe conexion entre '"
                 << origen << "' y '" << destino << "'." << endl;
        pausar();
    }

    void menuActualizarConexion() {
        limpiarPantalla();
        encabezado("ACTUALIZAR CONEXION");
        string origen  = leerString("Lugar origen");
        string destino = leerString("Lugar destino");
        gestorConexiones.actualizar(origen, destino);
        pausar();
    }

    void menuEliminarConexion() {
        limpiarPantalla();
        encabezado("ELIMINAR CONEXION");
        string origen  = leerString("Lugar origen");
        string destino = leerString("Lugar destino");
        gestorConexiones.eliminar(origen, destino);
        gestorUsuarios.agregarHistorial(
            usuarioActivo.getNombre(),
            "Elimino conexion: " + origen + " -> " + destino
        );
        pausar();
    }

    // ─── RUTAS ────────────────────────────────────────

    void menuRutas() {
        while (true) {
            limpiarPantalla();
            encabezado("GESTION DE RUTAS");
            cout << "  [1] Crear ruta"      << endl;
            cout << "  [2] Buscar ruta"     << endl;
            cout << "  [3] Verificar ruta"  << endl;
            cout << "  [4] Ver todas"       << endl;
            cout << "  [5] Actualizar ruta" << endl;
            cout << "  [6] Eliminar ruta"   << endl;
            cout << "  [0] Volver"          << endl;

            int op = leerOpcion(0, 6);
            if (op == 0) return;
            switch (op) {
                case 1: menuCrearRuta();     break;
                case 2: menuBuscarRuta();    break;
                case 3: menuVerificarRuta(); break;
                case 4:
                    gestorRutas.mostrarTodas();
                    pausar();
                    break;
                case 5: menuActualizarRuta(); break;
                case 6: menuEliminarRuta();   break;
            }
        }
    }

    void menuCrearRuta() {
        limpiarPantalla();
        encabezado("CREAR RUTA");
        string nombre        = leerString("Nombre de la ruta");
        string estado        = leerString("Estado");
        string tipoCamino    = leerString("Tipo camino");
        string dificultad    = leerString("Dificultad");
        string transabilidad = leerString("Transabilidad");
        string origen        = leerString("Lugar origen");
        string destino       = leerString("Lugar destino");

        gestorRutas.crear(nombre, estado, tipoCamino,
                          dificultad, transabilidad,
                          origen, destino);
        gestorUsuarios.agregarHistorial(
            usuarioActivo.getNombre(),
            "Creo ruta: " + nombre
        );
        pausar();
    }

    void menuBuscarRuta() {
        limpiarPantalla();
        encabezado("BUSCAR RUTA");
        cout << "  [1] Por nombre"        << endl;
        cout << "  [2] Por tipo camino"   << endl;
        cout << "  [3] Por dificultad"    << endl;
        cout << "  [4] Por transabilidad" << endl;
        cout << "  [5] Por costo maximo"  << endl;
        cout << "  [0] Volver"            << endl;

        int op = leerOpcion(0, 5);
        if (op == 0) return;
        limpiarPantalla();

        switch (op) {
            case 1: {
                string nombre = leerString("Nombre de la ruta");
                gestorRutas.buscarPorNombre(nombre);
                gestorUsuarios.agregarHistorial(
                    usuarioActivo.getNombre(),
                    "Busco ruta: " + nombre
                );
                break;
            }
            case 2: {
                string tipo = leerString("Tipo de camino");
                gestorRutas.mostrarLista(
                    gestorRutas.buscarPorTipoCamino(tipo));
                break;
            }
            case 3: {
                string dif = leerString("Dificultad");
                gestorRutas.mostrarLista(
                    gestorRutas.buscarPorDificultad(dif));
                break;
            }
            case 4: {
                string trans = leerString("Transabilidad");
                gestorRutas.mostrarLista(
                    gestorRutas.buscarPorTransabilidad(trans));
                break;
            }
            case 5: {
                float costo = leerFloat("Costo maximo ($)");
                gestorRutas.mostrarLista(
                    gestorRutas.buscarPorCosto(costo));
                break;
            }
        }
        pausar();
    }

    void menuVerificarRuta() {
        limpiarPantalla();
        encabezado("VERIFICAR RUTA");
        cout << "  [1] Verificar ruta por nombre"          << endl;
        cout << "  [2] Verificar camino entre dos lugares" << endl;
        cout << "  [0] Volver"                             << endl;

        int op = leerOpcion(0, 2);
        if (op == 0) return;
        limpiarPantalla();

        if (op == 1) {
            string nombre = leerString("Nombre de la ruta");
            if (gestorRutas.existe(nombre))
                cout << "  OK La ruta '" << nombre << "' existe." << endl;
            else
                cout << "  X  La ruta '" << nombre << "' no existe." << endl;
        } else {
            string origen  = leerString("Lugar origen");
            string destino = leerString("Lugar destino");
            if (gestorRutas.existeCamino(origen, destino))
                cout << "  OK Existe camino entre '"
                     << origen << "' y '" << destino << "'." << endl;
            else
                cout << "  X  No existe camino entre '"
                     << origen << "' y '" << destino << "'." << endl;
        }
        pausar();
    }

    void menuActualizarRuta() {
        limpiarPantalla();
        encabezado("ACTUALIZAR RUTA");
        string nombre = leerString("Nombre de la ruta");
        gestorRutas.actualizar(nombre);
        pausar();
    }

    void menuEliminarRuta() {
        limpiarPantalla();
        encabezado("ELIMINAR RUTA");
        string nombre = leerString("Nombre de la ruta a eliminar");
        gestorRutas.eliminar(nombre);
        gestorUsuarios.agregarHistorial(
            usuarioActivo.getNombre(),
            "Elimino ruta: " + nombre
        );
        pausar();
    }

    // ─── PERFIL ───────────────────────────────────────

    void menuPerfil() {
        while (true) {
            limpiarPantalla();
            encabezado("MI PERFIL");
            cout << "  [1] Ver mis datos"    << endl;
            cout << "  [2] Actualizar datos" << endl;
            cout << "  [3] Ver historial"    << endl;
            cout << "  [0] Volver"           << endl;

            int op = leerOpcion(0, 3);
            if (op == 0) return;
            switch (op) {
                case 1:
                    usuarioActivo.mostrar();
                    pausar();
                    break;
                case 2: menuActualizarUsuario(); break;
                case 3:
                    gestorUsuarios.mostrarHistorial(
                        usuarioActivo.getNombre());
                    pausar();
                    break;
            }
        }
    }

    void menuActualizarUsuario() {
        limpiarPantalla();
        encabezado("ACTUALIZAR DATOS");
        string nombreActual     = usuarioActivo.getNombre();
        string contrasenaActual = leerString("Contrasena actual");
        string nuevoNombre      = leerString("Nuevo nombre");
        string nuevaContrasena  = leerString("Nueva contrasena");

        gestorUsuarios.actualizar(nombreActual, contrasenaActual,
                                  nuevoNombre, nuevaContrasena);
        pausar();
    }

public:
    Menu()
        : gestorLugares(grafo),
          gestorConexiones(grafo, gestorLugares),
          gestorRutas(grafo, gestorLugares),
          hayUsuarioActivo(false) {}

    void iniciar() {
        // cargar datos al iniciar — HU16
        int contUsuarios = 1, contLugares = 1, contRutas = 1;
        archivo.cargarTodo(
            gestorUsuarios.getLista(),
            grafo,
            gestorRutas.getLista(),
            contUsuarios,
            contLugares,
            contRutas
        );
        gestorUsuarios.setContadorId(contUsuarios);
        gestorLugares.setContadorId(contLugares);
        gestorRutas.setContadorId(contRutas);

        // reconstruir BST con los lugares cargados del archivo
        gestorLugares.reconstruirIndice();

        menuLogin();
    }
};
