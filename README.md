# Virtual Memory Simulator

## What This Project Is About

Real operating systems give each process a large **virtual address space** while physical RAM is much smaller. The CPU and OS cooperate to make this work: every memory access starts with a *logical* (virtual) address, which hardware and kernel data structures translate into a *physical* address in RAM.

This project implements a **single-process virtual memory simulator** in C. It models the core machinery behind that translation:

1. **Address parsing**: split a 32-bit logical address into a page number and offset.
2. **Page table**: record which logical page is loaded in which physical frame.
3. **Frame allocation**: assign free frames on a page fault, using the lowest available frame number.
4. **FIFO page replacement**: when all 256 frames are full, evict the page that was loaded earliest.
5. **TLB (Translation Lookaside Buffer)**: cache recent page→frame mappings to avoid page table lookups, with LRU replacement across 32 entries.

The simulator reads a file of memory access addresses (all treated as **reads**) and prints an **execution transcript** showing what happens on each access: whether the TLB hit, whether a page fault occurred, which frame was used, whether a page was evicted, and the final physical address.

This is a teaching and verification tool. It does not model disk backing store, write-back, permissions, or multi-process scheduling. Instead it isolates the address-translation pipeline so you can verify each layer independently.

### The Problem Being Simulated

```
  Logical address (from program)
           │
           ▼
    ┌──────────────┐     hit      ┌─────────────────┐
    │     TLB      │─────────────►│ Physical address │
    │  (32 entries)│              └─────────────────┘
    └──────┬───────┘
       miss│
           ▼
    ┌──────────────┐   present    ┌─────────────────┐
    │  Page table  │─────────────►│ Physical address │
    │ (1024 pages) │              └─────────────────┘
    └──────┬───────┘
       miss│ (page fault)
           ▼
    ┌──────────────┐   full?      ┌─────────────────┐
    │ Free frame?  │──── yes ────►│ FIFO eviction   │
    └──────┬───────┘              └────────┬────────┘
       no  │                               │
           ▼                               ▼
    Allocate lowest free frame      Reuse evicted frame
           │                               │
           └───────────────┬───────────────┘
                           ▼
                  Update page table (+ TLB on task4)
```

Physical address is computed as:

```
physical_address = (frame_number × 4096) + offset
```

---

## Memory Specifications

| Component | Size | Details |
|-----------|------|---------|
| Logical address space | 2²² bytes (4 MB) | 2¹⁰ pages × 2¹² bytes per page |
| Physical address space | 2²⁰ bytes (1 MB) | 2⁸ frames × 2¹² bytes per frame |
| Page / frame size | 2¹² bytes (4 KB) | |
| TLB capacity | 32 entries | LRU replacement on miss |

Input addresses are 32-bit unsigned integers. Only the **lowest 22 bits** are used; the upper 10 bits are masked off. Each address decomposes into a **10-bit page number** (bits 21–12) and a **12-bit offset** (bits 11–0).

### Address Parsing Example

Given input address `30023`:

```
Binary (32-bit):  00000000000000000111010101000111
Masked (22-bit):           0000000111010101000111
Page number:               0000000111  → 7
Offset:                         010101000111  → 1351
```

Two different 32-bit integers can map to the same page if their lower 22 bits match. Tests like `spec-mask` verify that masking is applied correctly.

---

## Requirements

- C11 compiler (`clang` recommended)
- `make`
- Standard C library only

## Build

```bash
make clean && make -B
```

This produces an executable named `translate` in the project root. The build uses `-Wall` and should compile without warnings.

```bash
make clean   # remove the executable
```

## Usage

```
./translate -f <filename> -t <task>
```

| Flag | Description |
|------|-------------|
| `-f <filename>` | Path to an input file of logical addresses (one per line) |
| `-t <task>` | Simulation mode: `task1`, `task2`, `task3`, or `task4` |

Arguments may appear in any order. Each flag is expected exactly once.

### Quick Start

```bash
./translate -f cases/task1/spec.txt -t task1
./translate -f cases/task4/basic.txt -t task4
```

---

## Tasks

Each task builds on the previous one. The `-t` flag controls **which output lines are printed**: it does not change the underlying simulation for later tasks, only which parts of the transcript are emitted.

