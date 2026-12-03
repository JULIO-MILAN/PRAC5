#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long llamadas = 0;

int max_int(int a, int b) {
    return (a > b) ? a : b;
}

/* 1. Recursividad Ingenua: O(2^n) tiempo, O(n) pila */
int mochila_rec(int W, const int wt[], const int val[], int n) {
    llamadas++;
    if (n == 0 || W == 0) return 0;

    if (wt[n - 1] > W) {
        return mochila_rec(W, wt, val, n - 1);
    }
    int incluir = val[n - 1] + mochila_rec(W - wt[n - 1], wt, val, n - 1);
    int excluir = mochila_rec(W, wt, val, n - 1);
    return max_int(incluir, excluir);
}

/* 2. Memoización (Top-Down): O(n * W) tiempo, O(n * W) espacio */
int mochila_memo_aux(int W, const int wt[], const int val[], int n, int **memo) {
    llamadas++;
    if (n == 0 || W == 0) return 0;
    if (memo[n][W] != -1) return memo[n][W];

    if (wt[n - 1] > W) {
        memo[n][W] = mochila_memo_aux(W, wt, val, n - 1, memo);
    } else {
        int incluir = val[n - 1] + mochila_memo_aux(W - wt[n - 1], wt, val, n - 1, memo);
        int excluir = mochila_memo_aux(W, wt, val, n - 1, memo);
        memo[n][W] = max_int(incluir, excluir);
    }
    return memo[n][W];
}

int mochila_memo(int W, const int wt[], const int val[], int n) {
    int **memo = (int **)malloc((n + 1) * sizeof(int *));
    for (int i = 0; i <= n; i++) {
        memo[i] = (int *)malloc((W + 1) * sizeof(int));
        for (int w = 0; w <= W; w++) memo[i][w] = -1;
    }

    int res = mochila_memo_aux(W, wt, val, n, memo);

    for (int i = 0; i <= n; i++) free(memo[i]);
    free(memo);
    return res;
}

/* 3. Tabulación (Bottom-Up): O(n * W) tiempo, O(n * W) espacio */
int mochila_tab(int W, const int wt[], const int val[], int n) {
    int **dp = (int **)malloc((n + 1) * sizeof(int *));
    for (int i = 0; i <= n; i++) {
        dp[i] = (int *)calloc((W + 1), sizeof(int));
    }

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (wt[i - 1] <= w) {
                dp[i][w] = max_int(val[i - 1] + dp[i - 1][w - wt[i - 1]], dp[i - 1][w]);
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    int res = dp[n][W];
    for (int i = 0; i <= n; i++) free(dp[i]);
    free(dp);
    return res;
}

void ejecutar_prueba_mochila(const char *nombre, int W, const int wt[], const int val[], int n, int correr_rec) {
    clock_t ini, fin;
    double t_rec = -1.0, t_memo, t_tab;
    int r_rec = -1, r_memo, r_tab;
    long long ll_rec = 0, ll_memo = 0;

    printf("=== %s (n=%d, W=%d) ===\n", nombre, n, W);

    if (correr_rec) {
        llamadas = 0;
        ini = clock();
        r_rec = mochila_rec(W, wt, val, n);
        fin = clock();
        t_rec = (double)(fin - ini) / CLOCKS_PER_SEC;
        ll_rec = llamadas;
        printf("  [Recursiva]   Optimo: %d | Tiempo: %.6f s | Llamadas: %lld\n", r_rec, t_rec, ll_rec);
    } else {
        printf("  [Recursiva]   Omitida (explosion exponencial O(2^%d))\n", n);
    }

    llamadas = 0;
    ini = clock();
    r_memo = mochila_memo(W, wt, val, n);
    fin = clock();
    t_memo = (double)(fin - ini) / CLOCKS_PER_SEC;
    ll_memo = llamadas;
    printf("  [Memoizacion] Optimo: %d | Tiempo: %.6f s | Llamadas: %lld\n", r_memo, t_memo, ll_memo);

    ini = clock();
    r_tab = mochila_tab(W, wt, val, n);
    fin = clock();
    t_tab = (double)(fin - ini) / CLOCKS_PER_SEC;
    printf("  [Tabulacion]  Optimo: %d | Tiempo: %.6f s | Llamadas: 0 (iterativo)\n\n", r_tab, t_tab);
}

int main(void) {
    /* Caso 1: Optimalidad (donde Greedy por densidad valor/peso falla)
       W=10. Objetos: (peso=6, val=30, dens=5.0), (peso=5, val=24, dens=4.8), (peso=5, val=24, dens=4.8)
       Greedy elige el de peso 6 (val=30). Optimo elige los dos de peso 5 (val=48). */
    int wt1[] = {6, 5, 5};
    int val1[] = {30, 24, 24};
    ejecutar_prueba_mochila("Caso 1: Optimalidad Anti-Greedy", 10, wt1, val1, 3, 1);

    /* Caso 2: Escalabilidad media (n=28, punto de quiebre de recursion ingenua) */
    int n2 = 28, W2 = 60;
    int wt2[28], val2[28];
    for (int i = 0; i < n2; i++) {
        wt2[i] = (i % 7) + 2;
        val2[i] = (i % 5 + 1) * 10;
    }
    ejecutar_prueba_mochila("Caso 2: Eficiencia Media", W2, wt2, val2, n2, 1);

    /* Caso 3: Escalabilidad alta (n=500, W=2000) */
    int n3 = 500, W3 = 2000;
    int *wt3 = (int *)malloc(n3 * sizeof(int));
    int *val3 = (int *)malloc(n3 * sizeof(int));
    for (int i = 0; i < n3; i++) {
        wt3[i] = (i % 15) + 1;
        val3[i] = ((i * 7) % 50) + 5;
    }
    ejecutar_prueba_mochila("Caso 3: Escala Grande", W3, wt3, val3, n3, 0);

    free(wt3);
    free(val3);
    return 0;
}
