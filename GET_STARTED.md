# Getting Started — liboqs `0.16.0` + NIST Round 2 Signatures

This fork is pinned strictly to the official **liboqs `0.16.0`** release (`5a1a854b`) with **only** the 8 NIST Additional Signatures Round-2 families layered on top (**141 Round-2 parameter sets**: FAEST 12, MAYO 4, MQOM 36, QR-UOV 24, SDitH 6, SNOVA 44, SQIsign 3, UOV 12).

- **Upstream repositories at their Round-2 versions (KAT-identical to `src/round2bin/`):** MAYO, MQOM v2, SNOVA, UOV, with every Round-2 parameter set and implementation the authors ship. SNOVA's `avx2` code comes from the NIST package itself and is not constant-time ([details](scripts/copy_from_upstream/round2/README.md#notes))
- **Custom Round-2 integrations (`src/round2bin/`):** FAEST (incl. the C++23 AVX2 implementation), QR-UOV, SDitH, SQIsign
- **More details:** [README.md](README.md) · [scripts/copy_from_upstream/round2/README.md](scripts/copy_from_upstream/round2/README.md) · [docs/round2_spec_size_comparison.md](docs/round2_spec_size_comparison.md)

---

## 1. Prerequisites

On Debian / Ubuntu (x86-64 or ARM64):

```bash
sudo apt update
sudo apt install -y cmake ninja-build build-essential g++ libssl-dev python3
```

On macOS (Apple Silicon M1–M4 or Intel):

```bash
# Apple's compiler toolchain (clang, make, ld)
xcode-select --install

# Homebrew (https://brew.sh). bash is needed because macOS ships bash 3.2, and
# scripts/build_round2.sh needs bash >= 4 (associative arrays, mapfile, wait -n)
brew install cmake ninja openssl@3 bash coreutils python3

# openssl@3 is keg-only, so tell CMake where it lives (add to ~/.zshrc to make it stick)
export OPENSSL_ROOT_DIR="$(brew --prefix openssl@3)"
```
<br>

<details>
<summary><strong>Using MacPorts instead of Homebrew</strong></summary>

```bash
sudo port install cmake ninja openssl3 bash coreutils python312
```

CMake searches `/opt/local` by default, so there's no need to set `OPENSSL_ROOT_DIR`.
</details>

> [!NOTE]
> **macOS notes:**
> - The scripts start with `#!/usr/bin/env bash`, so the Homebrew/MacPorts `bash` must come before `/bin/bash` on your `PATH`. Check with `bash --version`.
> - `coreutils` provides `timeout` and `sha256sum`, which `--test` and `--kat` use. Recent macOS releases include both, but older ones don't.
> - `nproc` doesn't exist on macOS. Where this guide uses `$(nproc)`, use `$(sysctl -n hw.ncpu)` instead. `build_round3.sh` already falls back to it.
> - **On Apple Silicon, use `--opt native` or `--opt neon`** (both pass `-mcpu=native` and build the ARM64/NEON implementations), or use `ref`/`portable`. The `avx2`, `avx2-gfni`, and `avx512` presets are x86-only.

Optional (only needed if running the full `pytest` suite or regenerating Round-2 files):

```bash
pip install -r requirements.txt
# For scripts/copy_from_upstream/round2/ regeneration:
pip install -r scripts/copy_from_upstream/requirements.txt
```

---

## 2. Building `liboqs` (`scripts/build_round2.sh`)

[`scripts/build_round2.sh`](scripts/build_round2.sh) configures, compiles, and symlinks `./build -> build-<opt>` (which [`tools/test_sig/Makefile`](tools/test_sig/Makefile) and `pytest` expect by default).

### Quick Start

```bash
# Default native build (recommended for benchmarking on this host)
./scripts/build_round2.sh --opt native

# Clean rebuild
./scripts/build_round2.sh --opt native --clean

# Build + run all 141 Round-2 functional tests + KAT verification
./scripts/build_round2.sh --opt native --clean --test --kat

# ARM64 (Apple Silicon M1–M4, Linux on ARM): build the NEON implementations and test them
./scripts/build_round2.sh --opt neon --clean --test --kat
```

### Optimization Presets (`--opt`)

