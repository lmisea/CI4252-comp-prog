# CI4252 — Programación Competitiva

**Luis Isea — 19-10175**
Universidad Simón Bolívar · Soluciones y prácticas en **C++17**.

Repositorio para organizar los ejercicios de la electiva, documentar las estrategias utilizadas y probar cada solución antes de enviarla a los jueces en línea.

## Tareas

| Tarea                         | Estado                           | Problemas                                                                                                                                                                                                                   |
| ----------------------------- | -------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [Tarea 2](tarea-02/README.md) | ✅ 4/4 aceptados en Codeforces    | [1230B](https://codeforces.com/contest/1230/problem/B) · [985C](https://codeforces.com/contest/985/problem/C) · [492C](https://codeforces.com/contest/492/problem/C) · [101A](https://codeforces.com/contest/101/problem/A) |
| [Tarea 3](tarea-03/README.md) | ✅ 3/3 enfoques aceptados en SPOJ | [ANARC09A — Seinfeld](https://www.spoj.com/problems/ANARC09A/): Greedy, DP Bottom-Up y DP Top-Down                                                                                                                          |
| [Tarea 4](tarea-04/README.md) | ✅ 2/2 aceptados                  | [UVa 10104 — Euclid Problem](https://vjudge.net/problem/UVA-10104) (VJudge) · [PRIME1 — Prime Generator](https://www.spoj.com/problems/PRIME1/) (SPOJ)                                                                      |
| [Tarea 5](tarea-05/README.md) | ✅ 1/1 aceptado en SPOJ           | [POLYMUL — Polynomial Multiplication](https://www.spoj.com/problems/POLYMUL/) (SPOJ), usando FFT                                                                                                                            |
| [Tarea 6](tarea-06/README.md) | ✅ 2/2 enfoques aceptados en SPOJ | [QTREE — Query on a tree](https://www.spoj.com/problems/QTREE/): BFS con descomposición por raíz cuadrada y HLD ponderada propuesta por un LLM                                                                              |

## Estructura del repositorio

```text
CI4252-comp-prog/
├── Makefile
├── README.md
├── plantillas/
│   └── main.cpp
├── tarea-02/
│   ├── README.md
│   ├── problema-01/
│   │   ├── main.cpp
│   │   └── tests/ (01.in, 01.out, ...)
│   ├── problema-02/
│   ├── problema-03/
│   └── problema-04/
├── tarea-03/
│   ├── README.md
│   ├── Makefile
│   ├── bottom_up.cpp
│   ├── top_down.cpp
│   ├── greedy.cpp
│   └── tests/ (01.in, 01.out, ...)
├── tarea-04/
│   ├── README.md
│   ├── problema-01/
│   │   ├── main.cpp
│   │   └── tests/ (01.in, 01.out, ...)
│   └── problema-02/
│       ├── main.cpp
│       └── tests/ (01.in, 01.out, ...)
├── tarea-05/
│   ├── README.md
│   └── problema-01/
│       ├── main.cpp
│       └── tests/ (01.in, 01.out, ... hasta 15)
└── tarea-06/
    ├── README.md
    ├── conversacion-llm.txt
    ├── intentos/
    │   └── bfs_tle.cpp
    ├── problema-01/
    │   ├── main.cpp
    │   └── tests/ (01.in, 01.out, ... hasta 15)
    └── problema-01-llm/
        ├── main.cpp
        └── tests/ (01.in, 01.out, ... hasta 15)
```

En las **Tareas 2, 4 y 5**, cada carpeta `problema-XX/` contiene su solución en `main.cpp` y casos de prueba en `tests/`. Los pares `01.in`/`01.out`, `02.in`/`02.out`, etc. representan entradas y salidas esperadas.

En la **Tarea 3**, el mismo problema se resuelve con tres enfoques independientes. Los programas comparten `tarea-03/tests/` y se compilan con un Makefile propio.

En la **Tarea 6**, se conserva el intento inicial con TLE en `intentos/`, la solución aceptada por bloques en `problema-01/` y la alternativa del LLM en `problema-01-llm/`. Ambas soluciones aceptadas tienen los mismos 15 casos de prueba. El README de la tarea documenta la comparación y los aprendizajes, y `conversacion-llm.txt` contiene la transcripción de la interacción con el LLM.

`plantillas/main.cpp` sirve para iniciar nuevos ejercicios. Las carpetas `build/` contienen ejecutables temporales y no se suben a Git.

## Requisitos en CachyOS (basado en Arch Linux)

```bash
sudo pacman -S --needed gcc make git unzip
```

## Compilar y probar — Tareas 2, 4, 5 y 6

Ejecutar desde la raíz del repositorio, cambiando `P` por la ruta del problema:

```bash
# Ejemplo: Tarea 2
make build P=tarea-02/problema-01
make test  P=tarea-02/problema-01
make run  P=tarea-02/problema-01

# Problema 1 de la Tarea 4 (UVa 10104)
make build P=tarea-04/problema-01
make test  P=tarea-04/problema-01

# Problema 2 de la Tarea 4 (SPOJ PRIME1)
make build P=tarea-04/problema-02
make test  P=tarea-04/problema-02

# Tarea 5 (SPOJ POLYMUL, solución FFT aceptada)
make build P=tarea-05/problema-01
make test  P=tarea-05/problema-01
make run  P=tarea-05/problema-01

# Tarea 6 (SPOJ QTREE, BFS con bloques)
make build P=tarea-06/problema-01
make test  P=tarea-06/problema-01

# Tarea 6 (SPOJ QTREE, HLD ponderada propuesta por el LLM)
make build P=tarea-06/problema-01-llm
make test  P=tarea-06/problema-01-llm

# Limpiar ejecutables del Makefile principal
make clean
```

Para ejecutar manualmente un caso concreto, después de compilar:

```bash
./build/tarea-04_problema-01 < tarea-04/problema-01/tests/01.in
./build/tarea-04_problema-02 < tarea-04/problema-02/tests/01.in
./build/tarea-05_problema-01 < tarea-05/problema-01/tests/01.in
./build/tarea-06_problema-01 < tarea-06/problema-01/tests/01.in
./build/tarea-06_problema-01-llm < tarea-06/problema-01-llm/tests/01.in
```

## Compilar y probar — Tarea 3

Desde la raíz del repositorio:

```bash
make -C tarea-03 all              # Compilar los tres enfoques
make -C tarea-03 test-bottom_up   # Probar DP Bottom-Up
make -C tarea-03 test-top_down    # Probar DP Top-Down
make -C tarea-03 test-greedy      # Probar Greedy
make -C tarea-03 test             # Probar los tres enfoques
make -C tarea-03 clean            # Eliminar ejecutables
```

Para ejecutar manualmente uno de los enfoques:

```bash
make -C tarea-03 all
./tarea-03/build/greedy < tarea-03/tests/01.in
```

También puedes sustituir `greedy` por `bottom_up` o `top_down`.

Las pruebas comparan las salidas con los archivos `.out` correspondientes. Los espacios y saltos de línea pueden influir en la comparación. Algunos problemas admiten varias salidas válidas; en esos casos, la comparación textual no sustituye al veredicto del juez.

Cada solución terminada incluye comentarios sobre su idea, justificación y complejidad. Los detalles y enlaces de los envíos aceptados están en el README de cada tarea.

La **Tarea 5** utiliza una FFT recursiva para multiplicar polinomios en `O(n log n)`. Superó **15/15 pruebas locales** y obtuvo **Accepted en SPOJ** el 16 de noviembre de 2026 (envío [`36088012`](https://www.spoj.com/status/POLYMUL,lmisea/): 0.25 s, 3.3 MB).

La **Tarea 6** resuelve QTREE mediante dos enfoques aceptados en SPOJ el 13 de diciembre de 2026. El primero utiliza BFS y descomposición por raíz cuadrada, incorporada con apoyo de un LLM tras un intento inicial con TLE (envío `36151328`). El segundo emplea Heavy-Light Decomposition (HLD) ponderada, propuesta en una conversación independiente con el LLM. Ambos superaron **15/15 pruebas locales** cada uno.

| Enfoque             | Envío en SPOJ                                           | Tiempo | Memoria |
| ------------------- | ------------------------------------------------------- | -----: | ------: |
| BFS con bloques     | [`36151340`](https://www.spoj.com/status/QTREE,lmisea/) | 0.57 s |  1.6 MB |
| HLD ponderada (LLM) | [`36151364`](https://www.spoj.com/status/QTREE,lmisea/) | 0.27 s |  1.4 MB |

La alternativa del LLM redujo el tiempo observado en el juez en **52.63 %** y la memoria reportada en **12.5 %**. Los detalles de la implementación, la comparación de complejidades y los aprendizajes están en el [README de la Tarea 6](tarea-06/README.md), junto con la [conversación con el LLM](tarea-06/conversacion-llm.txt).
