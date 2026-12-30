#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

static double elapsed_ms(struct timespec a, struct timespec b)
{
    return (double)(b.tv_sec - a.tv_sec) * 1000.0 +
           (double)(b.tv_nsec - a.tv_nsec) / 1e6;
}

int main(int argc, char **argv)
{
    int count = 1000;
    if (argc == 2) {
        count = atoi(argv[1]);
        if (count <= 0) count = 1000;
    }

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    for (int i = 0; i < count; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return 1;
        }
        if (pid == 0) {
            _exit(0);
        }
        int status = 0;
        if (waitpid(pid, &status, 0) < 0) {
            perror("waitpid");
            return 1;
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double total_ms = elapsed_ms(t0, t1);
    printf("fork()+waitpid() x %d: total=%.3f ms, avg=%.3f ms/process (%.2f us/process)\n",
           count, total_ms, total_ms / (double)count, (total_ms * 1000.0) / (double)count);
    return 0;
}
