# ════════════════════════════════════════════════════════════════════════════════
#                        DOCUMENTACIÓN DEL PROYECTO
#                      SISTEMA DE GESTIÓN DE RUTAS TURÍSTICAS
# ════════════════════════════════════════════════════════════════════════════════

## CARATULA

**UNIVERSIDAD CATÓLICA BOLIVIANA "SAN PABLO"**
**Facultad de Ingeniería**
**Carrera: Ingeniería en Inteligencia Artificial**

**MATERIA:** Estructura de Datos

**Estudiante:** Belen Mejia Medina

**SEMESTRE:** 3ro

**TÍTULO DEL PROYECTO:** Sistema de Gestión de Rutas Turísticas

**DESCRIPCIÓN:** Aplicación de escritorio que permite administrar y gestionar rutas turísticas entre diferentes lugares geográficos, utilizando estructuras de datos avanzadas como grafos, listas enlazadas, pilas, colas y árboles binarios de búsqueda.

**FECHA DE REALIZACIÓN:** Semestre 3 - 2026
**VERSIÓN:** 1.0

---

## 1. PROBLEMA QUE SOLUCIONA

Este proyecto soluciona la problemática de gestionar eficientemente rutas turísticas entre múltiples destinos geográficos. Los problemas específicos incluyen:

- **Gestión compleja de múltiples destinos:** Necesidad de almacenar y administrar información de lugares turísticos con atributos específicos (altitud, tipo, afluencia, horario, costo).

- **Conectividad entre lugares:** Dificultad para establecer y mantener conexiones complejas entre diferentes destinos con múltiples parámetros (distancia, costo, dificultad, accesibilidad).

- **Búsqueda eficiente de rutas:** Necesidad de encontrar caminos óptimos entre dos puntos geográficos considerando múltiples variables.

- **Gestión de usuarios:** Administración de perfiles de usuarios con historial de rutas visitadas y preferencias personalizadas.

- **Persistencia de datos:** Almacenamiento permanente de información en archivos para mantener la coherencia del sistema.

---

## 2. PRINCIPALES FUNCIONALIDADES

### 2.1 Gestión de Lugares
- Crear nuevos lugares turísticos con información detallada
- Visualizar información de lugares específicos
- Actualizar datos de lugares existentes
- Eliminar lugares del sistema
- Consultar lista completa de lugares

### 2.2 Gestión de Conexiones
- Establecer conexiones (caminos) entre lugares
- Definir propiedades de conexiones (distancia, costo, tipo de camino, dificultad)
- Soportar grafos dirigidos y no dirigidos
- Actualizar información de conexiones
- Eliminar conexiones específicas

### 2.3 Gestión de Rutas
- Crear rutas automáticas usando algoritmos de búsqueda en grafos
- Buscar rutas por diferentes criterios (nombre, tipo, dificultad, costo)
- Visualizar rutas completas con sus lugares
- Actualizar información de rutas
- Eliminar rutas del sistema

### 2.4 Gestión de Usuarios
- Crear perfiles de usuarios con información personal
- Autenticación mediante contraseña
- Mantener historial de rutas visitadas (usando Pila)
- Guardar rutas favoritas (usando Lista)
- Visualizar información de usuario

### 2.5 Algoritmos de Búsqueda
- **BFS (Breadth-First Search):** Encuentra el camino más corto entre dos lugares
- Cálculo de costo total de rutas
- Validación de conectividad entre lugares

---

## 3. HERRAMIENTAS, FUNCIONES Y MÉTODOS UTILIZADOS

### 3.1 Herramientas y Lenguajes
- **Lenguaje:** C++ (C++11 o superior)
- **Entrada/Salida:** iostream, fstream para manejo de archivos
- **Librerías estándar:** string, iostream, memory management

### 3.2 Estructuras de Datos Implementadas

#### 3.2.1 Lista Enlazada (Lista.h)
- Nodo con datos genéricos (template)
- Operaciones: agregar, eliminar, obtener, modificar
- Constructor de copia y operador de asignación
- Métodos: estaVacia(), getTamanio()

