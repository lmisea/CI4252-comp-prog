# Tarea 6 — QTREE: Query on a tree

**Luis Isea — 19-10175** · CI4252 — Programación Competitiva

Problema: [QTREE (SPOJ)](https://www.spoj.com/problems/QTREE/)
Estado: ambos enfoques finales aceptados en SPOJ; 15/15 pruebas locales en cada versión.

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

## Resultados en SPOJ y pruebas locales

| Versión             | Envío    | Veredicto           | Tiempo | Memoria | Tests locales |
| ------------------- | -------- | ------------------- | ------ | ------- | ------------- |
| BFS y ancestros     | 36151328 | Time Limit Exceeded | —      | 3.1 MB  | 15/15         |
| BFS con bloques     | 36151340 | Accepted            | 0.57 s | 1.6 MB  | 15/15         |
| HLD ponderada (LLM) | 36151364 | Accepted            | 0.27 s | 1.4 MB  | 15/15         |

Los tres envíos se realizaron el 13 de diciembre de 2026. Los tiempos y la memoria corresponden a los resultados reportados por SPOJ, no a estimaciones locales. Los tests locales son los mismos para ambas soluciones finales.

## Segundo enfoque: Heavy-Light Decomposition ponderada (LLM)

Después de obtener el Accepted con los bloques, inicié una conversación independiente con ChatGPT. Le proporcioné mi solución aceptada, expliqué cómo había evolucionado desde el BFS original y le pedí que propusiera una estrategia distinta y más eficiente, sin indicarle qué algoritmo debía utilizar.

La propuesta fue una variante ponderada de Heavy-Light Decomposition (HLD, descomposición en cadenas pesadas y ligeras). En vez de utilizar bloques de tamaño aproximado √N o un Segment Tree convencional para las cadenas, construye árboles binarios de máximos balanceados según el peso estructural de los nodos.

### Funcionamiento

1. Un DFS iterativo orienta las aristas desde la raíz y registra el padre, la profundidad y el nodo hijo asociado a cada arista.
2. Se calculan los tamaños de los subárboles de abajo hacia arriba. El hijo con mayor subárbol es el hijo pesado; los demás son ligeros. Las cadenas pesadas se almacenan en posiciones consecutivas.
3. Cada nodo recibe el peso estructural `w(v) = sz(v) - sz(heavy(v))`, que cuenta el propio nodo y sus ramas ligeras. No debe confundirse con el costo de una arista. Se utiliza la mediana ponderada para construir un árbol binario de máximos por cadena.
4. `QUERY` procesa prefijos de las cadenas desde sus extremos, subiendo por el padre del inicio de la cadena más profunda. Cuando ambos nodos están en la misma cadena, consulta el intervalo restante y excluye la arista entrante del ancestro común.
5. `CHANGE` localiza el nodo correspondiente al ID de arista, modifica su costo y actualiza los máximos de sus ancestros en el árbol binario auxiliar. Si un máximo no cambia, puede detener la propagación.

### Justificación de la complejidad

Al atravesar una arista ligera hacia abajo, el tamaño del subárbol se reduce al menos a la mitad. Por eso un camino atraviesa O(log N) cadenas. Con HLD convencional y un Segment Tree, consultar cada cadena puede costar O(log N), lo que da O(log² N) por consulta.

La variante ponderada aprovecha que el peso total de una cadena iniciada en `h` es `sz(h)`. Consultar un prefijo que termina en `v` cuesta O(1 + log(sz(h)/w(v))), porque cada nivel del árbol binario reduce el peso restante al menos a la mitad. Cuando se salta desde una cadena hacia su padre en otra cadena, el peso estructural del nodo de llegada incluye el tamaño de la rama ligera de la que se viene. Así, al sumar los costos de los prefijos en cada lado del camino, los logaritmos quedan acotados por una suma telescópica de O(log N). El intervalo final también cuesta O(log N).

Cada actualización recorre como máximo la altura logarítmica de un árbol binario auxiliar. El preprocesamiento tiene una cota superior O(N log N) en esta implementación por la búsqueda binaria de las medianas ponderadas, y la memoria auxiliar sigue siendo O(N).

## Comparación de los enfoques

| Operación          | BFS original | BFS con bloques | HLD convencional (referencia) | HLD ponderada (LLM) |
| ------------------ | ------------ | --------------- | ----------------------------- | ------------------- |
| Preprocesamiento   | O(N)         | O(N)            | O(N)                          | O(N log N)          |
| QUERY (peor caso)  | O(N)         | O(√N)           | O(log² N)                     | O(log N)            |
| CHANGE (peor caso) | O(1)         | O(√N)           | O(log N)                      | O(log N)            |
| Memoria auxiliar   | O(N)         | O(N)            | O(N)                          | O(N)                |

La HLD convencional se incluye como referencia teórica; no se implementó ni se envió al juez como una versión adicional.

La solución alternativa pasó los mismos 15 tests y obtuvo Accepted en 0.27 s y 1.4 MB. Frente a los 0.57 s y 1.6 MB del enfoque por bloques, el tiempo reportado disminuyó un 52.63 % (aproximadamente 2.11 veces más rápido) y la memoria reportada un 12.5 %. Son comparaciones entre los envíos observados, no un promedio de múltiples ejecuciones. Aunque la HLD ponderada mejora la complejidad de las operaciones respecto a los bloques, no mejora el O(1) de `CHANGE` del BFS original; el beneficio está en acelerar las consultas y equilibrar el costo de ambas operaciones.

## Aprendizajes de la interacción con el LLM

Mi primer aprendizaje fue que no necesitaba guardar todos los caminos del árbol ni sus máximos: como la topología permanece fija, podía reconstruir cualquier camino a partir de los padres y las profundidades. Esto me permitió reutilizar lo aprendido sobre BFS y ancestros durante el curso. Sin embargo, pasar todos los tests locales no garantizaba cumplir el límite de tiempo del juez. El TLE mostró la importancia de considerar los caminos largos y el peor caso, además de la corrección del algoritmo.

Con ayuda del LLM incorporé saltos por bloques de raíz cuadrada. Entendí que podía guardar información de un tramo y reutilizarla en varias consultas, a cambio de recalcular algunos máximos cuando cambiara una arista. Así pasé de una solución intuitiva a una que sí logró el Accepted.

En la conversación independiente aprendí que no todas las descomposiciones del árbol tienen que usar bloques de tamaño fijo. La HLD aprovecha los tamaños de los subárboles para elegir las cadenas y limitar la cantidad de saltos. También comprendí la diferencia entre el costo de una arista y el peso estructural utilizado para balancear los árboles binarios, y cómo excluir la arista entrante del ancestro común al consultar el camino.

Lo que más me aportó la respuesta fue que no se limitó a entregarme un código más rápido. Explicó el procedimiento, las razones de su corrección y las complejidades, incluyendo cómo el balanceo ponderado reduce la consulta de O(log² N) a O(log N). Pude entender intuitivamente por qué debía mejorar y luego comprobarlo ejecutando los mismos tests y enviando el código a SPOJ. La reducción de 0.57 s a 0.27 s fue una confirmación experimental de esa mejora en los envíos realizados.

Finalmente, aprendí a distinguir una solución correcta de una suficientemente eficiente, y a usar un LLM como apoyo para estudiar y comparar enfoques. Conservo las tres implementaciones para mostrar la evolución, incluyendo el intento que no superó el límite de tiempo. La idea de BFS y ancestros surgió de mi razonamiento; la mejora por bloques se desarrolló con apoyo del LLM, y la HLD ponderada fue propuesta por el LLM en la conversación independiente.

## Conversación con el LLM

La interacción de la segunda parte está en [`conversacion-llm.txt`](conversacion-llm.txt). Contiene el prompt utilizado y la respuesta textual proporcionada por el estudiante, conservada tal como fue copiada. Los elementos visuales o interactivos del chat que no están incluidos en la copia no se reconstruyen. El archivo de código entregado por el LLM se conserva sin modificaciones en [`problema-01-llm/main.cpp`](problema-01-llm/main.cpp). Se puede ver aquí la [conversación](https://chatgpt.com/share/6b1eeee4-65c0-83e8-8e3c-54d05c65f383).

## Organización de archivos

```text
tarea-06/
├── README.md
├── conversacion-llm.txt
├── intentos/
│   └── bfs_tle.cpp
├── problema-01/
│   ├── main.cpp          # BFS con bloques: Accepted
│   └── tests/            # 15 pares de pruebas
└── problema-01-llm/
    ├── main.cpp          # HLD ponderada: Accepted
    └── tests/            # Los mismos 15 pares de pruebas
```

## Compilación y pruebas

Desde la raíz del repositorio:

```bash
make build P=tarea-06/problema-01
make test P=tarea-06/problema-01
make run P=tarea-06/problema-01
```

Para la segunda versión:

```bash
make build P=tarea-06/problema-01-llm
make test P=tarea-06/problema-01-llm
make run P=tarea-06/problema-01-llm
```

Las dos soluciones aceptadas se conservan en carpetas independientes, con copias idénticas de las 15 pruebas. Ambas compilan con C++17 y superan los 15 casos locales. El intento original con TLE se conserva en `intentos/bfs_tle.cpp`.

## Pruebas locales

Las salidas esperadas se calcularon mediante un recorrido directo del árbol para cada consulta, aplicando cada actualización en orden. Se usa una semilla fija para los datos aleatorios. No son los tests privados de SPOJ.

| Caso               | Cobertura                                                     |
| ------------------ | ------------------------------------------------------------- |
| `01.in` / `01.out` | Ejemplo oficial                                               |
| `02.in` / `02.out` | Dos nodos; actualizaciones repetidas y consulta inversa       |
| `03.in` / `03.out` | Cadena corta; máximo interior y disminución                   |
| `04.in` / `04.out` | Estrella; caminos entre hojas y raíz                          |
| `05.in` / `05.out` | Árbol ramificado; LCA interno, raíz y ancestro                |
| `06.in` / `06.out` | Índices de aristas desordenados y extremos invertidos         |
| `07.in` / `07.out` | Pesos iguales; empates al actualizar                          |
| `08.in` / `08.out` | Límites de pesos positivos y cambios consecutivos             |
| `09.in` / `09.out` | Múltiples casos; reinicio de estructuras y caso sin consultas |
| `10.in` / `10.out` | Árbol aleatorio pequeño                                       |
| `11.in` / `11.out` | Árbol balanceado de 127 nodos                                 |
| `12.in` / `12.out` | Árbol aleatorio de 1000 nodos                                 |
| `13.in` / `13.out` | Cadena de 10000 nodos; caminos largos                         |
| `14.in` / `14.out` | Estrella de 10000 nodos; muchas ramas                         |
| `15.in` / `15.out` | 20 casos; árboles variados, incluido uno de 10000 nodos       |
