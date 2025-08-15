#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>  // para exit()

int main() {
    int pid, i;
    for (i = 0; i < 3; i++) {
        if ((pid = fork()) < 0) {
            printf("Sorry...cannot fork\n");
        }
        else if (pid == 0) { 
            printf("child %d\n", i); 
            exit(0); 
        }
        else { 
            wait(NULL);   // 🔹 espera que el hijo termine
            printf("parent %d\n", i); 
        }
    }
    exit(0);
}
