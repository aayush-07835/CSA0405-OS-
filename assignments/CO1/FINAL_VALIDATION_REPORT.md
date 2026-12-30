# FINAL VALIDATION REPORT — CSA0405 Operating Systems Assignment 1

**Student:** Aayush Nambiar T (`1972260058`)  
**Faculty:** Dr. K Jayasakthi Velmurugan  
**Course:** Operating Systems (`CSA0405`) — Academic Year 2026–2027  
**Environment:** Debian GNU/Linux 12 (bookworm), Kernel `6.12.117+`, `gcc 12.2.0`, `strace 6.1`, `/usr/bin/time 1.9`

---

## 1. Task-by-Task Completeness Checklist

| Task | Answer | Alt Concept & Big-O | Code | Executed & Verified | Tables | Diagrams | Evidence / Logs | DOCX Built |
|---|---|---|---|---|---|---|---|---|
| Task 01 (4M) | Completed | Completed | N/A | N/A | Completed | N/A | N/A | Yes |
| Task 02 (3M) | Completed | Completed | N/A | N/A | Completed | N/A | N/A | Yes |
| Task 03 (4M) | Completed | Completed | N/A | N/A | Completed | Completed (1) | N/A | Yes |
| Task 04 (4M) | Completed | Completed | N/A | N/A | Completed | N/A | N/A | Yes |
| Task 05 (4M) | Completed | Completed | Completed | Yes (`lines 5, bytes 69, read() calls 3`) | Completed | N/A | `strace` logs + 2 PNGs | Yes |
| Task 06 (4M) | Completed | Completed | Completed (2 files) | Yes (`A:0, B:7, C:sig 9` + `Z` state) | Completed | Completed (2) | `ps` log + 1 PNG | Yes |
| Task 07 (4M) | Completed | Completed | N/A | Partial (restricted `dmesg`/`systemd-analyze` noted; `/proc` verified) | Completed | Completed (1) | Boot log + 1 PNG | Yes |
| Task 08 (3M) | Completed | Completed | N/A | N/A (illustrative 5 ms vs 20 µs) | Completed | Completed (2) | N/A | Yes |
| Task 09 (4M) | Completed | Completed | Completed | Yes (`110.800 / 4.978 / 2.090 ns`) | Completed | Completed (2) | Output + sensitivity PNG | Yes |
| Task 10 (4M) | Completed | Completed | Completed (2 C + 1 sh) | Yes (20-row `strace` + timing + vDSO check) | Completed | Completed (1 chart) | Logs + 1 PNG | Yes |
| Task 11 (4M) | Completed | Completed | N/A | N/A (synthesizes Tasks 1–10) | Completed | Completed (1) | Cross-referenced | Yes |
| Task 12 (8M) | Completed (A–D) | Completed | N/A | N/A (design challenge) | Completed | Completed (1) | Full decision table | Yes |

---

## 2. Deliverables Count

- **Word Reports (`.docx`):** 12 individual files (one per task, each with its own SIMATS cover page and clean reserved top logo space).
- **C Source Files (`.c`):** 6 files (`system_calls.c`, `process_control.c`, `zombie_demo.c`, `memory_hierarchy.c`, `benchmark.c`, `process_benchmark.c`).
- **Shell Scripts (`.sh`):** 1 file (`Task10/run_benchmarks.sh`).
- **Diagrams & Charts (`.png`):** 11 high-resolution technical diagrams/charts.
- **Terminal Execution Screenshots (`.png`):** 6 genuine log-rendered screenshots.
- **Documentation:** `README.md` + `FINAL_VALIDATION_REPORT.md`.

---

## 3. Honest Execution Notes (Pending / Restricted Items)

- **Task 07 `dmesg`:** Blocked by container security (`kernel.dmesg_restrict = 1`: `Operation not permitted`). Alternative `/proc/version`, `/proc/cmdline`, `/proc/uptime`, and `ps -ef` executed and logged.
- **Task 07 `systemd-analyze`:** Container does not boot with `systemd` as PID 1. Documented verbatim; to capture native `systemd-analyze`, run `systemd-analyze` and `sudo dmesg | head -n 40` on a full VM/bare-metal Ubuntu/Debian desktop.
- **Cover Page Logo:** Top ~2.1 inches intentionally left blank and borderless on all 12 DOCX files for manual insertion of the official SIMATS logo.