| Task | What it adds |
|------|--------------|
| **task1** | Parse logical addresses into page number and offset |
| **task2** | Page table lookup, frame allocation, physical address computation |
| **task3** | FIFO eviction when all 256 frames are occupied |
| **task4** | TLB lookup/update with LRU replacement and flush-on-eviction |

### Task 1: Logical Address Parser

Reads each address and prints the parsed components. No memory management state is maintained.

### Task 2: Page Table and Frame Allocation

On a page fault, allocates the page to the **lowest-numbered free frame**. Assumes at most 256 distinct pages are referenced, so eviction is never needed.

### Task 3: FIFO Page Replacement

Tracks the order pages were loaded. When memory is full, evicts the **oldest** page before loading the new one. Prints an `evicted-page=...` line before the page-table result whenever an eviction occurs.

### Task 4: TLB

Before consulting the page table, checks the TLB for a valid mapping.

- **TLB hit**: physical address is resolved immediately; no page-fault or eviction lines are printed.
- **TLB miss**: falls through to page table logic (tasks 2/3), then updates the TLB. If the TLB is full, the **least-recently-used** entry is removed.
- **Eviction flush**: if a page evicted from memory still has a TLB entry, that entry is flushed first.

---

## Output Format

All output goes to **stdout**. For each memory access, lines are printed in this strict order:

1. `logical-address=...` (task1)
2. `tlb-hit=...` (task4)
3. `evicted-page=...` (task3/task4, only on eviction)
4. `tlb-flush=...` (task4, only when evicted page was in TLB)
5. `tlb-remove=...` (task4, after a TLB miss)
6. `page-number=...` (task2)

Only lines relevant to the selected task are printed. An empty input file produces no output.

### Line Formats

**Task 1**
```
logical-address=<laddress>,page-number=<pnumber>,offset=<poffset>
```

**Task 2** (after task 1 line)
```
page-number=<pnumber>,page-fault=<pfault>,frame-number=<fnumber>,physical-address=<paddress>
```

**Task 3** (before task 2 line, only on eviction)
```
evicted-page=<epage>,freed-frame=<fframe>
```

**Task 4** (interleaved as described above)
```
tlb-hit=<tlbhit>,page-number=<pnumber>,frame=<fnumber>,physical-address=<paddress>
tlb-flush=<pnumber>,tlb-size=<tsize>
tlb-remove=<rpnumber>,tlb-add=<apnumber>
```

On a TLB miss, `frame` and `physical-address` are the literal string `none`.

### Worked Example: `cases/task1/spec.txt` with `-t task4`

Input (3 addresses):

```
30023
10001
20007
```

Output:

```
logical-address=30023,page-number=7,offset=1351
tlb-hit=0,page-number=7,frame=none,physical-address=none
tlb-remove=none,tlb-add=7
page-number=7,page-fault=1,frame-number=0,physical-address=1351
logical-address=10001,page-number=2,offset=1809
tlb-hit=0,page-number=2,frame=none,physical-address=none
tlb-remove=none,tlb-add=2
page-number=2,page-fault=1,frame-number=1,physical-address=5905
logical-address=20007,page-number=4,offset=3623
tlb-hit=0,page-number=4,frame=none,physical-address=none
tlb-remove=none,tlb-add=4
page-number=4,page-fault=1,frame-number=2,physical-address=11815
```

All three are TLB misses (cold start). Each page is loaded into the next free frame (0, 1, 2).

### Worked Example: FIFO eviction in `cases/task3/spec2.txt`

After loading 276 distinct pages (filling all 256 frames and evicting 20), a repeat access to page 7 is a hit (`page-fault=0`). When page 21 is accessed next, page 7, the first page ever loaded, is evicted:

```
logical-address=30023,page-number=7,offset=1351
page-number=7,page-fault=0,frame-number=0,physical-address=1351
logical-address=90048,page-number=21,offset=4032
evicted-page=7,freed-frame=0
page-number=21,page-fault=1,frame-number=0,physical-address=4032
```

### Worked Example: TLB LRU in `cases/task4/lru.txt`

