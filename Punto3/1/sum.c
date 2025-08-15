#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();
    if (pid == 0) { // child
        close(fd[0]);
        int sum = 0;
        for (int i = 1; i <= 10; i++) sum += i;
        write(fd[1], &sum, sizeof(sum));
        close(fd[1]);
    } else { // parent
        close(fd[1]);
        int result;
        wait(NULL);
        read(fd[0], &result, sizeof(result));
        close(fd[0]);
        printf("Suma total: %d\n", result);
    }
    return 0;
}
