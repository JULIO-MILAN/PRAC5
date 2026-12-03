#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define INF 1000000000

long long llamadas = 0;

/* 1. Recursividad Ingenua: O(m^W) tiempo, O(W) pila */
int cambio_rec(const int coins[], int m, int W) {
    llamadas++;
    if (W == 0) return 0;
    if (W < 0) return INF;

    int min_monedas = INF;
    for (int i = 0; i < m; i++) {
        int sub = cambio_rec(coins, m, W - coins[i]);
        if (sub != INF && sub + 1 < min_monedas) {
            min_monedas = sub + 1;
        }
    }
    return min_monedas;
}

/* 2. Memoización (Top-Down): O(m * W) tiempo, O(W) espacio */
int cambio_memo_aux(const int coins[], int m, int W, int memo[]) {
    llamadas++;
    if (W == 0) return 0;
    if (W < 0) return INF;
    if (memo[W] != -1) return memo[W];

    int min_monedas = INF;
    for (int i = 0; i < m; i++) {
        int sub = cambio_memo_aux(coins, m, W - coins[i], memo);
        if (sub != INF && sub + 1 < min_monedas) {
            min_monedas = sub + 1;
        }
    }
    memo[W] = min_monedas;
    return memo[W];
}

int cambio_memo(const int coins[], int m, int W) {
    int *memo = (int *)malloc((W + 1) * sizeof(int));
    for (int i = 0; i <= W; i++) memo[i] = -1;

    int res = cambio_memo_aux(coins, m, W, memo);
    free(memo);
    return res;
}

/* 3. Tabulación (Bottom-Up): O(m * W) tiempo, O(W) espacio */
int cambio_tab(const int coins[], int m, int W) {
    int *dp = (int *)malloc((W + 1) * sizeof(int));
    for (int i = 0; i <= W; i++) dp[i] = INF;
    dp[0] = 0;

    for (int w = 1; w <= W; w++) {
        for (int i = 0; i < m; i++) {
            if (coins[i] <= w && dp[w - coins[i]] != INF) {
                if (dp[w - coins[i]] + 1 < dp[w]) {
                    dp[w] = dp[w - coins[i]] + 1;
                }
            }
        }
    }

    int res = dp[W];
    free(dp);
    return res;
}

void ejecutar_prueba_cambio(const char *nombre, const int coins[], int m, int W, int correr_rec) {
    clock_t ini, fin;
    int r_rec, r_memo, r_tab;

    printf("=== %s (m=%d, W=%d) ===\n", nombre, m, W);

    if (correr_rec) {
        llamadas = 0;
        ini = clock();
        r_rec = cambio_rec(coins, m, W);
        fin = clock();
        printf("  [Recursiva]   Min monedas: %d | Tiempo: %.6f s | Llamadas: %lld\n",
               (r_rec == INF ? -1 : r_rec), (double)(fin - ini) / CLOCKS_PER_SEC, llamadas);
    } else {
        printf("  [Recursiva]   Omitida (explosion exponencial O(%d^%d))\n", m, W);
    }

    llamadas = 0;
    ini = clock();
    r_memo = cambio_memo(coins, m, W);
    fin = clock();
    printf("  [Memoizacion] Min monedas: %d | Tiempo: %.6f s | Llamadas: %lld\n",
           (r_memo == INF ? -1 : r_memo), (double)(fin - ini) / CLOCKS_PER_SEC, llamadas);

    ini = clock();
    r_tab = cambio_tab(coins, m, W);
    fin = clock();
    printf("  [Tabulacion]  Min monedas: %d | Tiempo: %.6f s | Llamadas: 0 (iterativo)\n\n",
           (r_tab == INF ? -1 : r_tab), (double)(fin - ini) / CLOCKS_PER_SEC);
}

int main(void) {
    /* Caso 1: Optimalidad Anti-Greedy. Monedas {1, 3, 4}, Cambio W = 6.
       Greedy toma 4+1+1 = 3 monedas; PD encuentra 3+3 = 2 monedas. */
    int c1[] = {1, 3, 4};
    ejecutar_prueba_cambio("Caso 1: Optimalidad Anti-Greedy", c1, 3, 6, 1);

    /* Caso 2: Caso borde sin solucion exacta. Monedas {2, 5}, Cambio W = 3. */
    int c2[] = {2, 5};
    ejecutar_prueba_cambio("Caso 2: Cambio Imposible (Borde)", c2, 2, 3, 1);

    /* Caso 3: Eficiencia media (W=36 con 4 denominaciones -> ~4^36 ramas en recursion) */
    int c3[] = {1, 2, 5, 10};
    ejecutar_prueba_cambio("Caso 3: Eficiencia Media", c3, 4, 36, 1);

    /* Caso 4: Escala grande (W=10000, sistema monetario extendido) */
    int c4[] = {1, 2, 5, 10, 20, 50, 100};
    ejecutar_prueba_cambio("Caso 4: Escala Grande", c4, 7, 10000, 0);

    return 0;
}