Pages 0–31 are loaded sequentially, filling the TLB. Re-accessing page 0 is a TLB hit. Loading page 32 evicts TLB entry for page 1 (the LRU entry):

```
logical-address=0,page-number=0,offset=0
tlb-hit=1,page-number=0,frame=0,physical-address=0
logical-address=131072,page-number=32,offset=0
tlb-hit=0,page-number=32,frame=none,physical-address=none
tlb-remove=1,tlb-add=32
page-number=32,page-fault=1,frame-number=32,physical-address=131072
```

---

## Input File Format

Each line contains one 32-bit unsigned integer (decimal) representing a logical address. Lines are processed **in order, one at a time**. There is no header or trailer.

```
30023
10001
20007
```

---

## Project Structure

```
.
├── main.c                  # Entry point and task dispatch
├── Makefile
├── include/                # Shared headers
│   ├── address.h           # Address parsing and translation
│   ├── frame_manager.h     # Free-frame tracking and FIFO queue
│   ├── output.h            # Formatted transcript output
│   ├── page_table.h        # Page table entries
│   └── tlb.h               # TLB lookup, update, flush
├── src/                    # Shared implementations
├── tasks/                  # Per-task simulation loops
│   ├── task1.c             # Parse only
│   ├── task2.c             # + page table
│   ├── task3.c             # + FIFO eviction
│   └── task4.c             # + TLB
├── cases/                  # Visible test suite
└── cases.hidden/           # Extended / stress test suite
```

---

## How Testing Works

### The Basic Idea

Testing is **output-driven**. Each test case is a pair of files:

| File | Role |
|------|------|
| `.txt` (or `.in`) | **Input**: a sequence of logical addresses, one per line |
| `.out` | **Expected transcript**: the exact stdout the simulator must produce |

You run the simulator and pipe its output into `diff` against the `.out` file. If `diff` prints nothing, the test passes. The comparison is **byte-exact**: every line, field name, comma, and value must match.

```bash
./translate -f cases/task1/spec.txt -t task1 | diff - cases/task1/spec.out
```

- **Exit code 0, no output** → pass
- **Any diff lines printed** → fail (shows where your output diverges)

### What the `-t` Flag Means for Tests

The task flag selects which transcript lines your program should emit. The same input file can be run at different task levels:

```bash
# task1: only logical-address lines
./translate -f cases/task1/spec.txt -t task1 | diff - cases/task1/spec.out

# task2: logical-address + page-number lines (same input, more output)
./translate -f cases/task1/spec.txt -t task2 | diff - cases/task2/spec.out
```

This lets tests verify each layer independently before testing the full pipeline.

### Cross-Directory Pairing

Input and expected output do not always live in the same folder. A common pattern is:

- **Input** in `cases/task1/spec.txt`
- **Expected output** in `cases/task2/spec.out`
- **Run as** `./translate -f cases/task1/spec.txt -t task2`

The input file location is arbitrary; what matters is the combination of **input file + task flag + expected .out file**. The `.out` file is always the source of truth.

### Test Directories

| Directory | Purpose |
|-----------|---------|
| `cases/` | Visible tests: smaller, illustrative cases for each task |
| `cases.hidden/` | Extended tests: larger inputs, edge cases, stress scenarios |

Both directories follow the same structure: `cases/<taskN>/` and `cases.hidden/<taskN>/`.

### Reference Files (`.spec`)

Some directories contain `.spec` files (e.g. `cases.hidden/task1/max.spec`). These are **human-readable reference notes** describing how test inputs were constructed: they are **not** used by `diff` and are not expected simulator output. The `.out` file next to them is what you compare against.

---

## What the Tests Exercise

### Task 1: Address Parsing

| Test | What it checks |
|------|----------------|
| `spec` | Canonical 3-address example from the project specification |
| `spec-mask` | Addresses with large upper bits that must be masked away; duplicate logical values after masking |
| `bound` | Boundary values: offset 0, offset 4095, first/last pages, powers of two |
| `max` (hidden) | Maximum valid addresses across the full 4 MB space |
| `rand-255` (hidden) | 255 random addresses: parsing at moderate scale |

### Task 2: Page Table (No Eviction)

