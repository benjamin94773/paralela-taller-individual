#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define N 100

int A[N][N], B[N][N];
int SUM[N][N], DIFF[N][N], MULT[N][N];

// Hilo para la suma
void* compute_sum(void* arg) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            SUM[i][j] = A[i][j] + B[i][j];
    pthread_exit(NULL);
}

// Hilo para la resta
void* compute_diff(void* arg) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            DIFF[i][j] = A[i][j] - B[i][j];
    pthread_exit(NULL);
}

// Multiplicación de matrices
void multiply(int C[N][N], int D[N][N], int R[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            R[i][j] = 0;
            for (int k = 0; k < N; k++) {
                R[i][j] += C[i][k] * D[k][j];
            }
        }
    }
}

int main() {
    srand(time(NULL));

    // Generar matrices A y B con valores binarios
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            A[i][j] = rand() % 2;
            B[i][j] = rand() % 2;
        }

    pthread_t t1, t2;
    clock_t start, end;

    start = clock();

    // Crear hilos
    pthread_create(&t1, NULL, compute_sum, NULL);
    pthread_create(&t2, NULL, compute_diff, NULL);

    // Esperar hilos
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    // Multiplicación (main thread)
    multiply(SUM, DIFF, MULT);

    end = clock();

    double time_threads = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Tiempo con threads: %f segundos\n", time_threads);

    // -------- Versión secuencial --------
    start = clock();

    // Suma
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            SUM[i][j] = A[i][j] + B[i][j];

    // Resta
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            DIFF[i][j] = A[i][j] - B[i][j];

    // Multiplicación
    multiply(SUM, DIFF, MULT);

    end = clock();
    double time_seq = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Tiempo secuencial: %f segundos\n", time_seq);

    return 0;
}
