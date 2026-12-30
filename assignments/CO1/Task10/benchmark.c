#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <time.h>

/* Prevent compiler from optimizing away an ordinary function call */
__attribute__((noinline))
static long ordinary_func(long x)
{
    __asm__ volatile("" : "+r"(x));
    return x + 1;
}

static double elapsed_ms(struct timespec a, struct timespec b)
{
    return (double)(b.tv_sec - a.tv_sec) * 1000.0 +
           (double)(b.tv_nsec - a.tv_nsec) / 1e6;
}

/* Line-counting benchmark with configurable buffer size */
static long count_file_buf(const char *path, size_t buf_size, long *lines, long *bytes)
{
    char *buf = malloc(buf_size);
    if (!buf) return -1;
    int fd = open(path, O_RDONLY);
    if (fd < 0) { free(buf); return -1; }
    long calls = 0;
    ssize_t n;
    *lines = 0;
    *bytes = 0;
    while ((n = read(fd, buf, buf_size)) > 0) {
        calls++;
        *bytes += n;
        for (ssize_t i = 0; i < n; i++) {
            if (buf[i] == '\n') (*lines)++;
        }
    }
    if (n == 0) calls++;
    close(fd);
    free(buf);
    return calls;
}

int main(int argc, char **argv)
{
    const long ITERS = 1000000L;

    if (argc == 2 && strcmp(argv[1], "getpid") == 0) {
        struct timespec t0, t1;
        volatile pid_t pid = 0;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        for (long i = 0; i < ITERS; i++) {
            pid = getpid();
        }
        clock_gettime(CLOCK_MONOTONIC, &t1);
        double ms = elapsed_ms(t0, t1);
        printf("getpid() x %ld: last_pid=%d, wall=%.3f ms, per_call=%.2f ns\n",
               ITERS, (int)pid, ms, (ms * 1e6) / (double)ITERS);
        return 0;
    }

    if (argc == 2 && strcmp(argv[1], "func") == 0) {
        struct timespec t0, t1;
        volatile long acc = 0;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        for (long i = 0; i < ITERS; i++) {
            acc = ordinary_func(acc);
        }
        clock_gettime(CLOCK_MONOTONIC, &t1);
        double ms = elapsed_ms(t0, t1);
        printf("ordinary_func() x %ld: acc=%ld, wall=%.3f ms, per_call=%.2f ns\n",
               ITERS, acc, ms, (ms * 1e6) / (double)ITERS);
        return 0;
    }

    if (argc == 3 && strcmp(argv[1], "count") == 0) {
        size_t bsz = (size_t)strtoul(argv[2], NULL, 10);
        long lines = 0, bytes = 0;
        struct timespec t0, t1;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        long calls = count_file_buf("sample_data.log", bsz, &lines, &bytes);
        clock_gettime(CLOCK_MONOTONIC, &t1);
        printf("buf=%zu, lines=%ld, bytes=%ld, read_calls=%ld, wall=%.3f ms\n",
               bsz, lines, bytes, calls, elapsed_ms(t0, t1));
        return 0;
    }

    if (argc == 4 && strcmp(argv[1], "countfile") == 0) {
        const char *path = argv[2];
        size_t bsz = (size_t)strtoul(argv[3], NULL, 10);
        long lines = 0, bytes = 0;
        struct timespec t0, t1;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        long calls = count_file_buf(path, bsz, &lines, &bytes);
        clock_gettime(CLOCK_MONOTONIC, &t1);
        printf("file=%s, buf=%zu, lines=%ld, bytes=%ld, read_calls=%ld, wall=%.3f ms\n",
               path, bsz, lines, bytes, calls, elapsed_ms(t0, t1));
        return 0;
    }

    fprintf(stderr, "Usage: %s {getpid | func | count <buf> | countfile <path> <buf>}\n", argv[0]);
    return 1;
}
