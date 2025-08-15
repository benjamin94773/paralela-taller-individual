#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Uso: ./randomizer n\n");
        return 1;
    }

    int n = atoi(argv[1]);
    srand(time(NULL));
    printf("%d\n", n );
    for (int i = 0; i < n; i++) {
        printf("%d\n", rand() % 100); // valores de 0 a 99
    }

    return 0;
}