| Preset | CMake Flags | What Gets Built | Build Dir |
|---|---|---|---|
| `native` *(default)* | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=auto` (`-march=native`) | Best implementations supported by this machine | `build-native/` |
| `ref` (x86-64 Linux) | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=x86-64-v2`, `OQS_REFERENCE_BUILD=ON`, `OQS_ACCEL_SYMMETRIC=ON`, `OQS_USE_SSSE3_INSTRUCTIONS=OFF` | Submitters' reference implementations, with AES and SHA-3 accelerated | `build-ref/` |
| `ref` (elsewhere) | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=generic`, `OQS_REFERENCE_BUILD=ON` | Submitters' portable C reference implementations only | `build-ref/` |
| `portable` | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=generic` | Portable optimized C only (no AVX2/AVX-512/NEON) | `build-portable/` |
| `avx2` | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=haswell` | x86-64 AVX2/BMI2/PCLMUL/POPCNT (no AES-NI/ADX with GCC, no GFNI/AVX-512) | `build-avx2/` |
| `avx2-gfni` | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=alderlake` | AVX2 + AES-NI + ADX + GFNI (enables UOV `gfni`) | `build-avx2-gfni/` |
| `avx512` | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=icelake-server` | AVX-512 F/BW/DQ/VL/VBMI/VPOPCNTDQ/VNNI + GFNI + VAES (enables MQOM `avx512`, QR-UOV `avx512`) | `build-avx512/` |
| `neon` | `OQS_DIST_BUILD=OFF`, `OQS_OPT_TARGET=auto` (`-mcpu=native`) | ARM64 NEON (`aarch64`/`arm64` hosts only, including Apple Silicon) | `build-neon/` |
| `dist` | `OQS_DIST_BUILD=ON`, `OQS_OPT_TARGET=auto` | All arch implementations compiled with runtime CPU dispatch | `build-dist/` |

> [!NOTE]
> **`--opt avx2` caveat:** GCC's `-march=haswell` enables neither AES-NI nor ADX, so the SDitH and FAEST `avx2` implementations (AES-NI) and the SQIsign `broadwell` implementation (ADX) are not built by `--opt avx2`. Use `--opt avx2-gfni`, `--opt native` or `--opt dist` for them.
>
> **FAEST:** the reference implementation is plain C. Its AES and Rijndael use AES-NI when the build targets it (`--opt ref` on x86-64 Linux does), through the authors' own later code (Round-3 package and faest-ref v3.0.3), and constant-time software AES otherwise. The authors' optimized code is the C++23 AVX2 implementation (`avx2`, needs a C++23 compiler, e.g. GCC ≥ 13 / Clang ≥ 17). It is much faster, and with software AES the gap is about two orders of magnitude.
>
> **FAEST on non-x86 (ARM64 / Apple Silicon):** the `avx2` implementation is x86-only, so ARM builds use the reference implementation. There, the integration turns on the submitters' own optional OpenSSL backend for AES (`HAVE_OPENSSL` in the reference `aes.c` and `owf.c`), so the PRG and the one-way function run on OpenSSL's hardware AES (ARMv8 Crypto Extensions) instead of constant-time software AES. This happens only when liboqs uses OpenSSL for AES (`OQS_USE_OPENSSL` + `OQS_USE_AES_OPENSSL`, the defaults) and not with `OQS_DLOPEN_OPENSSL`. Output is unchanged (KAT-verified), and x86 builds are unaffected. When reporting ARM numbers, describe the implementation as "FAEST reference + OpenSSL AES" and give the OpenSSL version.

### Useful Build Options

```bash
# Build only specific Round-2 families (still builds standard 0.16.0 KEMs/SIGs)
./scripts/build_round2.sh --opt avx2 --only qruov,sdith

# Prefer memory-optimized implementations where available (MQOM, SNOVA)
./scripts/build_round2.sh --opt native --memopt

# Library only (skip building tests/benchmarks; cannot combine with --test)
./scripts/build_round2.sh --opt native --lib-only

# Custom build directory, Debug symbols, job count, or extra CMake flags
./scripts/build_round2.sh --opt native -t Debug -j 16 -b build-debug -- -DBUILD_SHARED_LIBS=ON

# Print CMake commands without running them
./scripts/build_round2.sh --opt ref --dry-run
```

### Equivalent Manual CMake Build

If you prefer calling `cmake` directly instead of `scripts/build_round2.sh`:

```bash
cmake -G Ninja -B build-native -DCMAKE_BUILD_TYPE=Release -DOQS_DIST_BUILD=OFF -DOQS_OPT_TARGET=auto
cmake --build build-native --parallel "$(nproc)"   # macOS: "$(sysctl -n hw.ncpu)"
ln -sfn build-native build
```

> [!NOTE]
> **Linux on ARM64 with SHA3** (Apple Silicon VMs, AWS Graviton3/4, Neoverse V1/V2): upstream liboqs 0.16.0's deprecated Kyber `aarch64` code fails to assemble with GNU `as` on these CPUs. `build_round2.sh` handles this automatically. With plain CMake, add `-DOQS_ENABLE_KEM_kyber_512_aarch64=OFF -DOQS_ENABLE_KEM_kyber_768_aarch64=OFF -DOQS_ENABLE_KEM_kyber_1024_aarch64=OFF`.

---

## 3. Testing & Verification

### A. Round-2 Build + Functional + KAT Suite (`build_round2.sh`)

Runs both [`tools/test_sig/test_sig.c`](tools/test_sig/test_sig.c) and [`tests/test_sig.c`](tests/test_sig.c) (plus SHA-256 KAT matching against [`tests/KATs/sig/kats.json`](tests/KATs/sig/kats.json) when `--kat` is passed):

```bash
# Full Round-2 check (all 141 variants)
./scripts/build_round2.sh --opt native --test --kat