| Test | What it checks |
|------|----------------|
| `spec`, `spec-mask`, `bound` | Frame allocation in order (0, 1, 2, …) on first access; `page-fault=0` on repeat |
| `same` | Many accesses to a small set of pages: mostly page-table hits after initial faults |
| `3page` | Three clusters of addresses mapping to three different pages |
| `255` | Exactly 255 unique pages: all fit in physical memory without eviction |
| `255-more` | 256 unique pages: still fits exactly (at the frame limit) |
| `256` (hidden) | 256 pages filling every frame |
| `rand-fill` (hidden) | Random addresses filling memory |
| `rand-255-nomask` (hidden) | Random addresses where upper bits may be non-zero |

### Task 3: FIFO Page Replacement

| Test | What it checks |
|------|----------------|
| `spec2` | Loads 276 pages, then revisits page 7 (hit), then accesses page 21 triggering eviction of page 7 (FIFO) |
| `512` | 512 accesses: sustained eviction pressure |
| `loop` | Cyclic access pattern over 256+ pages, then repeats from the beginning: exercises FIFO ordering over a long reference string |
| `1024` (hidden) | One access per page across the entire 1024-page logical space |
| `repeat-513` (hidden) | 513 repeated references: eviction after frame exhaustion |
| `spec2-extended` (hidden) | Longer variant of the spec2 eviction scenario |

### Task 4: TLB

| Test | What it checks |
|------|----------------|
| `basic` | Simple re-access: second read of same address is a TLB hit |
| `lru` | Fills all 32 TLB slots, verifies LRU eviction (`tlb-remove`) when a 33rd page is accessed |
| `3page` | TLB behaviour with three page clusters and repeated references |
| `spec2` | Full pipeline: TLB + FIFO eviction + flush of evicted TLB entries |
| `42-pages` (hidden) | Moderate TLB turnover across 42 pages |
| `500` (hidden) | 500-address workload |
| `1000` (hidden) | 1000-address stress test |
| `10000` (hidden) | 10,000-address large-scale stress test (input: `10000.in`) |
| `3page-shuf` (hidden) | Shuffled version of the 3-page pattern: TLB must not depend on input order assumptions |

When the same input has multiple `.out` files (e.g. `10000-3.out` and `10000-4.out`), each file is an independent expected transcript. Run `diff` against the specific `.out` you are verifying.

---

## Running Tests

### Single Test

```bash
./translate -f <input.txt> -t <taskN> | diff - <expected.out>
```

### Visible Tests

```bash
# Task 1
./translate -f cases/task1/spec.txt -t task1 | diff - cases/task1/spec.out
./translate -f cases/task1/spec-mask.txt -t task1 | diff - cases/task1/spec-mask.out
./translate -f cases/task1/bound.txt -t task1 | diff - cases/task1/bound.out

# Task 2
./translate -f cases/task1/spec.txt -t task2 | diff - cases/task2/spec.out
./translate -f cases/task1/spec-mask.txt -t task2 | diff - cases/task2/spec-mask.out
./translate -f cases/task1/bound.txt -t task2 | diff - cases/task2/bound.out
./translate -f cases/task2/same.txt -t task2 | diff - cases/task2/same.out
./translate -f cases/task2/3page.txt -t task2 | diff - cases/task2/3page.out
./translate -f cases/task2/255.txt -t task2 | diff - cases/task2/255.out
./translate -f cases/task2/255-more.txt -t task2 | diff - cases/task2/255-more.out
./translate -f cases/task2/custom.txt -t task2 | diff - cases/task2/custom.out

# Task 3
./translate -f cases/task3/spec2.txt -t task3 | diff - cases/task3/spec2.out
./translate -f cases/task3/512.txt -t task3 | diff - cases/task3/512.out
./translate -f cases/task3/loop.txt -t task3 | diff - cases/task3/loop.out

# Task 4
./translate -f cases/task4/basic.txt -t task4 | diff - cases/task4/basic.out
./translate -f cases/task2/3page.txt -t task4 | diff - cases/task4/3page.out
./translate -f cases/task4/lru.txt -t task4 | diff - cases/task4/lru.out
./translate -f cases/task3/spec2.txt -t task4 | diff - cases/task4/spec2.out
```

### Hidden Tests

