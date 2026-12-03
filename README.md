# Práctica 5: Programación Dinámica

**Institución:** Instituto Politécnico Nacional (IPN) — Escuela Superior de Cómputo (ESCOM)  
**Unidad de Aprendizaje:** Análisis y Diseño de Algoritmos  
**Autor:** Julio Adrian Milan Huidobro  
**Lenguaje:** C (Estándar C99)  

---

## 1. Descripción General

Este repositorio contiene la implementación en lenguaje C y el análisis experimental de cuatro problemas clásicos de optimización combinatoria resueltos bajo tres paradigmas algorítmicos distintos:

1. **Recursividad Ingenua:** Exploración exhaustiva del árbol de decisión mediante invocaciones recursivas directas, sin almacenamiento de estados intermedios.
2. **Memoización (Top-Down):** Enfoque recursivo con almacenamiento en memoria dinámica de los subproblemas resueltos para evitar recálculos redundantes.
3. **Tabulación (Bottom-Up):** Construcción iterativa de la solución desde los casos base hasta el estado objetivo mediante el llenado secuencial de estructuras tabulares.

### Problemas Implementados

* **Problema de la Mochila 0/1 (`src/mochila.c`):** Maximización del valor total de un subconjunto de artículos sin exceder una capacidad máxima $W$.
* **Problema del Cambio de Monedas (`src/cambio.c`):** Determinación del número mínimo de monedas necesarias para conformar un monto exacto $W$ dado un conjunto de denominaciones.
* **Subsecuencia Común Más Larga — LCSq (`src/cadenas.c`):** Cálculo de la longitud máxima de una subsecuencia común (no necesariamente contigua) entre dos cadenas $X$ y $Y$.
* **Subcadena Común Más Larga — LCS (`src/cadenas.c`):** Cálculo de la longitud máxima de una subcadena común contigua entre dos cadenas $X$ y $Y$.

---

## 2. Estructura del Repositorio

```text
Practica5-ProgramacionDinamica/
├── README.md
├── src/
│   ├── mochila.c
│   ├── cambio.c
│   └── cadenas.c
└── reporte/
    └── Reporte_Resultados_Practica5.pdf
```

---

## 3. Requisitos y Compilación

Para reproducir los tiempos de ejecución y el conteo exacto de llamadas recursivas sin alteraciones por optimización del compilador (como eliminación de recursión de cola o desenrollado de ciclos), se recomienda compilar con la bandera `-O0` utilizando GCC (MinGW en Windows o GCC estándar en Linux):

```bash
gcc -std=c99 -O0 -Wall src/mochila.c -o mochila
gcc -std=c99 -O0 -Wall src/cambio.c -o cambio
gcc -std=c99 -O0 -Wall src/cadenas.c -o cadenas
```

### Ejecución

En sistemas Windows:

```cmd
mochila.exe
cambio.exe
cadenas.exe
```

En sistemas Linux o macOS:

```bash
./mochila
./cambio
./cadenas
```

---

## 4. Diseño de Casos de Prueba

Cada archivo fuente integra una batería automatizada de pruebas que evalúa la optimalidad global frente a estrategias voraces (*Greedy*), el comportamiento ante casos borde y la escalabilidad computacional:

* **Mochila 0/1:**
  * *Caso 1 (Optimalidad Anti-Greedy):* $n = 3, W = 10$. Demuestra que la selección voraz por densidad valor/peso obtiene un valor subóptimo ($30$), mientras que Programación Dinámica alcanza el óptimo global ($48$).
  * *Caso 2 (Eficiencia Media):* $n = 28, W = 60$. Contrasta la explosión exponencial $O(2^{28})$ de la recursión ingenua ($149,572,136$ llamadas) frente a la poda por memoización ($2,474$ llamadas).
  * *Caso 3 (Escala Grande):* $n = 500, W = 2000$. Evalúa el desempeño de Memoización frente a Tabulación sobre un espacio de $10^6$ estados.

* **Cambio de Monedas:**
  * *Caso 1 (Optimalidad Anti-Greedy):* Denominaciones $\{1, 3, 4\}$, monto $W = 6$. Supera la solución voraz ($4+1+1 = 3$ monedas) hallando la combinación óptima ($3+3 = 2$ monedas).
  * *Caso 2 (Caso Borde):* Denominaciones $\{2, 5\}$, monto $W = 3$. Verifica el manejo adecuado de instancias sin solución exacta (`-1`).
  * *Caso 3 (Eficiencia Media):* Denominaciones $\{1, 2, 5, 10\}$, monto $W = 36$. Evidencia el cuello de botella de la recursión ingenua ($827,586,433$ llamadas) frente a las $145$ llamadas de Memoización.
  * *Caso 4 (Escala Grande):* Denominaciones $\{1, 2, 5, 10, 20, 50, 100\}$, monto $W = 10,000$. Valida el crecimiento lineal respecto a $m \cdot W$.

* **LCSq y LCS:**
  * *Caso 1 (Contraste Estructural):* Cadenas `"ALGORITMOS"` ($m = 10$) y `"LOGARITMO"` ($n = 9$). Distingue la longitud de la subsecuencia común (`7`) respecto a la subcadena común contigua (`5`).
  * *Caso 2 (Peor Caso Sin Coincidencias):* Cadenas disjuntas de longitud $14 \times 14$. Fuerza la máxima ramificación del árbol recursivo ($80,233,199$ llamadas en fuerza bruta contra $393$ en memoización).
  * *Caso 3 (Escala Grande):* Secuencias sintéticas de longitud $1000 \times 1000$. Compara el tiempo de ejecución entre Memoización y Tabulación sobre una matriz de $10^6$ celdas.

---

## 5. Complejidad Asintótica

| Problema | Recursividad Ingenua (Tiempo) | Memoización / Tabulación (Tiempo) | Espacio Auxiliar (Tabulación) |
| :--- | :---: | :---: | :---: |
| **Mochila 0/1** | $O(2^n)$ | $O(n \cdot W)$ | $O(n \cdot W)$ |
| **Cambio de Monedas** | $O(m^W)$ | $O(m \cdot W)$ | $O(W)$ |
| **LCSq** | $O(2^{m+n})$ | $O(m \cdot n)$ | $O(m \cdot n)$ |
| **LCS** | $O(3^{m+n})$ | $O(m \cdot n)$ | $O(m \cdot n)$ |