# Only specific families or regex-matched variants
./scripts/build_round2.sh --opt native --only faest,sqisign --test --kat
./scripts/build_round2.sh --opt native --test --kat --filter '^MQOM2_cat1|^MAYO-'

# Tune parallelism and per-algorithm timeout (default: min(jobs, 8) and 600s)
./scripts/build_round2.sh --opt native --test --kat --test-jobs 4 --timeout 300
```

Per-algorithm logs are saved to `<build-dir>/round2_test_logs/`.

### B. Standalone `OQS_SIG` Test Harness (`tools/test_sig/run.sh`)

[`tools/test_sig/run.sh`](tools/test_sig/run.sh) compiles [`tools/test_sig/test_sig.c`](tools/test_sig/test_sig.c) against `./build` (or `-b <dir>`). It verifies keypair generation, small & large message sign/verify, bit-flip rejection, and buffer guard bytes, and prints PK/SK/signature sizes.

It also checks that every algorithm really uses fresh randomness:

- **Within one run:** 5 keypairs per algorithm (change with `-n`). All public keys and all secret keys must differ. 5 signatures of the same message under one key must all verify. They must also all differ, unless the scheme signs deterministically: if all 5 are identical, the run passes and shows `sigs=determ`. A partial repeat fails.
- **Across runs:** two separate processes each generate one keypair per algorithm, and the keys must differ. This catches an RNG that is seeded with a fixed value at start-up (for example, the deterministic NIST-KAT DRBG left switched on). Such an RNG gives the same keys on every run while each single run still looks fine. Skip with `--no-cross-process`.


```bash
# List all signature algorithms, enabled status, and sizes
./tools/test_sig/run.sh --list

# Test a single algorithm (verbose output with sizes)
./tools/test_sig/run.sh FAEST-128s

# Test every enabled signature algorithm (KEMs excluded)
./tools/test_sig/run.sh --all

# Compile harness with AddressSanitizer + UBSan (requires ASan build or compatible flags)
./tools/test_sig/run.sh --asan SQIsign-lvl1

# Point to a non-default build directory and force rebuild
./tools/test_sig/run.sh -b build-ref -r --all

# More rounds for the uniqueness check (default 5)
./tools/test_sig/run.sh -n 10 --all
```

In `--all` mode each line ends with `unique x5 sigs=random` (or `sigs=determ`), and the run finishes with a `Cross-process:` PASS/FAIL line.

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

## 4. Regenerating Round-2 Code & Docs (Only If Modifying the Integration Patches)

Do **not** hand-edit files under `src/sig/<family>/`, `src/sig/sig.{c,h}`, `.CMake/alg_support.cmake`, or `src/oqsconfig.h.cmake`. Also leave [`src/round2bin/`](src/round2bin) alone: it holds the submitters' original Round-2 packages, and [`copy_from_upstream.yml`](scripts/copy_from_upstream/copy_from_upstream.yml) pins their exact commit SHAs (`round2bin.local/*`). Put every liboqs-specific change, including fixes to submitter code, in [`scripts/copy_from_upstream/patches/`](scripts/copy_from_upstream/patches).

To change a patch (example: FAEST):

```bash
./scripts/copy_from_upstream/round2/make_local_upstreams.sh   # prints SHAs; they must match copy_from_upstream.yml
git clone scripts/copy_from_upstream/repos/round2bin-upstreams/faest.git /tmp/faest
cd /tmp/faest
git apply --index <liboqs>/scripts/copy_from_upstream/patches/round2-faest-liboqs.patch
# ... edit files (e.g. integration/liboqs/faest_oqs_config.h, *_META.yml) ...
git add -A && git diff --cached HEAD -M > <liboqs>/scripts/copy_from_upstream/patches/round2-faest-liboqs.patch
```

Then regenerate:

```bash
./scripts/copy_from_upstream/round2/copy_from_upstream_round2.sh
python3 scripts/copy_from_upstream/round2/sync_round2_docs.py
./scripts/copy_from_upstream/round2/copy_from_upstream_round2.sh
```

See [scripts/copy_from_upstream/round2/README.md](scripts/copy_from_upstream/round2/README.md) for how the integration is wired and how it was verified.
