# NIST additional signatures, Round 2

This directory holds the tooling that integrates the NIST additional-signatures Round 2 submissions into liboqs. The packages are in `src/round2bin/`. Integration uses liboqs' own generator, `scripts/copy_from_upstream/copy_from_upstream.py`, so these families are generated exactly like every other upstream-maintained liboqs algorithm. Nothing under `src/sig/<family>/`, `src/sig/sig.c`, `src/sig/sig.h`, `.CMake/alg_support.cmake` or `src/oqsconfig.h.cmake` is edited by hand.

Only the authors' implementations are integrated; liboqs adds glue (API adapters, namespacing, RNG/SHA3 hooks) but no algorithm code of its own. Every parameter set the authors implemented is available. Key and signature sizes are checked against the specifications in [`docs/round2_spec_size_comparison.md`](../../../docs/round2_spec_size_comparison.md).

## Families and implementations

| Family | Source | Instances | Implementations (liboqs name) |
|---|---|---:|---|
| FAEST | `src/round2bin/faest_nist_submission_round2` | 12 | `ref` (default), `avx2` (the authors' C++23 AVX2/AES-NI implementation) |
| MAYO | upstream MAYO-C, as pinned by liboqs 0.16.0 (Round 2 parameters) | 4 | `opt` (default), `avx2`, `neon` |
| MQOM | upstream mqom-v2 | 36 (18 × 3-round/5-round) | `default`, `memopt`, `avx2`, `avx512` |
| QR-UOV | `src/round2bin/QRUOV-round2-main` | 24 (12 × AES/SHAKE) | `portable64` (default), `ref`, `avx2`, `avx512` |
| SDitH | `src/round2bin/sdith-package-v2` | 6 | `ref` (default), `avx2` |
| SNOVA | upstream SNOVA-OQS + patches; `avx2` is the AVX2 code of the NIST Round 2 package | 44 (11 × AES/SHAKE × ssk/esk) | `opt` (default), `ref`, `avx2`, `neon` |
| SQIsign | `src/round2bin/the-sqisign-nist-v2` (= tag `nist-v2`) | 3 | `ref` (default), `broadwell` |
| UOV | upstream pqov | 12 (4 × classic/pkc/pkc_skc) | `ref` (default), `avx2`, `gfni`, `ssse3`, `amd64`, `neon` |
| **Total** | | **141** | |

liboqs 0.16.0 shipped only part of SNOVA, MQOM and UOV, and had no FAEST, QR-UOV, SDitH or SQIsign. All of them are now complete.

## How the build picks an implementation

These CMake options decide which implementation a build uses (see `CONFIGURE.md`):

- **`OQS_DIST_BUILD=ON`**: compiles every implementation for the target architecture and picks one at run time from the CPU features.
- **`OQS_OPT_TARGET=<cpu>` with `OQS_DIST_BUILD=OFF`**: enables the implementations whose instruction-set requirements the target meets.
- **`OQS_ACCEL_SYMMETRIC=ON`**: accelerates AES and SHA-3 without selecting AVX2 algorithm code. `scripts/build_round2.sh --opt ref` uses it on x86-64 Linux.
- **`OQS_DIST_BUILD=OFF -DOQS_OPT_TARGET=generic`**: portable code only. For families whose default is `ref`, this is how to test the reference implementation.

`scripts/build_round2.sh --opt {ref,portable,avx2,avx2-gfni,avx512,neon,native,dist}` wraps these options. See [`GET_STARTED.md`](../../../GET_STARTED.md).

## How the integration is wired

- **Local upstreams.** `make_local_upstreams.sh` turns each package used directly from `src/round2bin/` into a one-commit git repository. The commits are deterministic: fixed author, date and message. The repositories go in `scripts/copy_from_upstream/repos/round2bin-upstreams/`.
- **Pinned commits.** `copy_from_upstream.yml` refers to these repositories as `https://round2bin.local/<name>.git` (`round2_faest`, `round2_qruov`, `round2_sdith`, `round2_sqisign`) and pins the commit SHAs that `make_local_upstreams.sh` prints. If a package changes, its SHA changes and the pin must be updated. MAYO, MQOM, SNOVA and UOV use their public upstreams.
- **Integration patches** in `scripts/copy_from_upstream/patches/` hold the META files, the API adapters, the namespacing headers, and the glue that replaces OpenSSL/OS calls with liboqs SHA3, RNG and memory functions:
  - `round2-{faest,qruov,sdith,sqisign}-liboqs.patch`
  - `snova-round2-all-params-ref.patch` (all 44 instances, plus the `ref` implementation)
  - `snova-round2-nist-avx2.patch` (the AVX2 code of the NIST package, see the notes)
  - `mqom-round2-all-params-avx512.patch`
  - `pqov-round2-extra-impls.patch`
- **Generator run.** `copy_from_upstream_round2.sh` recreates the local repositories and runs `copy_from_upstream.py`. Git fetches `https://round2bin.local/` from the local repositories, through `GIT_CONFIG_*` variables set only for that run.
- **Docs.** `sync_round2_docs.py` creates or extends `docs/algorithms/sig/<family>.yml`. The generator's `update_upstream_alg_docs.py` only updates documentation files and implementation entries that already exist.
- **Namespacing.** Package symbols are renamed with force-included, preprocessor-only config headers (`-include <family>_oqs_config.h`), whose rename lists come from `nm` of the package objects. Assembly files are assembled through `.S` wrappers that `#include` the original as `.s.inc`, so the renames apply to them too. Every exported symbol passes the namespace rule of `tests/test_binary.py`.

### Generator changes made for Round 2

- **C++ sources.** `copy_from_upstream.py` accepts `.cpp` sources for the FAEST AVX2 implementation.
- **CMake.** `CMakeLists.txt` enables the CXX language only when such an implementation is ON. It requires a compiler that accepts `-std=c++23`; without one it prints a warning and turns those implementations OFF. The library still links as C, and the C++ code needs no libstdc++: it is built with `-fno-exceptions -fno-rtti`.
- **Namespace test.** `tests/test_binary.py` accepts Itanium-mangled names in a liboqs namespace.

## Regenerating

```sh
scripts/copy_from_upstream/round2/copy_from_upstream_round2.sh      # runs copy_from_upstream.py -k copy
python3 scripts/copy_from_upstream/round2/sync_round2_docs.py
```

Two of the generator's last steps regenerate `README.md`, `docs/algorithms/**.md` and the CBOM. They need the Python packages `tabulate` and `GitPython`, from `scripts/copy_from_upstream/requirements.txt`. Without them, the run ends with a `ModuleNotFoundError` after all sources, CMake files and `kats.json` have been written.

The generator copies each META `nistkat-sha256` into `tests/KATs/sig/kats.json` (`single`), so the verified digests live in the patches.

To change an integration:

1. Clone the local upstream at its pinned commit.
2. Apply the patch.
3. Edit the files under `integration/liboqs/` (or `liboqs/META/` for SNOVA).
4. Write the patch with `git add -A && git diff --cached HEAD -M > scripts/copy_from_upstream/patches/<patch>`. For SDitH, add `-C --find-copies-harder`: the patch copies files within the package.
5. Regenerate as above.

## How it was verified

- **KATs.** For every parameter set, the package's own `PQCgenKAT_sign` produced a reference `.rsp` file, using the NIST generator and the package's build files. That file was compared byte-for-byte with `tests/kat_sig <alg> --all` (100 records) of the liboqs build, once per implementation that can run on x86-64. Two cross-checks support the reference files:
  - The SQIsign reference KATs equal the `.rsp` files shipped in the package.
  - The FAEST AVX2 package build gives the same KATs as the reference build.
- **`kats.json`.** `tests/KATs/sig/kats.json` holds the resulting digests (`single` and `all`) for all 141 instances.
- **SNOVA_75_33_2.** The upstream SNOVA-OQS META hash for this instance is stale. The patch corrects it to the verified value.
- **Sanitizers.** `scripts/build_round2.sh --test --kat` ran in Debug builds with `-fsanitize=address,undefined`, for both `--opt ref` and `--opt dist`.
  - **AddressSanitizer:** 0 errors, and all 141 instances pass `test_sig` and the KAT check in both builds.
  - **Timeouts:** in the `ref` build, the upstream `tests/test_sig` for FAEST-192s, -256s, -EM-192s and -EM-256s ran past the 3000 s limit. These sets use software AES at `-O0` under ASan.
  - **UndefinedBehaviorSanitizer** found the following, all in the authors' code. They are left unchanged, and none of them changes a result:
    - unaligned loads in SDitH (bundled Keccak, `ggm.c`, AVX2 matrix and Rijndael code), MQOM (`rijndael_ct64_enc.h`) and FAEST `avx2` (bundled Keccak);
    - signed overflow and a shift of a negative value in SQIsign (`dpe.h`, `theta_isogenies.c`).
- **Sizes.** All 141 key and signature sizes match the specs; see [`docs/round2_spec_size_comparison.md`](../../../docs/round2_spec_size_comparison.md).

## Notes

- **FAEST `ref`.** Only AES and Rijndael are accelerated, and only when the build targets AES-NI (`--opt ref` on x86-64 Linux does). The PRG and the AES one-way function use the AES-NI code of the authors' Round-3 package (`faest_oqs_aesni.h`); the FAEST-EM-192 and FAEST-EM-256 one-way functions use the authors' AES-NI Rijndael code from faest-ref v3.0.3 (`faest_oqs_em_aesni.h`). Everything else is plain C: the authors' field code uses GCC generic vector types, which are optimized code on a target with vector registers and which GCC compiles badly without AVX2. On x86 the integration turns them off (`FAEST_OQS_PLAIN_C` in `faest_oqs_config.h`), so `ref` runs the authors' own plain C versions. The output does not change.
- **FAEST `avx2` needs a C++23 compiler** (GCC 14+ or a recent Clang). It also requires AVX2, AES-NI, PCLMULQDQ and BMI1/2.
- **Unoptimised builds.** GCC 15 enables libstdc++ assertions when it does not optimise, which would make the FAEST `avx2` code depend on libstdc++. Its compile options therefore set `-D_GLIBCXX_NO_ASSERTIONS`. In the same kind of build, SDitH's AVX2 RNG tables are left out of reference-only builds (`ONLY_REF_IMPLEMENTATION`).
- **`-march=haswell` has no AES-NI or ADX in GCC.** `--opt avx2` (`OQS_OPT_TARGET=haswell`) therefore leaves out FAEST `avx2` and SQIsign `broadwell`. Use `dist` or `native` for representative numbers.
- **SQIsign** bundles mini-gmp (LGPL-3.0-or-later or GPL-2.0-or-later) and DPE (LGPL-3.0-or-later). The `docs/algorithms/sig/sqisign.yml` SPDX entry records this.
- **Not integrated, because there is no author implementation:**
  - the MAYO spec's Table 2.2 "additional parameter sets";
  - the SDitH spec's Section 6 variants (F256 and TCitH);
  - the MQOM spec's Table 19 comparison variant.
- **ARM64 (`neon`).** Tested on an Apple M4 (macOS, `--opt native`) and in an arm64 Ubuntu 24.04 container on the same machine: all 141 instances pass `test_sig`, and on the M4 all 141 match all 100 KAT records (`kat_sig --all` against `kats.json`), including the MAYO, SNOVA and UOV `neon` implementations.
- **FAEST on non-x86.** The `avx2` implementation is x86-only, so ARM builds use `ref`. There, `faest_oqs_config.h` enables the package's own optional OpenSSL AES backend (`HAVE_OPENSSL` in `aes.c` and `owf.c`) when liboqs uses OpenSSL for AES and does not dlopen it. All 100 KATs match for all 12 instances; x86 builds are unchanged.
- **FAEST `ref` and AES-NI.** When the compiler targets AES-NI (`__AES__`), the PRG (`aes.c`) and the one-way function (`owf.c`) of the reference code use `faest_oqs_aesni.h`: the AES-NI versions from the authors' Round 3 package. As there, the EM-192 and EM-256 one-way functions stay in software. The Round 2 reference code only has software AES and an OpenSSL backend that creates a cipher context for every PRG call.
- **QR-UOV and AES-192.** liboqs has no AES-192, so `qruov_oqs_evp.c` brings its own: AES-NI when the compiler targets it, bitsliced C otherwise. AES-128 and AES-256 come from liboqs, except on x86-64 with AES-NI: there `qruov_oqs_evp.c` handles all three key sizes itself, eight counter blocks at a time. The submitted code expands its public key and seeds through OpenSSL's `EVP_aes_*_ctr`, which works the same way; calling liboqs for short pieces was up to a quarter slower. The output does not change.
- **SNOVA `avx2` is the submitted code, and its signing is not constant-time.** It is the code in `Alternative_Implementation/avx2` of the NIST Round 2 package (`snova_plasma_avx2*.h`); only include lines and the linkage of one function change. The SNOVA-OQS commit that liboqs pins replaced it with a constant-time version whose signing takes up to 2.5 times as long. The submitted code indexes lookup tables with values derived from the secret key, so its memory access pattern can leak through the cache. It is used here because this branch exists to measure the Round 2 submissions as submitted. Do not use it to protect real keys. `docs/algorithms/sig/snova.yml` therefore makes no constant-time claim for `avx2`. `opt`, `ref` and `neon` still come from SNOVA-OQS.
- **SDitH `ref` with `OQS_ACCEL_SYMMETRIC`.** The patch copies the package's AES-NI and AVX2 Keccak files from `Optimized_Implementation` into the reference tree, unchanged except for an `#if` around them, and makes the `_ref` block-cipher functions forward to them. Nothing in `src/` changes. Without the option the files compile to nothing.
- **Untested here.** The AVX-512 implementations (MQOM and QR-UOV `avx512`) only compile on the development machine. They still need a KAT run on hardware that supports them.
