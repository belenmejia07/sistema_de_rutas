#!/usr/bin/env python3
# -*- coding: utf-8 -*-

from pptx import Presentation
from pptx.util import Inches, Pt
from pptx.enum.text import PP_ALIGN
from pptx.dml.color import RGBColor

# Crear presentación
prs = Presentation()
prs.slide_width = Inches(10)
prs.slide_height = Inches(7.5)

# Definir colores
color_titulo = RGBColor(25, 118, 210)  # Azul
color_subtitulo = RGBColor(56, 142, 60)  # Verde
color_fondo_titulo = RGBColor(230, 240, 250)  # Azul claro

def agregar_slide_titulo(titulo, subtitulo=""):
    """Agregar slide de título"""
    slide = prs.slides.add_slide(prs.slide_layouts[6])  # Blank layout
    background = slide.background
    fill = background.fill
    fill.solid()
    fill.fore_color.rgb = color_fondo_titulo
    
    # Título
    txBox = slide.shapes.add_textbox(Inches(0.5), Inches(2.5), Inches(9), Inches(1.5))
    tf = txBox.text_frame
    tf.word_wrap = True
    p = tf.paragraphs[0]
    p.text = titulo
    p.font.size = Pt(54)
    p.font.bold = True
    p.font.color.rgb = color_titulo
    p.alignment = PP_ALIGN.CENTER
    
    # Subtítulo
    if subtitulo:
        txBox2 = slide.shapes.add_textbox(Inches(0.5), Inches(4.2), Inches(9), Inches(1))
        tf2 = txBox2.text_frame
        tf2.word_wrap = True
        p2 = tf2.paragraphs[0]
        p2.text = subtitulo
        p2.font.size = Pt(28)
        p2.font.color.rgb = color_subtitulo
        p2.alignment = PP_ALIGN.CENTER

def agregar_slide_contenido(titulo, contenido_items):
    """Agregar slide con contenido"""
    slide = prs.slides.add_slide(prs.slide_layouts[6])  # Blank layout
    
    # Título
    txBox_titulo = slide.shapes.add_textbox(Inches(0.5), Inches(0.5), Inches(9), Inches(0.8))
    tf_titulo = txBox_titulo.text_frame
    p_titulo = tf_titulo.paragraphs[0]
    p_titulo.text = titulo
    p_titulo.font.size = Pt(40)
    p_titulo.font.bold = True
    p_titulo.font.color.rgb = color_titulo
    
    # Contenido
    txBox = slide.shapes.add_textbox(Inches(0.8), Inches(1.5), Inches(8.4), Inches(5.5))
    tf = txBox.text_frame
    tf.word_wrap = True
    
    for i, item in enumerate(contenido_items):
        if i > 0:
            tf.add_paragraph()
        p = tf.paragraphs[i]
        p.text = item
        p.font.size = Pt(18)
        p.font.color.rgb = RGBColor(0, 0, 0)
        p.space_before = Pt(6)
        p.space_after = Pt(6)
        p.level = 0

# ==================== SLIDES ====================

# 1. PORTADA
agregar_slide_titulo(
    "SISTEMA DE GESTIÓN\nDE RUTAS TURÍSTICAS",
    "Proyecto Final - Estructura de Datos"
)

# 2. INFORMACIÓN INSTITUCIONAL
slide = prs.slides.add_slide(prs.slide_layouts[6])
txBox_titulo = slide.shapes.add_textbox(Inches(0.5), Inches(0.5), Inches(9), Inches(0.8))
tf_titulo = txBox_titulo.text_frame
p_titulo = tf_titulo.paragraphs[0]
p_titulo.text = "Información del Proyecto"
p_titulo.font.size = Pt(40)
p_titulo.font.bold = True
p_titulo.font.color.rgb = color_titulo

txBox = slide.shapes.add_textbox(Inches(1), Inches(1.8), Inches(8), Inches(5))
tf = txBox.text_frame
tf.word_wrap = True

