#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int n;
    if (scanf("%d", &n) != 1) {
        fprintf(stderr, "Error leyendo n\n");
        return 1;
    }

    int *arr = malloc(n * sizeof(int));
    if (!arr) {
        fprintf(stderr, "Error reservando memoria\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1) {
            fprintf(stderr, "Error leyendo el numero %d\n", i);
            free(arr);
            return 1;
        }
    }

    int fd[3][2];
    for (int i = 0; i < 3; i++) {
        if (pipe(fd[i]) == -1) {
            perror("pipe");
            return 1;
        }
    }

    int chunk = n / 3;
    for (int i = 0; i < 3; i++) {
        pid_t pid = fork();
        if (pid == 0) { // hijo
            close(fd[i][0]); // cierra lectura
            int sum = 0;
            int start = i * chunk;
            int end = (i == 2) ? n : start + chunk; // último hijo toma hasta el final
            for (int j = start; j < end; j++) sum += arr[j];
            write(fd[i][1], &sum, sizeof(sum));
            close(fd[i][1]);
            free(arr);
            exit(0);
        }
    }

    // padre
    int total = 0;
    for (int i = 0; i < 3; i++) {
        close(fd[i][1]); // cierra escritura
        int partial;
        wait(NULL);
        read(fd[i][0], &partial, sizeof(partial));
        close(fd[i][0]);
        total += partial;
    }

    printf("La suma total es: %d\n", total);
    free(arr);
    return 0;
}