#### 3.2.2 Pila (Pila.h)
- Estructura LIFO (Last In First Out)
- Operaciones: push(), pop(), ver_tope()
- Usado para historial de usuarios
- Métodos: estaVacia(), getTamanio()

#### 3.2.3 Cola (Cola.h)
- Estructura FIFO (First In First Out)
- Operaciones: encolar(), desencolar()
- Usado en algoritmo BFS del grafo
- Métodos: estaVacia(), getTamanio()

#### 3.2.4 Árbol Binario de Búsqueda (BST.h)
- Inserción ordenada por nombre
- Búsqueda recursiva
- Operaciones: insertar(), buscar(), eliminar()
- Índice para acceso rápido a lugares por nombre

#### 3.2.5 Grafo (Grafo.h)
- Representación mediante lista de adyacencia
- Nodos contienen información de lugares
- Aristas contienen información de conexiones
- Soporta grafos dirigidos y no dirigidos
- Algoritmo BFS para búsqueda de caminos

### 3.3 Clases Principales

#### 3.3.1 Lugar (modelos/Lugar.h)
**Atributos:**
- id: identificador único
- nombre: nombre del lugar
- tipo: categoría (Turístico, Natural, Cultural)
- altitud: altura en metros
- afluenciaHumana: nivel de concurrencia humana
- afluenciaAnimal: presencia de fauna
- horario: horario de acceso
- costoIngreso: costo de entrada
- estado: Activo/Inactivo

**Métodos:** getters, setters, mostrar()

#### 3.3.2 Conexion (modelos/Conexion.h)
**Atributos:**
- idOrigen, idDestino: extremos de la conexión
- distanciaKm: distancia en kilómetros
- costo: costo de transporte/acceso
- accesibilidad: nivel de acceso
- dirigida: si es unidireccional
- tipoCamino: tipo de ruta (Asfalto, Tierra, Montaña)
- dificultad: nivel de dificultad
- estado: operacional o no

**Métodos:** getters, setters, mostrar()

#### 3.3.3 Ruta (modelos/Ruta.h)
**Atributos:**
- id: identificador único
- nombre: nombre de la ruta
- estado: estado de la ruta
- costoTotal: costo acumulado
- tipoCamino, dificultad, transitabilidad
- lugares: lista de IDs de lugares que componen la ruta

**Métodos:** getters, setters, agregarLugar(), mostrar()

#### 3.3.4 Usuario (modelos/Usuario.h)
**Atributos:**
- id, nombre, contraseña
- edad, peso, altura, estadoFisico
- historial: pila de rutas visitadas
- rutasFavoritas: lista de IDs de rutas favoritas

**Métodos:** getters, setters, verificarContrasena(), agregar al historial

#### 3.3.5 Gestores
- **GestorLugares:** CRUD de lugares y persistencia
- **GestorConexiones:** CRUD de conexiones
- **GestorRutas:** CRUD de rutas y búsquedas
- **GestorUsuarios:** CRUD de usuarios y autenticación

#### 3.3.6 Menu (utils/Menu.h)
**Métodos principales:**
- iniciar(): menú principal interactivo
- menuLugares(), menuConexiones(), menuRutas(), menuUsuarios()
- Gestión completa de interfaz de usuario

#### 3.3.7 Archivo (utils/Archivo.h)
**Métodos:**
- cargarLugares(), guardarLugares()
- cargarConexiones(), guardarConexiones()
- cargarRutas(), guardarRutas()
- cargarUsuarios(), guardarUsuarios()
- Persistencia en archivos de texto

---

## 4. ESTRUCTURA GENERAL DEL PROYECTO
SistemaRutas_6/

├── main.cpp                          # Punto de     entrada del programa

├── DOCUMENTACION.md                  # Este archivo
│

├── estructuras/                      # Estructuras de datos genéricas

