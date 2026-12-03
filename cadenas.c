#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

long long llamadas = 0;

int max_int(int a, int b) {
    return (a > b) ? a : b;
}

/* =========================================================================
   PARTE 1: SUBSECUENCIA COMUN MAS LARGA (LCSq - No necesariamente contigua)
   ========================================================================= */

/* 1A. LCSq Recursiva Ingenua: O(2^(m+n)) tiempo */
int lcsq_rec(const char *X, const char *Y, int m, int n) {
    llamadas++;
    if (m == 0 || n == 0) return 0;

    if (X[m - 1] == Y[n - 1]) {
        return 1 + lcsq_rec(X, Y, m - 1, n - 1);
    }
    return max_int(lcsq_rec(X, Y, m - 1, n), lcsq_rec(X, Y, m, n - 1));
}

/* 1B. LCSq Memoización: O(m * n) tiempo y espacio */
int lcsq_memo_aux(const char *X, const char *Y, int m, int n, int **memo) {
    llamadas++;
    if (m == 0 || n == 0) return 0;
    if (memo[m][n] != -1) return memo[m][n];

    if (X[m - 1] == Y[n - 1]) {
        memo[m][n] = 1 + lcsq_memo_aux(X, Y, m - 1, n - 1, memo);
    } else {
        memo[m][n] = max_int(lcsq_memo_aux(X, Y, m - 1, n, memo),
                             lcsq_memo_aux(X, Y, m, n - 1, memo));
    }
    return memo[m][n];
}

int lcsq_memo(const char *X, const char *Y, int m, int n) {
    int **memo = (int **)malloc((m + 1) * sizeof(int *));
    for (int i = 0; i <= m; i++) {
        memo[i] = (int *)malloc((n + 1) * sizeof(int));
        for (int j = 0; j <= n; j++) memo[i][j] = -1;
    }

    int res = lcsq_memo_aux(X, Y, m, n, memo);
    for (int i = 0; i <= m; i++) free(memo[i]);
    free(memo);
    return res;
}

/* 1C. LCSq Tabulación: O(m * n) tiempo y espacio */
int lcsq_tab(const char *X, const char *Y, int m, int n) {
    int **dp = (int **)malloc((m + 1) * sizeof(int *));
    for (int i = 0; i <= m; i++) {
        dp[i] = (int *)calloc((n + 1), sizeof(int));
    }

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
            } else {
                dp[i][j] = max_int(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    int res = dp[m][n];
    for (int i = 0; i <= m; i++) free(dp[i]);
    free(dp);
    return res;
}

/* =========================================================================
   PARTE 2: SUBCADENA COMUN MAS LARGA (LCS - Contigua)
   ========================================================================= */

/* 2A. LCS Recursiva Ingenua: O(3^(m+n)) tiempo en peor caso */
int lcs_rec(const char *X, const char *Y, int m, int n, int count) {
    llamadas++;
    if (m == 0 || n == 0) return count;

    int c1 = count;
    if (X[m - 1] == Y[n - 1]) {
        c1 = lcs_rec(X, Y, m - 1, n - 1, count + 1);
    }
    int c2 = lcs_rec(X, Y, m - 1, n, 0);
    int c3 = lcs_rec(X, Y, m, n - 1, 0);
    return max_int(c1, max_int(c2, c3));
}

/* 2B. LCS Memoización (longitud de sufijo comun terminando en i, j): O(m * n) */
int lcs_memo_aux(const char *X, const char *Y, int i, int j, int **memo, int *max_len) {
    llamadas++;
    if (i == 0 || j == 0) return 0;
    if (memo[i][j] != -1) return memo[i][j];

    /* Explorar prefijos vecinos para asegurar cobertura de toda la matriz */
    lcs_memo_aux(X, Y, i - 1, j, memo, max_len);
    lcs_memo_aux(X, Y, i, j - 1, memo, max_len);

    if (X[i - 1] == Y[j - 1]) {
        memo[i][j] = 1 + lcs_memo_aux(X, Y, i - 1, j - 1, memo, max_len);
        if (memo[i][j] > *max_len) *max_len = memo[i][j];
    } else {
        memo[i][j] = 0;
    }
    return memo[i][j];
}

int lcs_memo(const char *X, const char *Y, int m, int n) {
    int **memo = (int **)malloc((m + 1) * sizeof(int *));
    for (int i = 0; i <= m; i++) {
        memo[i] = (int *)malloc((n + 1) * sizeof(int));
        for (int j = 0; j <= n; j++) memo[i][j] = -1;
    }

    int max_len = 0;
    lcs_memo_aux(X, Y, m, n, memo, &max_len);

    for (int i = 0; i <= m; i++) free(memo[i]);
    free(memo);
    return max_len;
}

/* 2C. LCS Tabulación: O(m * n) tiempo y espacio */
int lcs_tab(const char *X, const char *Y, int m, int n) {
    int **dp = (int **)malloc((m + 1) * sizeof(int *));
    for (int i = 0; i <= m; i++) {
        dp[i] = (int *)calloc((n + 1), sizeof(int));
    }

    int max_len = 0;
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
                if (dp[i][j] > max_len) max_len = dp[i][j];
            } else {
                dp[i][j] = 0;
            }
        }
    }

    for (int i = 0; i <= m; i++) free(dp[i]);
    free(dp);
    return max_len;
}

