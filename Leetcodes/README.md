# Leetcodes – Samuel Estrella Martínez (A01714991)

Tres problemas de LeetCode resueltos en C++. Cada uno cubre un tipo de solución que pide la rúbrica. Los tres tienen el veredicto **Accepted** en la plataforma, y en cada video se muestra la captura del envío. Los videos se reproducen directamente en esta página.

| Tipo de solución | Problema | Estructura / algoritmo | Casos | Runtime | Memoria | Código | Video |
|---|---|---|---|---|---|---|---|
| Algoritmos de ordenamiento | [56. Merge Intervals](https://leetcode.com/problems/merge-intervals/) | `std::sort` (introsort) + recorrido voraz | 172 / 172 ✅ | 4 ms (mejor que el 88.21 %) | 23.74 MB | [56_Merge_Intervals.cpp](56_Merge_Intervals.cpp) | [▶ Ver video](#1-algoritmos-de-ordenamiento--56-merge-intervals) |
| Estructuras lineales | [155. Min Stack](https://leetcode.com/problems/min-stack/) | Pila (`std::stack`) de pares (valor, mínimo) | 46 / 46 ✅ | 187 ms (mejor que el 72.45 %) | 151.99 MB | [155_Min_Stack.cpp](155_Min_Stack.cpp) | [▶ Ver video](#2-estructuras-lineales--155-min-stack) |
| Estructuras no lineales | [997. Find the Town Judge](https://leetcode.com/problems/find-the-town-judge/) | Grafo dirigido (grados de entrada y salida) | 92 / 92 ✅ | 0 ms (mejor que el 100 %) | 64.98 MB | [997_Find_the_Town_Judge.cpp](997_Find_the_Town_Judge.cpp) | [▶ Ver video](#3-estructuras-no-lineales--997-find-the-town-judge) |

---

## 1. Algoritmos de ordenamiento – 56. Merge Intervals

https://github.com/user-attachments/assets/448532c5-0441-41d0-90bd-28e2a6ecbd51

**Problema.** Dado un arreglo de intervalos cerrados `[start, end]` sin orden, hay que fusionar los que se traslapan y regresar intervalos disjuntos que cubran exactamente los mismos puntos.

**Por qué el algoritmo es adecuado.** Si los intervalos se ordenan por `start`, los que se traslapan quedan contiguos. Con eso basta un solo recorrido, comparando cada intervalo únicamente con el último bloque fusionado. Sin ordenar, habría que comparar todos contra todos, que cuesta O(n²) o más.

**Fundamentos teóricos.**
- **Criterio de traslape:** con `a ≤ c`, `[a,b]` y `[c,d]` se intersecan si y solo si `c ≤ b`.
- **Corrección voraz:** si `c > b`, todos los intervalos siguientes empiezan en un valor `≥ c > b`, así que el bloque queda cerrado de forma definitiva. Se fusiona con `max(b, d)` para cubrir el caso de un intervalo contenido en otro.
- **Ordenamiento:** `std::sort` usa introsort (quicksort + heapsort + insertion sort), que es O(n log n) en el peor caso, la cota inferior para ordenar por comparaciones. Con `vector<int>` la comparación es lexicográfica.

**Complejidad:** tiempo O(n log n) · espacio O(n).

## 2. Estructuras lineales – 155. Min Stack

https://github.com/user-attachments/assets/8d2bc86b-2929-42d0-b9f8-e4c6b477883f

**Problema.** Diseñar una pila con `push`, `pop`, `top` y `getMin`, donde cada operación sea O(1).

**Por qué la estructura es adecuada.** Una pila es LIFO: mientras un elemento sigue en la pila, los que tiene debajo no cambian. Por eso el mínimo desde ese elemento hacia el fondo se calcula una sola vez, en el `push`, y se guarda junto con el elemento.

**Fundamentos teóricos.**
- **Invariante:** el nodo del nivel k guarda `(valor, min(valor₀ … valorₖ))`.
- `push` lo conserva porque calcula `min(value, tope.mínimo)`. `pop` lo conserva porque no toca los niveles de abajo. `getMin` solo lee `tope.mínimo`.
- Es un intercambio entre espacio y tiempo: se guarda un entero extra por elemento para que todas las operaciones sean O(1). `std::stack` es un adaptador sobre `deque`.

**Complejidad:** O(1) por operación · espacio Θ(n).

## 3. Estructuras no lineales – 997. Find the Town Judge

https://github.com/user-attachments/assets/e621f7ac-3e15-4252-b0b5-6d5d180fb20d

**Problema.** Entre `n` personas y pares `[a, b]` ("a confía en b"), hay que encontrar al juez: la persona que no confía en nadie y en quien confían todas las demás. Si no existe, se regresa −1.

**Por qué la estructura es adecuada.** La relación de confianza se modela como un **grafo dirigido** G = (V, E): las personas son los vértices y los pares son las aristas. El juez es el vértice con grado de salida 0 y grado de entrada n − 1. Como solo importan los grados, en lugar de una matriz de adyacencia (Θ(n²)) se usa un arreglo de conteo.

**Fundamentos teóricos.**
- `score(v) = entrada(v) − salida(v)`. Como el grafo es simple, `entrada ≤ n − 1` y `salida ≥ 0`. Por lo tanto `score = n − 1` si y solo si `entrada = n − 1` y `salida = 0`, que es la definición del juez.
- **Unicidad:** para cualquier otra persona p, `score(p) ≤ n − 3`, así que basta con regresar el primero que cumpla la condición.

**Complejidad:** tiempo Θ(n + m) · espacio Θ(n).