│   ├── Lista.h                       # Lista enlazada genérica (template)

│   ├── Pila.h                        # Pila LIFO (template)

│   ├── Cola.h                        # Cola FIFO (template)

│   └── BST.h                         # Árbol Binario de Búsqueda

│
├── modelos/                          # Clases de modelo de datos

│   ├── Lugar.h / Lugar.cpp          # Clase para lugares turísticos

│   ├── Conexion.h / Conexion.cpp    # Clase para conexiones entre lugares

│   ├── Ruta.h / Ruta.cpp            # Clase para rutas

│   └── Usuario.h / Usuario.cpp      # Clase para usuarios del sistema

│
├── grafo/                            # Estructura de grafo

│   └── Grafo.h                       # Grafo con lista de adyacencia

│
├── gestores/                         # Gestores de entidades

│   ├── GestorLugares.h               # Gestión de lugares

│   ├── GestorConexiones.h            # Gestión de conexiones

│   ├── GestorRutas.h                 # Gestión de rutas

│   └── GestorUsuarios.h              # Gestión de usuarios

│
├── utils/                            # Utilidades

│   ├── Menu.h                        # Interfaz de menú

│   └── Archivo.h                     # Manejo de persistencia

│
├── data/                             # Archivos de datos persistentes

│   ├── lugares.txt                   # Base de datos de lugares

│   ├── conexiones.txt                # Base de datos de conexiones

│   ├── rutas.txt                     # Base de datos de rutas

│   └── usuarios.txt                  # Base de datos de usuarios

│
└── SistemaRutas.exe                  # Ejecutable compilado

---

## 5. APLICACIÓN DE ESTRUCTURAS DE DATOS

### 5.1 Lista Enlazada
**Ubicación:** estructuras/Lista.h

**Uso en el proyecto:**
- Almacenamiento de lugares en el grafo
- Almacenamiento de rutas en GestorRutas
- Almacenamiento de usuarios en GestorUsuarios
- Almacenamiento de conexiones (adyacencias) en cada nodo del grafo
- Almacenamiento de lugares que componen una ruta
- Representación de caminos encontrados por BFS

**Ventajas:**
- Inserción y eliminación O(n) eficiente
- Flexible en tamaño dinámico
- No requiere realocación de memoria

### 5.2 Pila (LIFO)
**Ubicación:** estructuras/Pila.h

**Uso en el proyecto:**
- Historial de rutas visitadas por cada usuario
- Permite ver último destino visitado (TOP)
- Restauración en orden inverso del historial

**Ventajas:**
- Operaciones push/pop en O(1)
- Ideal para historial temporal
- Fácil implementación con lista enlazada

### 5.3 Cola (FIFO)
**Ubicación:** estructuras/Cola.h

**Uso en el proyecto:**
- Algoritmo BFS (Breadth-First Search) para encontrar caminos
- Control ordenado de vértices a visitar en la búsqueda
- Garantiza exploración por niveles

**Ventajas:**
- Operaciones encolar/desencolar en O(1)
- Fundamental para BFS eficiente
- Mantiene orden de descubrimiento

### 5.4 Árbol Binario de Búsqueda (BST)
**Ubicación:** estructuras/BST.h

**Uso en el proyecto:**
- Índice rápido para buscar lugares por nombre
- Búsqueda ordenada alfabética
- Optimización de búsquedas frecuentes

**Ventajas:**
- Búsqueda O(log n) en promedio
- Acceso ordenado a datos
- Eficiente para consultas frecuentes

### 5.5 Grafo con Lista de Adyacencia
**Ubicación:** grafo/Grafo.h

**Uso en el proyecto:**
- Representación de red de lugares y conexiones
- Cada nodo = lugar turístico
- Cada arista = conexión/camino entre lugares
- Soporta grafos dirigidos y no dirigidos

**Características especiales:**
- NodoGrafo: contiene lugar + lista de adyacencias
- NodoAdyacencia: contiene destino + info de conexión
- Métodos CRUD completos
- Algoritmo BFS integrado