datos = [
    "Universidad Católica Boliviana \"San Pablo\"",
    "Facultad de Ingeniería - Carrera Informática",
    "",
    "Materia: Estructura de Datos",
    "Semestre: 3ro",
    "",
    "Versión: 1.0",
    "Año: 2024"
]

for i, dato in enumerate(datos):
    if i > 0:
        tf.add_paragraph()
    p = tf.paragraphs[i]
    p.text = dato
    p.font.size = Pt(20)
    p.font.color.rgb = RGBColor(0, 0, 0)
    p.space_before = Pt(8)

# 3. PROBLEMA QUE SOLUCIONA
agregar_slide_contenido(
    "Problema que Soluciona",
    [
        "✓ Gestión de múltiples destinos turísticos con información detallada",
        "",
        "✓ Conectividad compleja entre lugares con múltiples parámetros",
        "",
        "✓ Búsqueda eficiente de rutas óptimas entre dos puntos",
        "",
        "✓ Administración de usuarios con historial personalizado",
        "",
        "✓ Persistencia de datos en archivos para coherencia del sistema"
    ]
)

# 4. PRINCIPALES FUNCIONALIDADES - PARTE 1
agregar_slide_contenido(
    "Funcionalidades: Gestión",
    [
        "🏔️ LUGARES: Crear, leer, actualizar, eliminar",
        "",
        "🛣️ CONEXIONES: Establecer caminos entre lugares",
        "",
        "🗺️ RUTAS: Crear automáticas usando algoritmos de búsqueda",
        "",
        "👤 USUARIOS: Perfiles, autenticación, historial"
    ]
)

# 5. PRINCIPALES FUNCIONALIDADES - PARTE 2
agregar_slide_contenido(
    "Funcionalidades: Búsqueda",
    [
        "🔍 Búsqueda por nombre de ruta",
        "",
        "🔍 Búsqueda por tipo de camino (Asfalto, Tierra, Montaña)",
        "",
        "🔍 Búsqueda por dificultad (Baja, Media, Alta)",
        "",
        "🔍 Búsqueda por rango de costo",
        "",
        "🔍 Búsqueda por transabilidad"
    ]
)

# 6. ESTRUCTURA DE DATOS - PARTE 1
agregar_slide_contenido(
    "Estructuras de Datos: Fundamentales",
    [
        "📋 LISTA ENLAZADA: Almacenamiento dinámico con nodos",
        "",
        "📚 PILA (LIFO): Historial de usuarios (Last In First Out)",
        "",
        "🎪 COLA (FIFO): Algoritmo BFS (First In First Out)",
        "",
        "🌳 ÁRBOL BINARIO: Búsqueda indexada por nombre"
    ]
)

# 7. ESTRUCTURA DE DATOS - PARTE 2
agregar_slide_contenido(
    "Estructuras de Datos: Grafo",
    [
        "🕸️ GRAFO con Lista de Adyacencia",
        "",
        "  • Cada NODO = Lugar turístico",
        "  • Cada ARISTA = Conexión entre lugares",
        "",
        "  • Soporta grafos dirigidos y no dirigidos",
        "",
        "  • Algoritmo BFS integrado para búsqueda de caminos",
        "",
        "  • Eficiente en memoria para grafos dispersos"
    ]
)

# 8. ARQUITECTURA DEL PROYECTO
slide = prs.slides.add_slide(prs.slide_layouts[6])
txBox_titulo = slide.shapes.add_textbox(Inches(0.5), Inches(0.5), Inches(9), Inches(0.8))
tf_titulo = txBox_titulo.text_frame
p_titulo = tf_titulo.paragraphs[0]
p_titulo.text = "Arquitectura del Proyecto"
p_titulo.font.size = Pt(40)
p_titulo.font.bold = True
p_titulo.font.color.rgb = color_titulo

