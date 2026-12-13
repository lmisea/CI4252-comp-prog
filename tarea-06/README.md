# Tarea 6 — QTREE: Query on a tree

**Luis Isea — 19-10175** · CI4252 — Programación Competitiva

Problema: [QTREE (SPOJ)](https://www.spoj.com/problems/QTREE/)
Estado: primer enfoque aceptado en SPOJ; segundo enfoque con LLM pendiente.

## Enunciado resumido

Dado un árbol no dirigido con aristas numeradas según su orden de entrada (1 a N-1), procesar dos operaciones:

- `CHANGE i ti`: modificar el costo de la arista i a ti.
- `QUERY a b`: imprimir el costo máximo de una arista en el camino único entre a y b.

Cada caso termina con `DONE`. Se reciben hasta 20 casos, N ≤ 10000, costo de arista inicial ≤ 1000000 y límite de tiempo de 1 segundo. La lectura con `cin >>` ignora las líneas en blanco.

## Primer enfoque: BFS y recorrido de ancestros

Mi idea inicial fue aprovechar que la topología del árbol no cambia, aunque los pesos de las aristas sí puedan cambiar. En lugar de almacenar todos los caminos o sus máximos, utilicé un BFS desde la raíz para guardar el padre, la profundidad y el identificador de la arista que conecta cada nodo con su padre.

Para `QUERY`, primero igualaba las profundidades de ambos nodos y luego subía hasta su ancestro común, actualizando el máximo con los pesos vigentes. Para `CHANGE`, bastaba con modificar el peso por su identificador. Esta primera implementación pasó los 15 tests locales, pero obtuvo **Time Limit Exceeded** en SPOJ: en un árbol lineal podía recorrer hasta N-1 aristas por consulta.

## Mejora del primer enfoque: descomposición por raíz cuadrada

Con apoyo del LLM, mantuve el BFS, los padres, las profundidades y los identificadores de aristas, pero incorporé saltos por bloques de tamaño aproximado √N. La solución marca nodos de abajo hacia arriba y almacena, para cada nodo no marcado, su ancestro marcado más cercano y el peso máximo hasta él.

- `QUERY`: mientras los nodos pertenezcan a bloques distintos, se salta hacia la marca más profunda o se sube una arista si ya se está en ella. Cuando ambos están en el mismo bloque, se recorre el tramo restante mediante los padres.
- `CHANGE`: actualiza el costo de la arista y, si su nodo hijo no está marcado, recalcula los máximos de los descendientes afectados dentro del bloque. Los cambios que conectan un nodo marcado con su padre se consultan directamente al atravesar esa arista.

Esta mejora conserva la idea inicial de consultar el camino mediante ancestros, pero evita recorrerlo arista por arista cuando es posible. Obtuvo **Accepted** en SPOJ.

| Operación          | BFS original | BFS con bloques |
| ------------------ | ------------ | --------------- |
| Preprocesamiento   | O(N)         | O(N)            |
| QUERY (peor caso)  | O(N)         | O(√N)           |
| CHANGE (peor caso) | O(1)         | O(√N)           |
| Memoria auxiliar   | O(N)         | O(N)            |

## Resultados en SPOJ

| Versión                     | Envío     | Veredicto           | Tiempo | Memoria |
| --------------------------- | --------- | ------------------- | ------ | ------- |
| BFS y ancestros             | 36151328  | Time Limit Exceeded | —      | 3.1 MB  |
| BFS con bloques             | 36151340  | Accepted            | 0.57 s | 1.6 MB  |
| Enfoque alternativo del LLM | Pendiente | Pendiente           | —      | —       |

Los dos envíos se realizaron el 13 de diciembre de 2026. Los resultados corresponden al juez, no a estimaciones locales.

## Segundo enfoque: solución alternativa propuesta por un LLM

Se realizará una conversación independiente con el LLM, proporcionándole la solución aceptada como referencia y solicitando un enfoque distinto que busque mejorar su eficiencia. La implementación se guardará en `problema-01-llm/main.cpp`, sin modificar la solución aceptada de `problema-01/main.cpp`.

Quedan pendientes la implementación alternativa, su evaluación con los mismos tests y SPOJ, el registro de la conversación real y la explicación de los aprendizajes derivados de esa interacción.

## Organización de archivos

```text
tarea-06/
├── README.md
├── intentos/
│   └── bfs_tle.cpp
├── problema-01/
│   ├── main.cpp          # BFS con bloques: Accepted
│   └── tests/            # 15 pares de pruebas
└── problema-01-llm/
    ├── main.cpp          # Plantilla provisional
    └── tests/            # Los mismos 15 pares de pruebas
```

## Compilación y pruebas

Desde la raíz del repositorio:

```bash
make build P=tarea-06/problema-01
make test P=tarea-06/problema-01
make run P=tarea-06/problema-01
```

Para la segunda versión, una vez sustituida la plantilla por el código del LLM:

```bash
make build P=tarea-06/problema-01-llm
make test P=tarea-06/problema-01-llm
make run P=tarea-06/problema-01-llm
```

La solución aceptada se conserva en `problema-01`. La carpeta `problema-01-llm` contiene una plantilla provisional y copias idénticas de las pruebas para permitir una comparación justa. No se debe considerar resuelta la segunda versión hasta implementarla y evaluarla.

## Pruebas locales

Las salidas esperadas se calcularon mediante un recorrido directo del árbol para cada consulta, aplicando cada actualización en orden. Se usa una semilla fija para los datos aleatorios. No son los tests privados de SPOJ.

| Caso               | Cobertura                                                     |
| ------------------ | ------------------------------------------------------------- |
| `01.in` / `01.out` | Ejemplo oficial                                               |
| `02.in` / `02.out` | Dos nodos; actualizaciones repetidas y consulta inversa       |
| `03.in` / `03.out` | Cadena corta; maximo interior y disminucion                   |
| `04.in` / `04.out` | Estrella; caminos entre hojas y raiz                          |
| `05.in` / `05.out` | Arbol ramificado; LCA interno, raiz y ancestro                |
| `06.in` / `06.out` | Indices de aristas desordenados y extremos invertidos         |
| `07.in` / `07.out` | Pesos iguales; empates al actualizar                          |
| `08.in` / `08.out` | Limites de pesos positivos y cambios consecutivos             |
| `09.in` / `09.out` | Multiples casos; reinicio de estructuras y caso sin consultas |
| `10.in` / `10.out` | Arbol aleatorio pequeno                                       |
| `11.in` / `11.out` | Arbol balanceado de 127 nodos                                 |
| `12.in` / `12.out` | Arbol aleatorio de 1000 nodos                                 |
| `13.in` / `13.out` | Cadena de 10000 nodos; caminos largos                         |
| `14.in` / `14.out` | Estrella de 10000 nodos; muchas ramas                         |
| `15.in` / `15.out` | 20 casos; arboles variados, incluido uno de 10000 nodos       |
