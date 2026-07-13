# Heurística de Penalización por Descarte Crítico (HPDC)

Programa en C++ para obtener una Solución Básica Factible en problemas de transporte, mediante una heurística de inicialización propia que combina las lógicas del método de Vogel y el método de Russell.

**Autores:**
- Anderson Leonardo Flores Macedo
- Dayvid Junior Suaquita Ccanccapa
- Gabriel Anderson Ramos Jahuira
- Yarin Nilo Laqui Huilahuaña

## Descripción

Los métodos clásicos de inicialización (Esquina Noroeste, Costo Mínimo) toman decisiones locales sin considerar el impacto futuro de descartar una celda. HPDC calcula, para cada celda transitable, la penalización económica que se produciría si esa celda se descartara en la iteración actual, y asigna recursos a la celda más crítica.

El indicador **Score** se calcula así:

```
Score(i,j) = (Cmin2_fila − Costo_actual) + (Cmin2_columna − Costo_actual)
```

Donde:
- `Cmin2_fila`: segundo costo más bajo disponible en la fila `i`.
- `Cmin2_columna`: segundo costo más bajo disponible en la columna `j`.

En cada iteración se asigna volumen a la celda con mayor Score. Los empates se rompen eligiendo la celda de menor costo actual.

## Requisitos

- Compilador de C++ (g++, clang, MSVC, etc.)
- Sistema operativo Windows, Linux o macOS
- No se requieren bibliotecas externas

## Compilación y ejecución

```bash
g++ -o hpdc HPDC.cpp
./hpdc
```

En Windows con MinGW:

```bash
g++ -o hpdc.exe HPDC.cpp
hpdc.exe
```

## Uso

El programa solicita los datos en tres fases secuenciales:

1. **Configuración inicial**: número de orígenes (filas) y destinos (columnas).
2. **Matriz de costos**: costo unitario de transporte para cada par origen-destino, ingresado fila por fila.
3. **Oferta y demanda**: oferta disponible por origen y demanda requerida por destino.

> ⚠️ El problema debe estar **balanceado**: la suma de las ofertas debe ser igual a la suma de las demandas. Esto es responsabilidad del usuario; el programa no lo valida.

### Ejemplo de ejecución

```
--- CONFIGURACION INICIAL ---
Ingrese la cantidad de origenes, filas: 3
Ingrese la cantidad de destinos, columnas: 3

--- INGRESO DE MATRIZ DE COSTOS ---
Costo Unitario [1][1]: 4
Costo Unitario [1][2]: 6
Costo Unitario [1][3]: 8
Costo Unitario [2][1]: 2
Costo Unitario [2][2]: 5
Costo Unitario [2][3]: 9
Costo Unitario [3][1]: 3
Costo Unitario [3][2]: 7
Costo Unitario [3][3]: 2

--- INGRESO DE OFERTA ---
Oferta Origen 1: 40
Oferta Origen 2: 50
Oferta Origen 3: 60

--- INGRESO DE DEMANDA ---
Demanda Destino 1: 30
Demanda Destino 2: 80
Demanda Destino 3: 40

============================================
MATRIZ DE ASIGNACION
============================================
0	40	0
30	20	0
0	20	40
```

## Interpretación de resultados

La matriz impresa muestra las cantidades enviadas desde cada origen hacia cada destino; las celdas en 0 indican rutas no utilizadas.

Para verificar la estabilidad del modelo se aplica la regla de no degeneración:

```
(filas + columnas) − 1 = número de celdas con asignación > 0
```

En el ejemplo anterior: (3 + 3) − 1 = 5, que coincide con las 5 celdas asignadas.

## Estructura del código

| Función | Descripción |
|---|---|
| `ingresarDatos` | Reserva memoria dinámica y solicita dimensiones, costos, oferta y demanda. |
| `obtenerSegundoMinimo` | Recorre un arreglo filtrando elementos inactivos y retorna el segundo valor más bajo. |
| `ejecutarHPDC` | Núcleo del algoritmo: calcula los Scores, resuelve empates y realiza las asignaciones. |
| `mostrarResultados` | Imprime la matriz de asignación final. |
| `liberarMemoria` | Libera toda la memoria reservada dinámicamente. |

### Estructuras de datos

- `costos`: matriz de costos unitarios (inmutable durante la ejecución).
- `asignacion`: matriz de volúmenes asignados, inicializada en ceros.
- `fila_activa` / `col_activa`: arreglos booleanos que marcan filas/columnas ya agotadas, evitando que la heurística las vuelva a evaluar.

Ambas matrices (`costos` y `asignacion`) se construyen dinámicamente en el heap mediante punteros dobles (`int **`), ya que las dimensiones no se conocen en tiempo de compilación.

## Complejidad y notas

- Cada iteración recorre todas las filas y columnas activas para recalcular Scores, con un costo adicional por el cálculo del segundo mínimo en filas y columnas.
- El programa realiza como máximo `filas + columnas − 1` asignaciones antes de balancear por completo el problema.

## Licencia

Proyecto académico, de uso libre para fines educativos.
