# Embedded Network Protocol Simulator and Test Framework (ENP)

**Version Baseline:** 1.000000  
**Status:** Complete & Verified Baseline  
**Language Standard:** C17  
**Build System:** GNU Make  

---

## 1. Executive Summary

The **Embedded Network Protocol Simulator and Test Framework (ENP)** is a deterministic, host-executed software system simulating the receive path of an embedded Ethernet-capable device.

It models embedded software resource boundaries—specifically receive descriptor ring ownership transitions, bounded packet buffer pools, zero dynamic memory allocations in frame processing, Ethernet II parsing, classification, and counter metrics—validated through automated unit and integration tests.

---

## 2. Simulation Boundary

### What Is Simulated
- **Ethernet II Frame Ingestion:** Ingest raw serialized Ethernet frames.
- **RX Descriptor Ring:** Fixed-capacity descriptor ring modeling hardware/software ownership transitions (`AVAILABLE -> HARDWARE_OWNED -> SOFTWARE_OWNED -> PROCESSING -> AVAILABLE`).
- **Packet Buffer Pool:** Static bounded buffer pool with zero runtime `malloc`/`free` calls.
- **Ethernet II Parser:** Header size validation (>= 14 bytes), MAC address extraction, and EtherType parsing.
- **Classification:** Destination MAC (Local Unicast, Broadcast `FF:FF:FF:FF:FF:FF`, Multicast, Foreign Unicast) and EtherType (`IPv4 0x0800`, `ARP 0x0806`, `IPv6 0x86DD`, `Unknown`).
- **Deterministic Statistics:** Fixed-width integer metrics satisfying the exact system invariant:
  $$\text{frames\_injected} = \text{frames\_accepted} + \text{frames\_dropped}$$
- **Resource Exhaustion:** Predictable, observable drop behavior on ring or buffer pool capacity limits.

### What Is NOT Simulated
- Real NIC hardware or PHY physical/electrical behavior.
- Real DMA hardware engines.
- Physical-layer signal timing.
- Full TCP/IP network protocol stacks.
- Ethernet switch forwarding or VLAN tagging.
- IXIA / hardware traffic generator integration.

---

## 3. System Requirements

- **Operating System:** Linux x86_64 or macOS.
- **C Compiler:** GCC or Clang supporting `-std=c17`.
- **Build Tool:** GNU Make.
- **Python:** Python 3.12+ (for integration tests and fixture generators).

---

## 4. Build Instructions

To perform a clean build of the simulator library and CLI executable:

```bash
make clean
make all
```

Build targets:
- `make` / `make all`: Standard build in C17 mode with strict warnings (`-Wall -Wextra -Wpedantic -Werror`).
- `make debug`: Debug build with symbol tables (`-O0 -g -DDEBUG`).
- `make release`: Optimized release build (`-O2 -DNDEBUG`).
- `make clean`: Remove build directory contents.

---

## 5. Running Tests & Memory Verification

Run the full C unit test and Python integration test suite:

```bash
make test
```

Run AddressSanitizer (ASan) and UndefinedBehaviorSanitizer (UBSan):

```bash
make sanitize
```

Run the complete strict check pipeline (clean build + ASan/UBSan + Python integration tests):

```bash
./tools/check.sh
```

---

## 6. Simulator Usage & CLI Interface

The simulator executable (`./build/ens_sim`) accepts JSON Lines (JSONL) formatted frames via `stdin` or a file stream.

### Streaming JSONL Ingestion (Default Output)
```bash
echo '{"id":1,"frame_hex":"0200000000011020304050600800DEADBEEF"}' | ./build/ens_sim
```

**JSON Output:**
```json
{"id":1,"seq":1,"result":"ACCEPTED","drop_reason":"NONE","destination":"LOCAL_UNICAST","ethertype":"IPV4","descriptor":0,"buffer":0}
```

### Human Diagnostic View (`--human` / `-h`)
```bash
echo '{"id":1,"frame_hex":"0200000000011020304050600800DEADBEEF"}' | ./build/ens_sim --human
```