txBox = slide.shapes.add_textbox(Inches(0.8), Inches(1.5), Inches(8.4), Inches(5.5))
tf = txBox.text_frame
tf.word_wrap = True

arquitectura = [
    "📂 ESTRUCTURAS/: Lista, Pila, Cola, BST",
    "📂 MODELOS/: Lugar, Conexion, Ruta, Usuario",
    "📂 GRAFO/: Grafo con lista de adyacencia",
    "📂 GESTORES/: CRUD para cada entidad",
    "📂 UTILS/: Menu e Interfaz, Persistencia",
    "📂 DATA/: Archivos de datos (lugares, conexiones, rutas, usuarios)"
]

for i, item in enumerate(arquitectura):
    if i > 0:
        tf.add_paragraph()
    p = tf.paragraphs[i]
    p.text = item
    p.font.size = Pt(20)
    p.font.color.rgb = RGBColor(0, 0, 0)
    p.space_before = Pt(10)

# 9. CLASES MODELO - PARTE 1
agregar_slide_contenido(
    "Clases Modelo: Lugar y Conexión",
    [
        "📍 LUGAR:",
        "  • id, nombre, tipo, altitud, horario, costo",
        "  • afluencia humana/animal, estado",
        "",
        "🔗 CONEXIÓN:",
        "  • origen, destino, distancia, costo",
        "  • accesibilidad, tipo camino, dificultad",
        "  • Soporta aristas dirigidas/no dirigidas"
    ]
)

# 10. CLASES MODELO - PARTE 2
agregar_slide_contenido(
    "Clases Modelo: Ruta y Usuario",
    [
        "🗺️ RUTA:",
        "  • nombre, estado, tipo camino, dificultad",
        "  • Lista de lugares que la componen",
        "  • Costo total calculado automáticamente",
        "",
        "👤 USUARIO:",
        "  • Datos personales (edad, peso, altura)",
        "  • Pila de historial de rutas",
        "  • Lista de rutas favoritas"
    ]
)

# 11. ALGORITMOS UTILIZADOS
agregar_slide_contenido(
    "Algoritmos Utilizados",
    [
        "🔎 BFS (Breadth-First Search):",
        "  • Encuentra camino más corto entre dos lugares",
        "  • Complejidad: O(V + E)",
        "",
        "📊 Búsquedas por Criterios:",
        "  • Búsqueda lineal con filtros O(n)",
        "",
        "💰 Cálculo de Costos:",
        "  • Suma de costos de todas las conexiones"
    ]
)

# 12. ERRORES CORREGIDOS - PARTE 1
agregar_slide_contenido(
    "Errores Encontrados y Corregidos (1/2)",
    [
        "❌ Error 1: Eliminación de lugar incompleta",
        "✓ Solución: Cascada de eliminación de aristas",
        "",
        "❌ Error 2: Camino BFS en orden inverso",
        "✓ Solución: Inversión de lista antes de retornar",
        "",
        "❌ Error 3: Grafo no dirigido unidireccional",
        "✓ Solución: Agregar conexión en ambas direcciones"
    ]
)

# 13. ERRORES CORREGIDOS - PARTE 2
agregar_slide_contenido(
    "Errores Encontrados y Corregidos (2/2)",
    [
        "❌ Error 4: Persistencia sobrescribe datos",
        "✓ Solución: getline para campos con espacios",
        "",
        "❌ Error 5: Historial no mantiene orden",
        "✓ Solución: Constructor de copia especial",
        "",
        "❌ Error 6: Mensajes de error duplicados",
        "✓ Solución: Validación previa de conectividad"
    ]
)

# 14. PRUEBAS REALIZADAS - PARTE 1
agregar_slide_contenido(
    "Pruebas Realizadas (1/3)",
    [
        "✓ Prueba 1: Creación de lugares - PASADO",
        "✓ Prueba 2: Creación de conexiones - PASADO",
        "✓ Prueba 3: Búsqueda de camino BFS - PASADO",
        "✓ Prueba 4: Creación de rutas automáticas - PASADO",
        "✓ Prueba 5: Gestión de usuarios - PASADO"
    ]
)

