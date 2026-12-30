# NIST additional signatures, Round 3

This directory holds the tooling that integrates the Round 3 submission packages in `src/round3bin/` into liboqs. It uses liboqs' own generator, `scripts/copy_from_upstream/copy_from_upstream.py`, so the families are generated exactly like every other upstream-maintained liboqs algorithm. Nothing under `src/sig/<family>/`, `src/sig/sig.c`, `src/sig/sig.h`, `.CMake/alg_support.cmake` or `src/oqsconfig.h.cmake` is edited by hand.

## Families and implementations

| Family | Source | Parameter sets | Implementations (liboqs name) |
|---|---|---|---|
| FAEST | `src/round3bin/faest_round3` | 12 | `ref` (default), `avx2` (the authors' C++23 AVX2/AES-NI implementation, `Additional_Implementations/avx2` of the package) |
| MAYO | upstream MAYO-C (KAT-identical to round3bin) | 4 | `opt` (default), `avx2`, `gfni` (AVX-512+GFNI), `neon` |
| MQOM | upstream mqom-v3 (KAT-identical to round3bin) | 18 | `default`, `memopt`, `avx2`, `avx512`, `neon` |
| QR-UOV | `src/round3bin/qruov_v3` | 30 (15 × AES/SHAKE) | `opt` (default), `ref`, `avx2` |
| SDitH | `src/round3bin/sdith-package-v3` | 12 | `ref` (default), `avx2` (Optimized_Implementation) |
| SNOVA | `src/round3bin/SNOVA-main`; `avx2` and `gfni` are the code of the NIST Round 3 package | 18 | `opt` (default), `ref`, `memopt`, `avx2`, `gfni`, `neon` |
| SQIsign | `src/round3bin/the-sqisign-nist-v3` | 3 | `ref` (default), `broadwell`, `arm64` |
| UOV | upstream pqov (source-identical to round3bin) | 12 | `ref` (default), `avx2`, `gfni`, `ssse3`, `amd64`, `neon` |

## How the build picks an implementation

These CMake options decide which implementation a build uses (see `CONFIGURE.md`):

- **`OQS_DIST_BUILD=ON`**: compiles every implementation for the target architecture. Families marked `cascade_dispatch: true` in `copy_from_upstream.yml` try each one at run time, in priority order (for example gfni, then avx2, then portable).
- **`OQS_OPT_TARGET=<cpu>` with `OQS_DIST_BUILD=OFF`**: enables the implementations whose instruction-set requirements the target meets. The first one in priority order is used.
- **`OQS_REFERENCE_BUILD=ON`**: new option. It selects implementations marked `reference_implementation: true` and disables those marked `exclude_from_reference_build: true`.
- **`OQS_ACCEL_SYMMETRIC=ON`**: new option. It accelerates AES and SHA-3 without selecting AVX2 algorithm code. `scripts/build_round3.sh --opt ref` uses it on x86-64 Linux.
- **`OQS_MEMOPT_BUILD=ON`**: selects the memory-optimized implementations.

`scripts/build_round3.sh --opt {ref,portable,avx2,avx2-gfni,avx512,neon,native,dist}` wraps these options.

## How the integration is wired

- **Local upstreams.** `make_local_upstreams.sh` turns each package under `src/round3bin/` into a one-commit git repository. The commits are deterministic: fixed author, date and message. They go in `scripts/copy_from_upstream/repos/round3bin-upstreams/`.
- **Pinned commits.** `copy_from_upstream.yml` refers to these repositories as `https://round3bin.local/<name>.git` and pins the commit SHAs that `make_local_upstreams.sh` prints. If a package in round3bin changes, its SHA changes, and the pin must be updated.
- **Integration patches.** Everything liboqs-specific lives in `scripts/copy_from_upstream/patches/`. That covers the META files, the small API adapters, the namespacing headers, and the glue that replaces OpenSSL/OS calls with liboqs SHA3, AES, RNG and memory functions:
  - `round3-{faest,qruov,sdith,sqisign,snova}-liboqs.patch`
  - `pqmayo-round3-gfni.patch`, `pqov-round3-extra-impls.patch`, `mqom-round3-avx512.patch`
- **Generator run.** `copy_from_upstream_round3.sh` recreates the local repositories and runs `copy_from_upstream.py`. Git fetches `https://round3bin.local/` from the local repositories, through `GIT_CONFIG_*` set only for that run.
- **C++ sources.** `copy_from_upstream.py` accepts `.cpp` sources for the FAEST AVX2 implementation. `CMakeLists.txt` enables the CXX language only when such an implementation is ON. It requires a compiler that accepts `-std=c++23`; without one it prints a warning and turns those implementations OFF. The library still links as C, and the C++ code needs no libstdc++.
- **Docs.** `sync_round3_docs.py` creates or extends `docs/algorithms/sig/<family>.yml`. The generator's `update_upstream_alg_docs.py` only updates documentation files and implementation entries that already exist.

## Regenerating

```sh
scripts/copy_from_upstream/round3/copy_from_upstream_round3.sh      # runs copy_from_upstream.py -k copy
python3 scripts/copy_from_upstream/round3/sync_round3_docs.py
scripts/copy_from_upstream/round3/copy_from_upstream_round3.sh      # refreshes the docs fields
```

The last generator steps regenerate `README.md`, `docs/algorithms/**.md` and the CBOM. They need the Python packages `tabulate` and `GitPython`, from `scripts/copy_from_upstream/requirements.txt`.

To change an integration:

1. Clone the local upstream and apply its current patch with `git apply --index <patch>`.
2. Edit the files under `integration/liboqs/` (or `liboqs/META/` for SNOVA). Fixes to submitter code (for example `src/util.h` in QR-UOV) also go here, not into `src/round3bin/`.
3. Write the patch with `git add -A && git diff --cached HEAD -M > scripts/copy_from_upstream/patches/<patch>`. The `--index` and `git add -A` steps make sure files the patch creates are included. For SDitH, add `-C --find-copies-harder`: the patch copies files within the package. Unchanged, this round-trips the existing patches byte for byte.
4. Regenerate as above.

## How it was verified

For every parameter set, the package's own `PQCgenKAT_sign` produced a reference `.rsp` file: the NIST generator plus the package's build files. That file was compared byte-for-byte with `tests/kat_sig <alg> --all` (100 records) of the liboqs build, once per implementation (ref, opt, avx2 and so on). Two cross-checks support the reference files:

- The QR-UOV reference KATs also match the SHA-256 sums the authors ship in `test/KAT_SHA256SUMS.txt`.
- The SQIsign reference KATs equal the `.rsp` files in the package.

`tests/KATs/sig/kats.json` holds the resulting digests (`single` and `all`).

The exported symbols of every build configuration also pass the namespace rule of `tests/test_binary.py`.

Every parameter set also ran its KAT under AddressSanitizer and UndefinedBehaviorSanitizer, in both a reference build and a dist build. There were no memory errors and no leaks. The only reports are UBSan "misaligned load" warnings in SDitH's own code (`lib/sha3/opt64`, `ggm.c`, `matrix_vector_products_f2_avx2.c`), which reads `uint64_t`/`uint32_t` values at unaligned byte offsets. That is harmless on x86-64 and AArch64, and was left unchanged as the authors' code.

## Notes for benchmarking

- **FAEST `ref`.** Only AES and Rijndael are accelerated, with the authors' AES-NI code, and only when the build targets AES-NI (`--opt ref` on x86-64 Linux does). The FAEST-EM-192 and FAEST-EM-256 one-way functions use the authors' AES-NI Rijndael code from faest-ref v3.0.3 (`faest_oqs_em_aesni.h`), because the submitted package has only a software version there. Everything else is plain C: the authors' field code uses GCC generic vector types, which are optimized code on a target with vector registers and which GCC compiles badly without AVX2. On x86 the integration turns them off (`FAEST_OQS_PLAIN_C` in `faest_oqs_config.h`), so `ref` runs the authors' own plain C versions. The SSE2 and AVX2 helpers in `utils.c` are off as well. The output does not change.
- **FAEST `avx2`** requires AVX2, AES-NI, PCLMULQDQ and BMI1/2. Recent GCC versions do not include AES in `-march=haswell`, so `OQS_OPT_TARGET=haswell` builds leave it out and run `ref` with constant-time software AES. Use `OQS_DIST_BUILD=ON` or `OQS_OPT_TARGET=native` for representative FAEST numbers.
- **QR-UOV `avx2`** uses the AVX-VNNI instructions when the target has them, through the `simd.h` of the submitted Round-3 package.
- **SNOVA `gfni` and `avx2`** are the code in `Additional_Implementations/GFNI` and `Additional_Implementations/AVX2` of the NIST Round 3 package. The two folders hold the same sources and differ only in compiler flags, so liboqs has one copy, `snova_snova_nist_x86`, built with the package's flags for each parameter set. The algorithm code is unchanged except for include lines, unused headers left out, and three added calls that free liboqs's SHAKE state. `snova_oqs_symmetric.h` connects it to liboqs AES and SHAKE, and `snova_nist_oqs.c` to the liboqs API. It replaces the AVX2 code of `SNOVA-main`, which needed about 1.7 times as long to sign with SNOVA_V_S. The package says its signing is constant-time. That has not been checked with Valgrind here, and `tests/constant_time/sig/passes/snova` has no entries for this code.
- **SDitH `ref` with `OQS_ACCEL_SYMMETRIC`.** The patch copies the package's AES-NI and AVX2 Keccak files from `Optimized_Implementation` into the reference tree, unchanged except for an `#if` around them, and makes the `_ref` block-cipher functions forward to them. Nothing in `src/` changes. Without the option the files compile to nothing.
- **Untested here.** The AVX-512 implementations (MAYO `gfni`, MQOM `avx512`) and the ARM implementations (`neon`, SQIsign `arm64`) only compile on the development machine. They still need a KAT run on hardware that supports them.