**Human Diagnostic Output:**
```text
FRAME 000001
  length        : 18
  dst           : 02:00:00:00:00:01  [LOCAL_UNICAST]
  src           : 10:20:30:40:50:60
  ethertype     : IPV4
  descriptor    : 0
  result        : ACCEPTED
  drop_reason   : NONE
```

### Batch Ingestion with Summary Report (`--file` & `--summary`)
```bash
./build/ens_sim --file tests/fixtures/valid_ipv4.jsonl --summary
```

**Summary Output:**
```text
RUN SUMMARY
-----------
frames injected        2
frames accepted        2
frames dropped         0

drop reasons
  frame too short            0
  descriptor unavailable     0
  buffer unavailable         0
  foreign unicast            0
  queue full                 0

resource state
  descriptors free           8 / 8
  buffers free               16 / 16

invariant
  injected == accepted + dropped   PASS
```

---

## 7. System Architecture

```text
Traffic Source (JSONL / Fixtures)
       |
       v
CLI Adapter (Input Validation & JSON Parser)
       |
       v
Virtual NIC RX Admission
       |
       v
RX Descriptor Ring (Ownership Transitions)
       |
       v
Packet Buffer Pool (Bounded Static Storage)
       |
       v
RX Processing Engine
  ├── Ethernet II Parser
  ├── Destination MAC Classifier
  └── EtherType Classifier
       |
       v
Result Decision & Invariant Statistics Update
       |
       v
Deterministic Resource Release (Descriptor & Buffer)
       |
       v
Structured JSONL Output
```

---

## 8. Testing Architecture

```text
C Unit Tests (tests/c/)
       +
Python Integration Tests (tools/run_pytest.py)
       +
Memory Sanitizers (ASan + UBSan via `make sanitize`)
       +
GitHub Actions CI Pipeline (.github/workflows/ci.yml)
```

---

## 9. Repository Structure

```text
embedded-network-protocol-simulator/
├── README.md                 # Product documentation & usage guide
├── LICENSE                   # Software license
├── Makefile                  # Multi-target GNU Makefile
├── .gitignore                # Git exclusion rules
├── .github/
│   └── workflows/
│       └── ci.yml            # GitHub Actions CI multi-job workflow
├── docs/                     # Baseline specification package
│   ├── prd.md
│   ├── architecture.md
│   ├── rules.md
│   ├── phases.md
│   ├── design.md
│   ├── memory.md             # Persistent memory log
│   ├── phase_iv_implementation_plan.md
│   └── walkthrough.md
├── include/ens/              # Public C17 header definitions
│   ├── config.h
│   ├── types.h
│   ├── result.h
│   ├── frame.h
│   ├── descriptor.h
│   ├── buffer_pool.h
│   ├── ring.h
│   ├── ethernet.h
│   ├── classifier.h
│   ├── statistics.h
│   ├── simulator.h
│   └── error.h
├── src/                      # C17 module implementations
│   ├── main.c
│   ├── config.c
│   ├── frame.c
│   ├── descriptor.c
│   ├── buffer_pool.c
│   ├── ring.c
│   ├── ethernet.c
│   ├── classifier.c
│   ├── statistics.c
│   ├── simulator.c
│   └── error.c
├── tests/
│   ├── c/                    # C unit test suite & test framework
│   ├── python/               # Integration tests
│   └── fixtures/             # JSONL frame test fixtures
└── tools/                    # Verification scripts & generators
    ├── generate_frames.py
    ├── run_pytest.py
    ├── run_tests.sh
    └── check.sh
```

---

## 10. Release Baseline

This repository marks the **v1.000000 Baseline Release** of the Embedded Network Protocol Simulator and Test Framework.

All code passes clean build requirements under standard C17, clean execution under AddressSanitizer and UndefinedBehaviorSanitizer, and 100% pass rates across C unit tests and Python integration test suites.