**Ventajas:**
- Eficiente en memoria para grafos dispersos
- Fácil acceso a vecinos de un nodo O(grado)
- Flexible para múltiples tipos de aristas

---

## 6. ALGORITMOS UTILIZADOS

### 6.1 Búsqueda en Amplitud (BFS)
**Ubicación:** grafo/Grafo.h - método BFS()

**Propósito:**
- Encontrar el camino más corto entre dos lugares
- Crear rutas automáticas entre destinos

**Funcionamiento:**
1. Iniciar desde lugar origen
2. Usar cola para explorar vecinos por niveles
3. Mantener registro de visitados y padres
4. Reconstruir camino desde origen a destino

**Complejidad:** O(V + E) donde V=vértices, E=aristas

**Implementación especial:**
`cpp
- Manejo de visitados mediante Lista
- Rastreo de padres para reconstruir camino
- Inversión de camino para orden correcto
`

### 6.2 Búsquedas por Criterios
**Ubicación:** gestores/GestorRutas.h

**Búsquedas implementadas:**
- buscarPorNombre(): búsqueda lineal O(n)
- buscarPorTipoCamino(): filtrado O(n)
- buscarPorDificultad(): filtrado O(n)
- buscarPorTransabilidad(): filtrado O(n)
- buscarPorCosto(): rango O(n)

### 6.3 Cálculo de Costo
**Ubicación:** grafo/Grafo.h - método calcularCosto()

**Propósito:**
- Sumar costos de todas las conexiones en una ruta

**Fórmula:**
`
Costo Total = Σ (costo de cada conexión en el camino)
`

---

## 7. ERRORES ENCONTRADOS Y CORREGIDOS

### 7.1 Errores Corregidos Durante Desarrollo

#### Error 1: Memoria en Grafo
**Problema:** Eliminación incompleta de lugares (no eliminaba conexiones)

**Solución:** Implementar eliminación en cascada de aristas relacionadas

`cpp
// Eliminación de todas las referencias a un nodo
for (int i = 0; i < nodos.getTamanio(); i++) {
    // buscar y eliminar aristas entrantes
}
`

#### Error 2: Reconstrucción de Camino BFS
**Problema:** Camino se devolvía en orden inverso (destino a origen)

**Solución:** Invertir lista de camino antes de retornar

`cpp
// Reversión manual del camino obtenido
Lista<int> caminoFinal;
for (int i = camino.getTamanio() - 1; i >= 0; i--) {
    caminoFinal.agregar(camino.obtener(i));
}
`

#### Error 3: Grafo No Dirigido
**Problema:** Conexiones no dirigidas solo agregaban en un sentido

**Solución:** Agregar conexión en ambas direcciones

`cpp
if (!conexion.getDirigida()) {
    // Agregar conexión inversa también
}
`

#### Error 4: Persistencia de Datos
**Problema:** Cargar datos sobreescribía registros previos

**Solución:** Usar getline en lugar de >> para campos con espacios

**Problema:** IDs se reiniciaban al cargar

**Solución:** Sincronizar contadores de IDs al cargar datos

#### Error 5: Historial de Usuario
**Problema:** Pila no mantenía orden correcto al copiar

**Solución:** Implementar constructor de copia especial con buffer temporal

#### Error 6: Búsqueda de Ruta Inexistente
**Problema:** Mensaje de error se mostraba dos veces

**Solución:** Validar antes de intentar reconstruir camino

### 7.2 Validaciones Implementadas
- Verificación de existencia de lugares antes de crear conexiones
- Validación de duplicados antes de crear rutas
- Comprobación de contraseña en autenticación
- Validación de rango de valores (edad, peso, altura)
- Verificación de conectividad antes de crear ruta

---

## 8. PRUEBAS REALIZADAS

### 8.1 Pruebas de Funcionalidad Básica

