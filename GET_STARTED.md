# Getting Started — liboqs `0.16.0` + NIST Round 3 Signatures

This fork is pinned strictly to the official **liboqs `0.16.0`** release (`5a1a854b`) with **only** the 8 NIST Additional Signatures Round-3 families layered on top (**109 Round-3 parameter sets**, **290 signature algorithms total**).

- **Official upstream Round-3 updates:** MAYO, MQOM v3, SNOVA, UOV
- **Custom Round-3 integrations (`src/round3bin/`):** FAEST, QR-UOV, SDitH, SQIsign (plus extra AVX2/GFNI/AVX-512/SSSE3 implementations)
- **More details:** [README.md](README.md) · [scripts/copy_from_upstream/round3/README.md](scripts/copy_from_upstream/round3/README.md) · [docs/round3_spec_size_comparison.md](docs/round3_spec_size_comparison.md)

---

## 1. Prerequisites

On Debian / Ubuntu:

```bash
sudo apt update
sudo apt install -y cmake ninja-build build-essential libssl-dev python3
```

Optional (only needed if running the full `pytest` suite or regenerating Round-3 files):

```bash
pip install -r requirements.txt
# For scripts/copy_from_upstream/round3/ regeneration:
pip install -r scripts/copy_from_upstream/requirements.txt
```

---

## 2. Building `liboqs` (`scripts/build_round3.sh`)

[`scripts/build_round3.sh`](scripts/build_round3.sh) configures, compiles, and symlinks `./build -> build-<opt>` (which [`tools/test_sig/Makefile`](tools/test_sig/Makefile) and `pytest` expect by default).

### Quick Start

```bash
# Default native build (recommended for benchmarking on this host)
./scripts/build_round3.sh --opt native

# Clean rebuild
./scripts/build_round3.sh --opt native --clean

# Build + run all 109 Round-3 functional tests + KAT verification
./scripts/build_round3.sh --opt native --clean --test --kat
```

### Optimization Presets (`--opt`)

| Preset | CMake Flags | What Gets Built | Build Dir |
|---|---|---|---|
| `native` *(default)* | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=auto` (`-march=native`) | Best implementations supported by this machine | `build-native/` |
| `ref` | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=generic`, `OQS_REFERENCE_BUILD=ON` | Submitters' portable C reference implementations only | `build-ref/` |
| `portable` | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=generic` | Portable optimized C only (no AVX2/AVX-512/NEON) | `build-portable/` |
| `avx2` | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=haswell` | x86-64 AVX2/BMI2/AES-NI/PCLMUL/POPCNT (no GFNI/AVX-512) | `build-avx2/` |
| `avx2-gfni` | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=alderlake` | AVX2 + GFNI (enables UOV/SNOVA `gfni`) | `build-avx2-gfni/` |
| `avx512` | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=icelake-server` | AVX-512 F/BW/DQ/VL/VBMI/VPOPCNTDQ + GFNI + VAES (enables MAYO `gfni`, MQOM `avx512`) | `build-avx512/` |
| `neon` | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=auto` (`-mcpu=native`) | ARM64 NEON (`aarch64` hosts only) | `build-neon/` |
| `dist` | `OQS_DIST_BUILD=ON`, `OQS_OPT_TARGET=auto` | All arch implementations compiled with runtime CPU dispatch | `build-dist/` |

> [!NOTE]
> **FAEST benchmarking caveat:** On recent GCC versions, `-march=haswell` (`--opt avx2`) does not enable AES-NI, causing FAEST to fall back to portable constant-time AES (~20–30× slower). Use `--opt native` or `--opt dist` for representative FAEST numbers.

### Useful Build Options

```bash
# Build only specific Round-3 families (still builds standard 0.16.0 KEMs/SIGs)
./scripts/build_round3.sh --opt avx2 --only qruov,sdith

# Prefer memory-optimized implementations where available (MQOM, SNOVA)
./scripts/build_round3.sh --opt native --memopt

# Library only (skip building tests/benchmarks; cannot combine with --test)
./scripts/build_round3.sh --opt native --lib-only

# Custom build directory, Debug symbols, job count, or extra CMake flags
./scripts/build_round3.sh --opt native -t Debug -j 16 -b build-debug -- -DBUILD_SHARED_LIBS=ON