# 15. PRUEBAS REALIZADAS - PARTE 2
agregar_slide_contenido(
    "Pruebas Realizadas (2/3)",
    [
        "✓ Prueba 6: Búsquedas múltiples - PASADO",
        "✓ Prueba 7: Actualización de datos - PASADO",
        "✓ Prueba 8: Eliminación en cascada - PASADO",
        "✓ Prueba 9: Guardado de datos - PASADO",
        "✓ Prueba 10: Carga de datos - PASADO"
    ]
)

# 16. PRUEBAS REALIZADAS - PARTE 3
agregar_slide_contenido(
    "Pruebas Realizadas (3/3)",
    [
        "✓ Prueba 11: Grafo desconectado - PASADO",
        "✓ Prueba 12: Múltiples rutas - PASADO",
        "✓ Prueba 13: Caracteres especiales - PASADO",
        "",
        "📊 Resultado General: 13/13 PRUEBAS PASADAS ✓"
    ]
)

# 17. COMPLEJIDAD COMPUTACIONAL
slide = prs.slides.add_slide(prs.slide_layouts[6])
txBox_titulo = slide.shapes.add_textbox(Inches(0.5), Inches(0.5), Inches(9), Inches(0.8))
tf_titulo = txBox_titulo.text_frame
p_titulo = tf_titulo.paragraphs[0]
p_titulo.text = "Complejidad Computacional"
p_titulo.font.size = Pt(40)
p_titulo.font.bold = True
p_titulo.font.color.rgb = color_titulo

txBox = slide.shapes.add_textbox(Inches(0.8), Inches(1.5), Inches(8.4), Inches(5.5))
tf = txBox.text_frame
tf.word_wrap = True

complejidad = [
    "🔸 Operaciones Grafo:",
    "  • BFS: O(V + E)",
    "  • Agregar/Eliminar: O(n) a O(n+m)",
    "",
    "🔸 Lista Enlazada: O(1) inserción, O(n) búsqueda",
    "",
    "🔸 Pila/Cola: O(1) push/pop, encolar/desencolar",
    "",
    "🔸 BST: O(log n) promedio, O(n) peor caso"
]

for i, item in enumerate(complejidad):
    if i > 0:
        tf.add_paragraph()
    p = tf.paragraphs[i]
    p.text = item
    p.font.size = Pt(18)
    p.font.color.rgb = RGBColor(0, 0, 0)
    p.space_before = Pt(6)

# 18. MEJORAS FUTURAS
agregar_slide_contenido(
    "Mejoras Futuras Propuestas",
    [
        "🚀 Implementar algoritmo de Dijkstra",
        "",
        "🚀 Agregar índices con tablas hash",
        "",
        "🚀 Análisis de grafos (componentes, ciclos)",
        "",
        "🚀 Visualización gráfica del grafo",
        "",
        "🚀 Migración a base de datos relacional"
    ]
)

# 19. CONCLUSIONES
agregar_slide_contenido(
    "Conclusiones",
    [
        "✓ Sistema completamente funcional y validado",
        "",
        "✓ Aplicación exitosa de 5 estructuras de datos",
        "",
        "✓ Manejo correcto de persistencia de datos",
        "",
        "✓ Código modular, extensible y bien documentado",
        "",
        "✓ Proyecto listo para producción"
    ]
)

# 20. CIERRE
agregar_slide_titulo(
    "¡GRACIAS POR SU ATENCIÓN!",
    "Sistema de Gestión de Rutas Turísticas"
)

# Guardar presentación
output_path = r"C:\Users\as\Desktop\semestre_3_ucb\estructura_de_datos\pro_final\SistemaRutas_6\PRESENTACION.pptx"
prs.save(output_path)
print(f"✓ Presentación creada exitosamente: {output_path}")