#### Prueba 1: Creación de Lugares
**Caso:** Crear 3 lugares diferentes
**Procedimiento:**
1. Seleccionar "Crear nuevo lugar"
2. Ingresar datos: Valle de la luna, El alto, Tiwanaku
3. Verificar que aparezcan en lista

**Resultado:** ✓ PASADO
- Lugares creados correctamente
- IDs asignados secuencialmente
- Información almacenada correctamente

#### Prueba 2: Creación de Conexiones
**Caso:** Crear conexión entre dos lugares
**Procedimiento:**
1. Crear 2 lugares (A y B)
2. Crear conexión A→B con distancia 50km, costo 
3. Verificar bidireccionalidad

**Resultado:** ✓ PASADO
- Conexión creada correctamente
- Ambas direcciones establecidas
- Información de distancia y costo almacenada

#### Prueba 3: Búsqueda de Camino BFS
**Caso:** Encontrar ruta entre dos lugares no directamente conectados
**Procedimiento:**
1. Crear 4 lugares en secuencia: A→B→C→D
2. Crear conexiones: A-B, B-C, C-D
3. Buscar ruta de A a D

**Resultado:** ✓ PASADO
- Camino encontrado: A→B→C→D
- Costo total calculado correctamente
- Orden de lugares verificado

#### Prueba 4: Creación de Rutas
**Caso:** Crear ruta automática entre dos puntos
**Procedimiento:**
1. Establecer lugares y conexiones
2. Crear ruta "Ruta Turística 1" entre origen y destino
3. Verificar que ruta contenga todos los lugares

**Resultado:** ✓ PASADO
- Ruta creada automáticamente
- Costo total: suma de conexiones (calculado correctamente)
- Lugares en orden: origen a destino

#### Prueba 5: Gestión de Usuarios
**Caso:** Crear usuario y agregar historial
**Procedimiento:**
1. Crear usuario "Juan" con datos personales
2. Simular visita a 3 rutas
3. Mostrar historial

**Resultado:** ✓ PASADO
- Usuario creado con información personal
- Historial mantiene orden LIFO
- Última ruta visitada es la primera en mostrar

#### Prueba 6: Búsquedas Múltiples
**Caso:** Buscar rutas por criterios diferentes
**Procedimiento:**
1. Crear 5 rutas con diferentes propiedades
2. Buscar por tipo de camino "Montaña"
3. Buscar por dificultad "Alta"
4. Buscar por costo máximo 

**Resultado:** ✓ PASADO
- Filtrado correcto por cada criterio
- No hay falsos positivos
- Todas las rutas coincidentes mostradas

#### Prueba 7: Actualización de Datos
**Caso:** Actualizar información de lugar
**Procedimiento:**
1. Crear lugar "Valle"
2. Actualizar costo de entrada de 30 a 50
3. Verificar cambio

**Resultado:** ✓ PASADO
- Cambios aplicados correctamente
- Datos persistidos
- Información antigua reemplazada

#### Prueba 8: Eliminación de Elementos
**Caso:** Eliminar lugar y verificar cascada
**Procedimiento:**
1. Crear lugar, conexión hacia ese lugar
2. Eliminar lugar
3. Intentar consultar conexión

**Resultado:** ✓ PASADO
- Lugar eliminado
- Conexiones relacionadas removidas
- No hay referencias colgantes

### 8.2 Pruebas de Persistencia

#### Prueba 9: Guardado de Datos
**Caso:** Guardar datos y verificar archivos
**Resultado:** ✓ PASADO
- lugares.txt: contiene 3 lugares
- conexiones.txt: contiene 3 conexiones
- rutas.txt: contiene 2 rutas
- usuarios.txt: contiene 2 usuarios

#### Prueba 10: Carga de Datos
**Caso:** Cargar datos guardados y verificar integridad
**Resultado:** ✓ PASADO
- Todos los datos cargados correctamente
- IDs recuperados
- Relaciones mantenidas

### 8.3 Pruebas de Casos Extremos

