# CSA0405 – Operating Systems | Assignment 1 (CO1)

**Assignment Title:** Evaluate and Justify the Operating-System Design of a Smart Metro Rail Network  
**University:** Saveetha Institute of Medical and Technical Sciences (SIMATS)  
**Department:** Computer Science and Engineering  
**Subject:** Operating Systems  
**Course Code:** CSA0405  
**Academic Year:** 2026–2027  
**Student Name:** Aayush Nambiar T  
**Register Number:** 1972260058  
**Faculty Name:** Dr. K Jayasakthi Velmurugan  
**Total Marks:** 50 (Tasks 1–11: 42 marks | Task 12: 8 marks)  
**Bloom's Level:** K5 – Evaluate  
**GitHub Repository URL:** `[INSERT FINAL GITHUB REPOSITORY URL: https://github.com/<username>/CSA04-1972260058-Assignment1]`

---

## Execution Environment

- **Operating System:** Debian GNU/Linux 12 (bookworm)
- **Kernel:** `Linux ace 6.12.117+ #1 SMP Wed Nov 18 14:59:03 UTC 2026 x86_64 GNU/Linux`
- **Compiler:** `gcc (Debian 12.2.0-14+deb12u1) 12.2.0`
- **Standard Compilation Flags:** `gcc -std=c11 -Wall -Wextra -O2`
- **Measurement Tools:** `strace 6.1`, `/usr/bin/time 1.9`, `ps`

---

## Project Folder Structure

```text
CSA0405_Operating_Systems_Assignment_1/
├── README.md
├── FINAL_VALIDATION_REPORT.md
├── Task01/Task01_Report.docx
├── Task02/Task02_Report.docx
├── Task03/
│   ├── Task03_Report.docx
│   └── diagrams/microkernel_vs_monolithic.png
├── Task04/Task04_Report.docx
├── Task05/
│   ├── Task05_Report.docx
│   ├── system_calls.c
│   ├── execution_logs/
│   └── screenshots/
├── Task06/
│   ├── Task06_Report.docx
│   ├── process_control.c
│   ├── zombie_demo.c
│   ├── execution_logs/
│   ├── diagrams/
│   └── screenshots/
├── Task07/
│   ├── Task07_Report.docx
│   ├── execution_logs/
│   ├── diagrams/os_boot_sequence.png
│   └── screenshots/
├── Task08/
│   ├── Task08_Report.docx
│   └── diagrams/
├── Task09/
│   ├── Task09_Report.docx
│   ├── memory_hierarchy.c
│   ├── execution_logs/
│   ├── diagrams/
│   └── screenshots/
├── Task10/
│   ├── Task10_Report.docx
│   ├── benchmark.c
│   ├── process_benchmark.c
│   ├── run_benchmarks.sh
│   ├── execution_logs/
│   ├── diagrams/benchmark_results_chart.png
│   └── screenshots/
├── Task11/
│   ├── Task11_Report.docx
│   └── diagrams/overall_metro_os_architecture.png
└── Task12/
    ├── Task12_Report.docx
    └── diagrams/revised_driverless_architecture.png
```

---

## Compilation and Execution Instructions

### Task 05 – `system_calls.c`
```bash
cd Task05
gcc -std=c11 -Wall -Wextra -O2 -o system_calls system_calls.c
./system_calls
strace -c ./system_calls
strace -e trace=read,write,openat ./system_calls
```
**Measured Output (64-byte buffer):** `lines 5, bytes 69, read() calls 3` (`strace -c`: 4 `read()` calls; +1 from dynamic linker loading `libc.so.6`).  
**Buffer variations:** 8 bytes → 10 calls; 4096 bytes → 2 calls.

### Task 06 – `process_control.c` and `zombie_demo.c`
```bash
cd Task06
gcc -std=c11 -Wall -Wextra -O2 -o process_control process_control.c
./process_control

gcc -std=c11 -Wall -Wextra -O2 -o zombie_demo zombie_demo.c
./zombie_demo &
sleep 2
ps -o pid,ppid,stat,cmd --ppid $! -p $!
```
**Measured Output:** `job A: exited with status 0`, `job B: exited with status 7`, `job C: killed by signal 9`.  
Zombie experiment confirmed PIDs 701, 702, and 703 in state `Z` (`<defunct>`).

### Task 09 – `memory_hierarchy.c`
```bash
cd Task09
gcc -std=c11 -Wall -Wextra -O2 -o memory_hierarchy memory_hierarchy.c
./memory_hierarchy
```
**Measured Output:**  
- `case A: cache 90.0%, memory 99.00% -> 110.800 ns`  
- `case B: cache 98.0%, memory 99.90% -> 4.978 ns`  
- `case C: cache 99.0%, memory 99.99% -> 2.090 ns`

### Task 10 – `benchmark.c`, `process_benchmark.c`, `run_benchmarks.sh`
```bash
cd Task10
bash run_benchmarks.sh
```
**Key Measured Results (Debian 12, Kernel 6.12.117+):**
- `ordinary_func()` × 1,000,000: **0.313 ms** (**0.31 ns/call**, 0.00 s user / 0.00 s sys)
- `getpid()` × 1,000,000 (native): **74.834 ms** (**74.83 ns/call**, 0.01 s user / 0.05 s sys)
- `getpid()` × 1,000,000 (`strace -c`): **23,169.872 ms** (verified **1,000,000 real kernel syscalls**, NOT vDSO)
- `fork() + waitpid()` × 1,000: **228.563 ms** (**228.56 µs/process**, 0.09 s user / 0.13 s sys)
- `read()` on 1 MB file: **131,073 calls** (8 B buffer) → **17 calls** (64 KB buffer)

---

## Summary of All 12 Tasks

| Task | Title | Marks | Key Deliverable |
|---|---|---|---|
| 01 | Requirements of Each Computing Environment | 4 | Ranked requirements matrix + desktop OS alternative analysis |
| 02 | Judge the Type of OS for Each Environment | 3 | OS type matrix + SMP vs AMP + cluster vs mainframe |
| 03 | Operating-System Structures | 4 | 5-structure table + microkernel vs monolithic diagram |
| 04 | OS Services | 4 | 10×7 service matrix + kiosk payment isolation |
| 05 | System Calls | 4 | `system_calls.c` + `strace` logs & screenshots |
| 06 | Process Control System Calls | 4 | `process_control.c`, `zombie_demo.c`, 2 diagrams, `ps` proof |
| 07 | System Programs, Design & Implementation | 4 | Policy vs mechanism, languages, boot diagram, Linux checks |
| 08 | CPU States and Protection | 3 | Mode transition & polling vs interrupt diagrams + math |
| 09 | Memory Hierarchy and I/O Systems | 4 | `memory_hierarchy.c`, pyramid & DMA diagrams, 2 GiB calc |
| 10 | Measure and Compare | 4 | 20-row `strace` matrix, timing logs, vDSO proof, chart |
| 11 | Recommend and Defend the OS Plan | 4 | Consolidated plan, 1→3→5 line scaling, overall diagram |
| 12 | Day-4 Design Challenge (Driverless/Cloud) | 8 | A–D evaluation, impact matrix, revised diagram, decision table |

---

## Note on Screenshots and Logs

All files in `execution_logs/` are verbatim raw outputs captured from live execution on Debian GNU/Linux 12 (Kernel 6.12.117+). PNG files in `screenshots/` are rendered directly from those exact captured logs with zero fabricated lines. For Task 07, `dmesg` (`Operation not permitted`) and `systemd-analyze` (`not booted with systemd`) restrictions are documented honestly alongside permitted `/proc` alternatives.
