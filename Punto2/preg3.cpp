#include <iostream>
#include <pthread.h>
#include <unistd.h>

int main() {
    int pid, i;
    for (i = 0; i < 3; i++) {
        if ((pid=fork()) < 0) { printf("Sorry...cannot fork\n"); }
        else if (pid == 0) { printf("child %d\n", i); }
        else { printf("parent %d\n", i); }
    }
    exit(0);
}