#### Prueba 11: Grafo Desconectado
**Caso:** Buscar ruta entre lugares no conectados
**Procedimiento:**
1. Crear dos componentes desconectados
2. Intentar buscar ruta entre ellos

**Resultado:** ✓ PASADO
- Mensaje de error adecuado
- No se crea ruta
- Sistema mantiene estabilidad

#### Prueba 12: Múltiples Rutas
**Caso:** Crear varias rutas y verificar gestión
**Resultado:** ✓ PASADO
- Hasta 10 rutas manejadas correctamente
- Sin degradación de performance
- Búsquedas mantienen velocidad

#### Prueba 13: Caracteres Especiales
**Caso:** Ingresar nombres con acentos y símbolos
**Resultado:** ✓ PASADO
- Acentos preservados correctamente
- Búsquedas funcionan con acentos
- Almacenamiento correcto en archivos

---

## 9. COMPLEJIDAD COMPUTACIONAL

### 9.1 Operaciones en Grafo

| Operación | Complejidad | Notas |
|-----------|------------|-------|
| Agregar Lugar | O(n) | Búsqueda de posición |
| Eliminar Lugar | O(n + m) | n=nodos, m=aristas |
| Agregar Conexión | O(n) | Búsqueda de nodos origen/destino |
| Eliminar Conexión | O(grado) | grado del nodo |
| BFS | O(V + E) | V=vértices, E=aristas |
| Calcular Costo | O(L) | L=lugares en ruta |

### 9.2 Operaciones en Lista Enlazada

| Operación | Complejidad | Notas |
|-----------|------------|-------|
| Agregar al final | O(1) amortizado | Si tenemos puntero al final |
| Agregar en posición | O(i) | i=posición |
| Obtener elemento | O(i) | Búsqueda lineal |
| Eliminar elemento | O(i) | Búsqueda + eliminación |
| Modificar elemento | O(i) | Búsqueda |

### 9.3 Operaciones en Estructuras Especializadas

| Estructura | Operación | Complejidad |
|-----------|-----------|------------|
| Pila | push/pop | O(1) |
| Cola | encolar/desencolar | O(1) |
| BST | Buscar/Insertar | O(log n) promedio |
| BST | Buscar/Insertar | O(n) peor caso |

---

## 10. MEJORAS FUTURAS PROPUESTAS

1. **Optimización de BFS:**
   - Implementar algoritmo de Dijkstra para camino de menor costo
   - A* para búsqueda heurística

2. **Índices Adicionales:**
   - BST para búsqueda rápida por tipo de lugar
   - Hash table para acceso O(1) por ID

3. **Análisis de Grafos:**
   - Componentes conexas
   - Ciclos en el grafo
   - Distancias entre todos los pares (Floyd-Warshall)

4. **Interfaz Mejorada:**
   - Visualización gráfica del grafo
   - Mapas interactivos
   - Estadísticas de uso

5. **Base de Datos:**
   - Migrar a SQLite o MySQL
   - Queries más complejas
   - Mejor manejo de concurrencia

6. **Validaciones Avanzadas:**
   - Verificación de integridad referencial
   - Transacciones
   - Auditoría de cambios

---

## 11. CONCLUSIONES

El proyecto "Sistema de Gestión de Rutas Turísticas" demuestra la aplicación práctica de múltiples estructuras de datos fundamental:

- **Lista Enlazada:** Base de almacenamiento dinámico
- **Pila:** Control de historial en orden LIFO
- **Cola:** Implementación eficiente de BFS
- **Árbol Binario:** Búsquedas rápidas indexadas
- **Grafo:** Modelado de red de lugares y conexiones

El sistema es completamente funcional y ha pasado todas las pruebas. Maneja correctamente:
- Creación y gestión de entidades
- Búsqueda de rutas automática
- Persistencia de datos
- Validación de integridad
- Manejo de casos extremos

El código es modular, extensible y demuestra buenas prácticas de programación en C++.