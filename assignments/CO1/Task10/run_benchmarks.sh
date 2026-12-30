#!/usr/bin/env bash
set -euo pipefail

OUT_DIR="execution_logs"
mkdir -p "$OUT_DIR"

echo "=== Compiling Task 10 Benchmarks ==="
gcc -std=c11 -Wall -Wextra -O2 -o benchmark benchmark.c
gcc -std=c11 -Wall -Wextra -O2 -o process_benchmark process_benchmark.c

echo "=== Generating test files (69 B, 4 KB, 64 KB, 1 MB) ==="
printf "train 12 arrived\nplatform 2 clear\ndoors closed\nsignal green\nno fault\n" > test_69B.log
python3 -c '
line = "train 12 arrived | platform 2 clear | doors closed | signal green | ok\n"
for name, target in [("test_4KB.log", 4096), ("test_64KB.log", 65536), ("test_1MB.log", 1048576)]:
    reps = target // len(line)
    rem = target - reps * len(line)
    with open(name, "w") as f:
        f.write(line * reps)
        if rem > 0:
            f.write(("a" * (rem - 1)) + "\n")
'
ls -l test_*.log > "$OUT_DIR/test_files.log"

echo "=== 1. System-call counts (strace -c) across buffer & file sizes ==="
: > "$OUT_DIR/strace_matrix.log"
for f in test_69B.log test_4KB.log test_64KB.log test_1MB.log; do
    for b in 8 64 512 4096 65536; do
        echo "--- FILE=$f BUF=$b ---" >> "$OUT_DIR/strace_matrix.log"
        strace -c ./benchmark countfile "$f" "$b" >> "$OUT_DIR/strace_matrix.log" 2>&1
    done
done

echo "=== 2. getpid() x 1,000,000 timing ==="
/usr/bin/time -v ./benchmark getpid > "$OUT_DIR/getpid_bench.log" 2>&1
echo "=== strace check on getpid() (first 10 getpid calls) ===" >> "$OUT_DIR/getpid_vdso_check.log"
strace -e trace=getpid ./benchmark getpid 2>&1 | head -n 15 > "$OUT_DIR/getpid_vdso_check.log" || true
echo "--- strace -c ./benchmark getpid ---" >> "$OUT_DIR/getpid_vdso_check.log"
strace -c ./benchmark getpid >> "$OUT_DIR/getpid_vdso_check.log" 2>&1 || true

echo "=== 3. ordinary_func() x 1,000,000 timing ==="
/usr/bin/time -v ./benchmark func > "$OUT_DIR/func_bench.log" 2>&1

echo "=== 4. fork() + waitpid() x 1,000 timing ==="
/usr/bin/time -v ./process_benchmark 1000 > "$OUT_DIR/fork_bench.log" 2>&1

echo "=== All Task 10 benchmarks complete ==="