# Print CMake commands without running them
./scripts/build_round3.sh --opt ref --dry-run
```

### Equivalent Manual CMake Build

If you prefer calling `cmake` directly instead of `scripts/build_round3.sh`:

```bash
cmake -G Ninja -B build-native -DCMAKE_BUILD_TYPE=Release -DOQS_DIST_BUILD=OFF -DOQS_OPT_TARGET=auto
cmake --build build-native --parallel "$(nproc)"
ln -sfn build-native build
```

---

## 3. Testing & Verification

### A. Round-3 Build + Functional + KAT Suite (`build_round3.sh`)

Runs both [`tools/test_sig/test_sig.c`](tools/test_sig/test_sig.c) and [`tests/test_sig.c`](tests/test_sig.c) (plus SHA-256 KAT matching against [`tests/KATs/sig/kats.json`](tests/KATs/sig/kats.json) when `--kat` is passed):

```bash
# Full Round-3 check (all 109 variants)
./scripts/build_round3.sh --opt native --test --kat

# Only specific families or regex-matched variants
./scripts/build_round3.sh --opt native --only faest,sqisign --test --kat
./scripts/build_round3.sh --opt native --test --kat --filter '^MQOM3_cat1|^MAYO-'

# Tune parallelism and per-algorithm timeout (default: min(jobs, 8) and 600s)
./scripts/build_round3.sh --opt native --test --kat --test-jobs 4 --timeout 300
```

Per-algorithm logs are saved to `<build-dir>/round3_test_logs/`.

### B. Standalone `OQS_SIG` Test Harness (`tools/test_sig/run.sh`)

[`tools/test_sig/run.sh`](tools/test_sig/run.sh) compiles [`tools/test_sig/test_sig.c`](tools/test_sig/test_sig.c) against `./build` (or `-b <dir>`). It verifies keypair generation, small & large message sign/verify, bit-flip rejection, and buffer guard bytes, and prints PK/SK/signature sizes:

```bash
# List all 290+ signature algorithms, enabled status, and sizes
./tools/test_sig/run.sh --list

# Test a single algorithm (verbose output with sizes)
./tools/test_sig/run.sh FAEST-128s

# Test every enabled signature algorithm (KEMs excluded; runs all 290 sigs)
./tools/test_sig/run.sh --all

# Compile harness with AddressSanitizer + UBSan (requires ASan build or compatible flags)
./tools/test_sig/run.sh --asan SQIsign-p324-3

# Point to a non-default build directory and force rebuild
./tools/test_sig/run.sh -b build-ref -r --all
```

### C. Built-in `liboqs` Test, KAT, and Speed Binaries (`./build/tests/`)

Every non-`--lib-only` build produces the standard upstream binaries under `./build/tests/`:

```bash
# Functional tests (keygen, sign/verify, wrong-key/tampered-sig rejection, context strings)
./build/tests/test_sig ML-DSA-65
./build/tests/test_sig FAEST-128f
./build/tests/test_kem ML-KEM-768

# Known-Answer Tests (single record, or --all for all 100 NIST KAT records)
./build/tests/kat_sig MAYO-1
./build/tests/kat_sig qruov1q127l3v156m54aes --all

# Microbenchmarks (ops/sec & CPU cycles)
./build/tests/speed_sig MAYO-1
./build/tests/speed_kem ML-KEM-768

# Print build configuration & algorithm info
./build/tests/dump_alg_info
```

### D. Full Upstream `pytest` Suite

Uses `./build` by default (override with `OQS_BUILD_DIR=<dir>`):

```bash
# Run the full pytest suite
python3 -m pytest -n auto

# Run against a specific build directory
OQS_BUILD_DIR=build-ref python3 -m pytest -n auto

# Targeted test files
python3 -m pytest tests/test_kat.py -n auto       # First KAT per enabled alg
python3 -m pytest tests/test_kat_all.py -n auto   # All 100 KATs per enabled alg (slow)
python3 -m pytest tests/test_binary.py            # Exported symbol namespace checks
python3 -m pytest tests/test_code_conventions.py  # SPDX / memory function checks
```

---

## 4. Regenerating Round-3 Code & Docs (Only If Modifying `src/round3bin/` or Patches)

Do **not** hand-edit files under `src/sig/<family>/`, `src/sig/sig.{c,h}`, `.CMake/alg_support.cmake`, or `src/oqsconfig.h.cmake`. To regenerate from [`src/round3bin/`](src/round3bin) and [`scripts/copy_from_upstream/patches/`](scripts/copy_from_upstream/patches):

```bash
./scripts/copy_from_upstream/round3/copy_from_upstream_round3.sh
python3 scripts/copy_from_upstream/round3/sync_round3_docs.py
./scripts/copy_from_upstream/round3/copy_from_upstream_round3.sh
```
