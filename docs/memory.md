# Project Memory & Knowledge Base

**Project Name:** Embedded Network Protocol Simulator and Test Framework (ENP)  
**Version Specification:** Baseline 1.000000  
**Project Category:** Systems software / network protocol simulation / automated validation  
**Target Platform:** Linux x86_64 / macOS (C17 / POSIX)  
**Last Updated:** Synchronized with all `docs/*.md` specifications & Phase IV Freeze Gates  

---

## 1. Project Purpose & Boundary (`docs/prd.md`)
- **Primary Goal:** A deterministic, host-executed software system simulating the receive path of an embedded Ethernet-capable device, validated via automated test suites without requiring physical hardware.
- **Simulation Pipeline Scope:**
  `Traffic Source -> Virtual Link / Input Channel -> Frame Reception -> RX Descriptor Ring (simulated DMA) -> Packet Buffer Pool -> Bounded Processing Queue -> Frame Parser -> Validation / Classification / Statistics / Error Reporting -> Test Observability Layer`
- **Core Boundaries:**
  - Begins when a complete frame is offered to the virtual network interface.
  - Ends when frame is: (1) accepted & classified, (2) dropped for defined reason, or (3) rejected due to resource/config constraint.
- **Explicit Non-Goals (v1.000000):** Real NIC drivers, physical PHY electrical/timing, real DMA hardware, TCP, UDP, full IP/ARP stacks, switch forwarding, VLAN handling, CRC/FCS generation/validation, multithreaded execution, IXIA integration.
- **Operating Modes:**
  1. *Single-frame mode:* Inject 1 frame & get structured result.
  2. *Batch mode:* Inject finite ordered sequence & generate aggregate stats.
  3. *Stress mode:* Configurable pressure exercising descriptor/buffer/queue exhaustion, malformed frames, and recovery.
  4. *Regression-test mode:* Execute predefined automated tests emitting machine-readable results (JSONL).

---

## 2. Technical Specifications & Functional Requirements (`docs/prd.md`)

### 2.1 Frame & Header Parsing
- **Frame Metadata:** `id` (uint64_t), `byte_length` (size_t), `injection_sequence` (uint64_t), `processing_status`, `drop_reason`. Raw bytes are immutable after injection.
- **Ethernet II Parser:** 
  - Destination MAC (6 bytes)
  - Source MAC (6 bytes)
  - EtherType (2 bytes, big-endian)
  - Payload offset & payload length
  - Minimum header size = 14 bytes (frames < 14 bytes rejected as `FRAME_TOO_SHORT`).

### 2.2 Classification Rules
- **Destination Classification:**
  - `LOCAL_UNICAST`: Matches configurable `local_mac`.
  - `BROADCAST`: `FF:FF:FF:FF:FF:FF`
  - `MULTICAST`: Multicast bit set in first octet (`mac[0] & 0x01`).
  - `FOREIGN_UNICAST`: Unicast MAC not matching `local_mac` (droppable via `drop_foreign_unicast` config).
- **EtherType Classification:**
  - IPv4: `0x0800`
  - ARP: `0x0806`
  - IPv6: `0x86DD`
  - Unknown EtherType

### 2.3 Descriptor Ring & State Machine
- Fixed capacity ring modeling DMA ownership transitions.
- **Descriptor States:**
  - `AVAILABLE` (ring slot free)
  - `HARDWARE_OWNED` (emulated DMA write in progress)
  - `SOFTWARE_OWNED` (frame received, ready for processing)
  - `PROCESSING` (active parsing/classification)
- **Legal State Transitions:**
  `AVAILABLE -> HARDWARE_OWNED -> SOFTWARE_OWNED -> PROCESSING -> AVAILABLE`

### 2.4 Packet Buffer Pool & Bounded Processing Queue
- Bounded capacity pool of fixed maximum frame size (zero `malloc`/`free` during frame processing).
- Bounded FIFO processing queue (`processing_queue_capacity`). Queue overflow returns explicit `QUEUE_FULL` drop.

### 2.5 Terminal Drop Reasons
- `NONE`
- `FRAME_TOO_SHORT` (< 14 bytes)
- `FRAME_TOO_LARGE` (> max frame size)
- `FOREIGN_UNICAST`
- `DESCRIPTOR_UNAVAILABLE`
- `BUFFER_UNAVAILABLE`
- `QUEUE_FULL`
- `INVALID_STATE`
- `INTERNAL_ERROR`

### 2.6 Statistics & Invariants
- Fixed-width integer counters (`uint64_t`):
  `frames_injected`, `frames_accepted`, `frames_dropped`, `frames_malformed`, `frames_foreign_unicast`, `frames_unknown_ethertype`, `descriptor_exhaustion`, `buffer_exhaustion`, `queue_overflow`, `internal_errors`.
- **System Invariant:** `frames_injected = frames_accepted + frames_dropped` (must hold exactly for all processing runs).

---

## 3. Engineering Rules & Guidelines (`docs/rules.md`)
- Standard C17 (`-Wall -Wextra -Wpedantic -Werror`).
- Zero dynamic allocation (`malloc`/`free`) in the core receive path.
- No unchecked string/memory operations (`strcpy`, `sprintf`, unvalidated `memcpy`).
- No global mutable state (pass explicit `ens_simulator_t *` context).
- Deterministic cleanup on error paths.

---

## 4. Implementation Log

### 4.1 Phase II.1–II.9 Completed
- **Core Library & Orchestrator:** Implemented `include/ens/*.h` and `src/*.c` for config, error, frame, ethernet, descriptor, ring, buffer_pool, classifier, queue, statistics, and simulator.
- **CLI Adapter:** JSONL streaming parser and human diagnostic printer in `src/main.c`.
- **Test Suites:** 19 C unit tests (`tests/c/`) and 4 Python integration tests (`tools/run_pytest.py`).

### 4.2 Phase IV Completed (CI Deployment, Static Analysis & Tag)
- **GitHub Actions (`.github/workflows/ci.yml`):** 5-job workflow: GCC build, Clang build, ASan/UBSan, Python integration, `cppcheck` static analysis.
- **Documentation Package (`README.md`):** Authoritative guide covering boundaries, usage examples, and architecture.
- **Release Baseline Tag (`v1.000000`):** Created, committed to Git, and verified.