void ejecutar_prueba_cadenas(const char *titulo, const char *X, const char *Y, int correr_rec) {
    int m = (int)strlen(X);
    int n = (int)strlen(Y);
    clock_t ini, fin;
    int r;

    printf("=== %s (m=%d, n=%d) ===\n", titulo, m, n);

    /* --- LCSq --- */
    printf("  -> Subsecuencia Comun Mas Larga (LCSq):\n");
    if (correr_rec) {
        llamadas = 0;
        ini = clock();
        r = lcsq_rec(X, Y, m, n);
        fin = clock();
        printf("     [Recursiva]   Long: %d | Tiempo: %.6f s | Llamadas: %lld\n",
               r, (double)(fin - ini) / CLOCKS_PER_SEC, llamadas);
    } else {
        printf("     [Recursiva]   Omitida (explosion O(2^(%d+%d)))\n", m, n);
    }

    llamadas = 0;
    ini = clock();
    r = lcsq_memo(X, Y, m, n);
    fin = clock();
    printf("     [Memoizacion] Long: %d | Tiempo: %.6f s | Llamadas: %lld\n",
           r, (double)(fin - ini) / CLOCKS_PER_SEC, llamadas);

    ini = clock();
    r = lcsq_tab(X, Y, m, n);
    fin = clock();
    printf("     [Tabulacion]  Long: %d | Tiempo: %.6f s | Llamadas: 0\n",
           r, (double)(fin - ini) / CLOCKS_PER_SEC);

    /* --- LCS --- */
    printf("  -> Subcadena Comun Mas Larga (LCS):\n");
    if (correr_rec) {
        llamadas = 0;
        ini = clock();
        r = lcs_rec(X, Y, m, n, 0);
        fin = clock();
        printf("     [Recursiva]   Long: %d | Tiempo: %.6f s | Llamadas: %lld\n",
               r, (double)(fin - ini) / CLOCKS_PER_SEC, llamadas);
    } else {
        printf("     [Recursiva]   Omitida (explosion O(3^(%d+%d)))\n", m, n);
    }

    llamadas = 0;
    ini = clock();
    r = lcs_memo(X, Y, m, n);
    fin = clock();
    printf("     [Memoizacion] Long: %d | Tiempo: %.6f s | Llamadas: %lld\n",
           r, (double)(fin - ini) / CLOCKS_PER_SEC, llamadas);

    ini = clock();
    r = lcs_tab(X, Y, m, n);
    fin = clock();
    printf("     [Tabulacion]  Long: %d | Tiempo: %.6f s | Llamadas: 0\n\n",
           r, (double)(fin - ini) / CLOCKS_PER_SEC);
}

int main(void) {
    /* Caso 1: Diferencia estructural entre LCSq y LCS */
    ejecutar_prueba_cadenas("Caso 1: Diferencia LCSq vs LCS", "ALGORITMOS", "LOGARITMO", 1);

    /* Caso 2: Peor caso para recursion ingenua (sin coincidencias, m=14, n=14) */
    ejecutar_prueba_cadenas("Caso 2: Peor Caso Sin Coincidencias", "AAAAAAAAAAAAAA", "BBBBBBBBBBBBBB", 1);

    /* Caso 3: Escalabilidad alta (cadenas sinteticas de 1000 caracteres) */
    int L = 1000;
    char *S1 = (char *)malloc((L + 1) * sizeof(char));
    char *S2 = (char *)malloc((L + 1) * sizeof(char));
    for (int i = 0; i < L; i++) {
        S1[i] = 'A' + (i % 4);
        S2[i] = 'A' + ((i * 3 + 1) % 4);
    }
    S1[L] = '\0';
    S2[L] = '\0';
    ejecutar_prueba_cadenas("Caso 3: Escala Grande (ADN sintetico)", S1, S2, 0);

    free(S1);
    free(S2);
    return 0;
}