```bash
# Task 1
./translate -f cases.hidden/task1/bound2.txt -t task1 | diff - cases.hidden/task1/bound2.out
./translate -f cases.hidden/task1/max.txt -t task1 | diff - cases.hidden/task1/max.out
./translate -f cases.hidden/task1/rand-255.txt -t task1 | diff - cases.hidden/task1/rand-255.out

# Task 2
./translate -f cases.hidden/task2/255-more-extended.txt -t task2 | diff - cases.hidden/task2/255-more-extended.out
./translate -f cases.hidden/task2/256.txt -t task2 | diff - cases.hidden/task2/256.out
./translate -f cases.hidden/task2/3page-shuf.txt -t task2 | diff - cases.hidden/task2/3page-shuf.out
./translate -f cases.hidden/task2/rand-255-nomask.txt -t task2 | diff - cases.hidden/task2/rand-255-nomask.out
./translate -f cases.hidden/task2/rand-fill.txt -t task2 | diff - cases.hidden/task2/rand-fill.out
./translate -f cases.hidden/task2/same2.txt -t task2 | diff - cases.hidden/task2/same2.out

# Task 3
./translate -f cases.hidden/task3/1024.txt -t task3 | diff - cases.hidden/task3/1024.out
./translate -f cases.hidden/task3/repeat-513.txt -t task3 | diff - cases.hidden/task3/repeat-513.out
./translate -f cases.hidden/task3/spec2-extended.txt -t task3 | diff - cases.hidden/task3/spec2-extended.out

# Task 4
./translate -f cases.hidden/task3/spec2-extended.txt -t task4 | diff - cases.hidden/task4/spec2-extended.out
./translate -f cases.hidden/task2/3page-shuf.txt -t task4 | diff - cases.hidden/task4/3page-shuf.out
./translate -f cases.hidden/task4/42-pages.txt -t task4 | diff - cases.hidden/task4/42-pages.out
./translate -f cases.hidden/task4/500.txt -t task4 | diff - cases.hidden/task4/500.out
./translate -f cases.hidden/task4/comp30023/1000.txt -t task4 | diff - cases.hidden/task4/comp30023/1000.out
./translate -f cases.hidden/task4/🅒🅞🅜🅟❸⓿⓿❷❸\/1000.txt -t task4 | diff - cases.hidden/task4/🅒🅞🅜🅟❸⓿⓿❷❸\/1000.out
./translate -f cases.hidden/task4/10000.in -t task4 | diff - cases.hidden/task4/10000-3.out
./translate -f cases.hidden/task4/10000.in -t task4 | diff - cases.hidden/task4/10000-4.out
```

### Run All Tests

```bash
make -B

# Visible: every .txt with a matching .out in the same task folder
for task in task1 task2 task3 task4; do
  for txt in cases/$task/*.txt; do
    base=$(basename "$txt" .txt)
    out="cases/$task/${base}.out"
    [ -f "$out" ] && ./translate -f "$txt" -t "$task" | diff -q - "$out" && echo "PASS cases/$task/$base"
  done
done

# Hidden: same pattern for .txt inputs
for txt in cases.hidden/*/*.txt; do
  dir=$(dirname "$txt")
  task=$(basename "$dir")
  base=$(basename "$txt" .txt)
  out="$dir/${base}.out"
  [ -f "$out" ] && ./translate -f "$txt" -t "$task" | diff -q - "$out" && echo "PASS $txt"
done
```

### Debugging a Failing Test

```bash
# See only the first difference
./translate -f cases/task3/spec2.txt -t task3 | diff - cases/task3/spec2.out | head -20

# Save your output for inspection
./translate -f cases/task3/spec2.txt -t task3 > /tmp/my.out
diff cases/task3/spec2.out /tmp/my.out
```

Look for:

- Wrong line **ordering** (transcript order is strict)
- Missing or extra lines (e.g. forgetting `evicted-page` or printing it on a TLB hit)
- Wrong `page-fault` value (1 on first access, 0 on repeat)
- Wrong frame number (must use lowest free frame; FIFO must evict oldest)
- Wrong TLB LRU victim (`tlb-remove` must be the least-recently-used entry)
- Upper-bit masking errors (compare `spec-mask` output carefully)
