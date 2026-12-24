#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
#
# Build liboqs (including all NIST additional-signatures Round-2 schemes:
# FAEST, MAYO, MQOM, QR-UOV, SDitH, SNOVA, SQIsign, UOV) at a selectable
# optimization level and, optionally, test (and KAT-check) every enabled
# Round-2 parameter set.
#
# Run with --help for usage.

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"

# --------------------------------------------------------------------------
# Defaults
# --------------------------------------------------------------------------
OPT="native"
OPT_TARGET_OVERRIDE=""
BUILD_DIR=""
BUILD_TYPE="Release"
JOBS="$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)"
ONLY=""
CLEAN=0
LIB_ONLY=0
RUN_TESTS=0
RUN_KAT=0
MEMOPT=0
TEST_FILTER=""
TEST_TIMEOUT=600
TEST_JOBS=0
LINK_BUILD=1
DRY_RUN=0
EXTRA_CMAKE_ARGS=()

ALL_FAMILIES="faest mayo mqom qruov sdith snova sqisign uov"
HOST_ARCH="$(uname -m)"

usage() {
    cat <<EOF
Usage: $(basename "$0") [options] [-- <extra cmake args>]

Builds the whole of liboqs with a chosen optimization level.

Optimization levels (-o/--opt):
  ref      Submitters' reference implementations: no AVX2/AVX-512/GFNI/NEON
           algorithm code. OQS_DIST_BUILD=OFF, OQS_REFERENCE_BUILD=ON (selects
           e.g. the QR-UOV/SNOVA "ref" code instead of their portable optimized
           code).
           x86-64 Linux: AES and SHA-3 are still accelerated, as in "native", so
           that the two differ only in the algorithms' own code:
           OQS_ACCEL_SYMMETRIC=ON, OQS_OPT_TARGET=x86-64-v2. For software AES
           and SHA-3 as well, add --opt-target generic.
           Elsewhere, and when cross-compiling: OQS_OPT_TARGET=generic.
  portable Portable C only, but with liboqs' default (optimized C)
           implementations. OQS_DIST_BUILD=OFF, OQS_OPT_TARGET=generic.
  avx2     x86-64 AVX2 build. OQS_DIST_BUILD=OFF, OQS_OPT_TARGET=haswell
           (AVX2 + BMI1/2 + PCLMUL + POPCNT, no GFNI/AVX-512), i.e. the plain
           "avx2" implementations. x86-64 hosts only. Note: GCC's haswell
           target has neither AES-NI nor ADX, so the SDitH and FAEST "avx2" code
           (needs AES-NI) and the SQIsign "broadwell" code (needs ADX) are only
           built by avx2-gfni, avx512, native and dist.
  avx2-gfni
           AVX2 + GFNI build (OQS_OPT_TARGET=alderlake): additionally enables the
           AVX2+GFNI implementations (UOV "gfni"). x86-64 hosts only.
  avx512   AVX-512 build (OQS_OPT_TARGET=icelake-server: AVX-512 F/BW/DQ/VL/
           VBMI/VPOPCNTDQ/VNNI + GFNI + VAES): additionally enables the AVX-512
           implementations (MQOM "avx512", QR-UOV "avx512", which also needs
           AVX512-VNNI). Running the tests needs a CPU with these instructions.
  neon     ARM64 NEON build. OQS_DIST_BUILD=OFF, OQS_OPT_TARGET=auto
           (-mcpu=native). aarch64 hosts only.
  native   Optimize for the machine doing the build. OQS_DIST_BUILD=OFF,
           OQS_OPT_TARGET=auto (-march=native).                    [default]
  dist     Distributable build: every implementation for the target
           architecture is compiled and selected at run time by CPU feature
           detection. OQS_DIST_BUILD=ON. Use this for cross-compiling
           (pass -DCMAKE_TOOLCHAIN_FILE=... after "--").

Options:
  -o, --opt LEVEL        Optimization level (see above).
      --opt-target T     Override OQS_OPT_TARGET with any -march/-mcpu value
                         (implies OQS_DIST_BUILD=OFF). Advanced.
  -b, --build-dir DIR    Build directory (default: <repo>/build-<opt>).
  -t, --build-type TYPE  Release (default), Debug, RelWithDebInfo, MinSizeRel.
  -j, --jobs N           Parallel build jobs (default: ${JOBS}).
      --memopt           Also select memory-optimized implementations where
                         available (OQS_MEMOPT_BUILD=ON; MQOM, SNOVA).
      --only LIST        Comma-separated subset of the round-2 families to
                         build: ${ALL_FAMILIES// /,}
                         (the other round-2 families are switched off; all
                         other liboqs algorithms are still built).
      --clean            Delete the build directory first.
      --lib-only         Build only the library (OQS_BUILD_ONLY_LIB=ON): no
                         tests/benchmarks and therefore no --test.
      --test             After building, run keygen/sign/verify on every
                         enabled round-2 variant (see below).
      --kat              With --test: also check each algorithm's known-answer
                         test output against tests/KATs/sig/kats.json (first
                         KAT record; tests/test_kat_all.py checks all 100).
      --filter REGEX     With --test: only test algorithm identifiers matching
                         this (case-insensitive, extended) regex.
      --test-jobs N      With --test: parallel test processes
                         (default: min(jobs, 8)).
      --timeout SECS     With --test: per-algorithm timeout (default: ${TEST_TIMEOUT}).
      --no-link          Don't create/refresh the ./build -> build-<opt>
                         symlink that tools/test_sig/Makefile expects.
  -n, --dry-run          Print the cmake commands and exit.
  -h, --help             Show this help.

What --test does:
  For every enabled round-2 algorithm (selected via sig.c's algorithm list) it
  runs both
    * tools/test_sig/test_sig.c  (keygen, sign/verify small + large message), and
    * tests/test_sig           (upstream liboqs test: also wrong-key/corrupted-
                                signature rejection, context strings)
  Logs go to <build-dir>/round2_test_logs/. Exit status is non-zero if any
  algorithm fails.

Environment:
  CC, CFLAGS and LDFLAGS are honoured for the library (through CMake) and for
  the test programs, e.g. for a sanitizer build:
    CFLAGS="-fsanitize=address,undefined" LDFLAGS="-fsanitize=address,undefined" \\
      $(basename "$0") --opt ref -t Debug --test --kat

Examples:
  $(basename "$0") --opt ref --test --kat
  $(basename "$0") --opt avx2 --only qruov,sdith --test --kat
  $(basename "$0") --opt avx512 --only mayo,mqom --lib-only
  $(basename "$0") --opt dist -- -DCMAKE_TOOLCHAIN_FILE=\$HOME/aarch64.cmake
EOF
}

die() { echo "error: $*" >&2; exit 1; }
info() { echo "==> $*"; }

# --------------------------------------------------------------------------
# Argument parsing
# --------------------------------------------------------------------------
while [[ $# -gt 0 ]]; do
    case "$1" in
        -o|--opt)         OPT="${2:?missing value for $1}"; shift 2 ;;
        --opt=*)          OPT="${1#*=}"; shift ;;
        --opt-target)     OPT_TARGET_OVERRIDE="${2:?missing value for $1}"; shift 2 ;;
        --opt-target=*)   OPT_TARGET_OVERRIDE="${1#*=}"; shift ;;
        -b|--build-dir)   BUILD_DIR="${2:?missing value for $1}"; shift 2 ;;
        --build-dir=*)    BUILD_DIR="${1#*=}"; shift ;;
        -t|--build-type)  BUILD_TYPE="${2:?missing value for $1}"; shift 2 ;;
        --build-type=*)   BUILD_TYPE="${1#*=}"; shift ;;
        -j|--jobs)        JOBS="${2:?missing value for $1}"; shift 2 ;;
        --jobs=*)         JOBS="${1#*=}"; shift ;;
        --only)           ONLY="${2:?missing value for $1}"; shift 2 ;;
        --only=*)         ONLY="${1#*=}"; shift ;;
        --clean)          CLEAN=1; shift ;;
        --lib-only)       LIB_ONLY=1; shift ;;
        --test)           RUN_TESTS=1; shift ;;
        --kat)            RUN_KAT=1; shift ;;
        --memopt)         MEMOPT=1; shift ;;
        --filter)         TEST_FILTER="${2:?missing value for $1}"; shift 2 ;;
        --filter=*)       TEST_FILTER="${1#*=}"; shift ;;
        --test-jobs)      TEST_JOBS="${2:?missing value for $1}"; shift 2 ;;
        --test-jobs=*)    TEST_JOBS="${1#*=}"; shift ;;
        --timeout)        TEST_TIMEOUT="${2:?missing value for $1}"; shift 2 ;;
        --timeout=*)      TEST_TIMEOUT="${1#*=}"; shift ;;
        --no-link)        LINK_BUILD=0; shift ;;
        -n|--dry-run)     DRY_RUN=1; shift ;;
        -h|--help)        usage; exit 0 ;;
        --)               shift; EXTRA_CMAKE_ARGS=("$@"); break ;;
        *)                usage >&2; die "unknown option: $1" ;;
    esac
done

# --------------------------------------------------------------------------
# Validate / derive configuration
# --------------------------------------------------------------------------
case "${BUILD_TYPE}" in
    Release|Debug|RelWithDebInfo|MinSizeRel) ;;
    *) die "invalid --build-type '${BUILD_TYPE}'" ;;
esac
[[ "${JOBS}" =~ ^[0-9]+$ && "${JOBS}" -ge 1 ]] || die "--jobs must be a positive integer"
[[ "${TEST_TIMEOUT}" =~ ^[0-9]+$ ]] || die "--timeout must be an integer number of seconds"
if [[ "${TEST_JOBS}" -eq 0 ]]; then
    TEST_JOBS=$(( JOBS < 8 ? JOBS : 8 ))
fi
[[ "${TEST_JOBS}" =~ ^[0-9]+$ && "${TEST_JOBS}" -ge 1 ]] || die "--test-jobs must be a positive integer"

if [[ "${LIB_ONLY}" -eq 1 && "${RUN_TESTS}" -eq 1 ]]; then
    die "--test cannot be combined with --lib-only"
fi

cmake_args=()   # arguments for the configure step
REFERENCE_BUILD=OFF
ACCEL_SYMMETRIC=OFF
case "${OPT}" in
    ref)
        DIST_BUILD=OFF; OPT_TARGET=generic; REFERENCE_BUILD=ON
        if [[ "$(uname -s)" == "Linux" && "${HOST_ARCH}" =~ ^(x86_64|amd64)$ \
              && -z "${OPT_TARGET_OVERRIDE}" \
              && "${EXTRA_CMAKE_ARGS[*]:-}" != *CMAKE_TOOLCHAIN_FILE* ]]; then
            ACCEL_SYMMETRIC=ON; OPT_TARGET=x86-64-v2
        fi ;;
    portable)
        DIST_BUILD=OFF; OPT_TARGET=generic ;;
    avx2|avx2-gfni|avx512)
        [[ "${HOST_ARCH}" =~ ^(x86_64|amd64)$ ]] \
            || die "--opt ${OPT} needs an x86-64 host (this is ${HOST_ARCH}); use --opt dist to cross-compile"
        DIST_BUILD=OFF
        case "${OPT}" in
            avx2) OPT_TARGET=haswell ;;
            avx2-gfni) OPT_TARGET=alderlake ;;
            avx512) OPT_TARGET=icelake-server ;;
        esac ;;
    neon)
        [[ "${HOST_ARCH}" =~ ^(aarch64|arm64)$ ]] \
            || die "--opt neon needs an aarch64 host (this is ${HOST_ARCH}). Build natively on an ARM machine, or cross-compile with: --opt dist -- -DCMAKE_TOOLCHAIN_FILE=<file>"
        DIST_BUILD=OFF; OPT_TARGET=auto ;;
    native)
        DIST_BUILD=OFF; OPT_TARGET=auto ;;
    dist)
        DIST_BUILD=ON;  OPT_TARGET=auto ;;
    *)
        die "unknown optimization level '${OPT}' (expected: ref, portable, avx2, avx2-gfni, avx512, neon, native, dist)" ;;
esac
if [[ -n "${OPT_TARGET_OVERRIDE}" ]]; then
    DIST_BUILD=OFF
    OPT_TARGET="${OPT_TARGET_OVERRIDE}"
fi

# These values persist in CMakeCache.txt, so they are set (or removed) every time.
cmake_args+=("-DOQS_ACCEL_SYMMETRIC=${ACCEL_SYMMETRIC}")
if [[ "${ACCEL_SYMMETRIC}" == ON ]]; then
    # x86-64-v2 has SSSE3, which would select UOV's "ssse3" implementation.
    cmake_args+=("-DOQS_USE_SSSE3_INSTRUCTIONS=OFF")
else
    cmake_args+=("-UOQS_USE_SSSE3_INSTRUCTIONS")
fi

# Warn if the host can't execute the code we are about to build (tests would
# die with SIGILL, which is confusing).
required_cpu_flags=""
case "${OPT}" in
    ref) [[ "${ACCEL_SYMMETRIC}" == OFF ]] || required_cpu_flags="aes avx2" ;;
    avx2) required_cpu_flags="avx2 bmi2" ;;
    avx2-gfni) required_cpu_flags="avx2 bmi2 aes adx gfni" ;;
    avx512) required_cpu_flags="avx512f avx512bw avx512dq avx512vl avx512vbmi avx512_vpopcntdq avx512_vnni gfni vaes" ;;
esac
if [[ -n "${required_cpu_flags}" && "${RUN_TESTS}" -eq 1 && -r /proc/cpuinfo ]]; then
    for flag in ${required_cpu_flags}; do
        grep -qw "${flag}" /proc/cpuinfo \
            || echo "warning: host CPU does not report '${flag}'; --opt ${OPT} code may crash with SIGILL" >&2
    done
fi

# Round-2 family selection.
declare -A FAMILY_CMAKE=(
    [faest]=OQS_ENABLE_SIG_FAEST
    [mayo]=OQS_ENABLE_SIG_MAYO
    [mqom]=OQS_ENABLE_SIG_MQOM
    [qruov]=OQS_ENABLE_SIG_QRUOV
    [sdith]=OQS_ENABLE_SIG_SDITH
    [snova]=OQS_ENABLE_SIG_SNOVA
    [sqisign]=OQS_ENABLE_SIG_SQISIGN
    [uov]=OQS_ENABLE_SIG_UOV
)
# Regex (on sig.h identifiers, matched case-insensitively) that selects each
# family's algorithms when testing.
declare -A FAMILY_ID_REGEX=(
    [faest]='^faest-'
    [mayo]='^mayo-'
    [mqom]='^mqom2_'
    [qruov]='^qruov[0-9]'
    [sdith]='^sdith-'
    [snova]='^snova_'
    [sqisign]='^sqisign-'
    [uov]='^ov-'
)

SELECTED_FAMILIES="${ALL_FAMILIES}"
if [[ -n "${ONLY}" ]]; then
    SELECTED_FAMILIES="$(echo "${ONLY}" | tr ',[:upper:]' ' [:lower:]')"
    for fam in ${SELECTED_FAMILIES}; do
        [[ -n "${FAMILY_CMAKE[$fam]:-}" ]] \
            || die "unknown family '${fam}' in --only (valid: ${ALL_FAMILIES// /,})"
    done
fi
# Always pass every family explicitly: the values persist in CMakeCache.txt, so
# a family turned OFF by an earlier --only run must be turned back ON.
for fam in ${ALL_FAMILIES}; do
    if [[ " ${SELECTED_FAMILIES} " == *" ${fam} "* ]]; then
        cmake_args+=("-D${FAMILY_CMAKE[$fam]}=ON")
    else
        cmake_args+=("-D${FAMILY_CMAKE[$fam]}=OFF")
    fi
done

# Kyber's aarch64 implementation is DISABLED on Linux ARM64 (added 2026-12-05)
# because of an upstream liboqs 0.16.0 bug, not anything in the Round-2 work:
# src/kem/kyber/oldpqclean_kyber*_aarch64/feat.S is only assembled when the
# target has SHA3 (__ARM_FEATURE_SHA3), and is written in Apple assembler syntax
# (e.g. `bcax.16b`), which GNU as rejects ("unknown mnemonic"). -mcpu=native
# enables SHA3 on Linux on Apple Silicon VMs, AWS Graviton3/4, Neoverse V1/V2, ...
# so the build fails there. Found while testing an arm64 Ubuntu 24.04 container
# on an M4. Kyber still builds from its portable C code; Kyber is superseded by
# ML-KEM and is not part of this project's signature benchmarks. Remove this
# once upstream fixes feat.S. Override by passing the options again after `--`.
if [[ "$(uname -s)" == "Linux" && "${HOST_ARCH}" =~ ^(aarch64|arm64)$ ]]; then
    for lvl in 512 768 1024; do
        cmake_args+=("-DOQS_ENABLE_KEM_kyber_${lvl}_aarch64=OFF")
    done
fi

[[ -n "${BUILD_DIR}" ]] || BUILD_DIR="${ROOT_DIR}/build-${OPT}"
if [[ -n "${OPT_TARGET_OVERRIDE}" && "${BUILD_DIR}" == "${ROOT_DIR}/build-${OPT}" ]]; then
    BUILD_DIR="${ROOT_DIR}/build-${OPT}-${OPT_TARGET_OVERRIDE}"
fi
case "${BUILD_DIR}" in /*) ;; *) BUILD_DIR="$(pwd)/${BUILD_DIR}" ;; esac

cmake_args=(
    -S "${ROOT_DIR}"
    -B "${BUILD_DIR}"
    -DCMAKE_BUILD_TYPE="${BUILD_TYPE}"
    -DOQS_DIST_BUILD="${DIST_BUILD}"
    -DOQS_OPT_TARGET="${OPT_TARGET}"
    -DOQS_REFERENCE_BUILD="${REFERENCE_BUILD}"
    -DOQS_MEMOPT_BUILD="$([[ "${MEMOPT}" -eq 1 ]] && echo ON || echo OFF)"
    -DOQS_BUILD_ONLY_LIB="$([[ "${LIB_ONLY}" -eq 1 ]] && echo ON || echo OFF)"
    "${cmake_args[@]}"
)

# --------------------------------------------------------------------------
# Tool checks
# --------------------------------------------------------------------------
GENERATOR_ARGS=()
if [[ "${DRY_RUN}" -eq 0 ]]; then
    command -v cmake >/dev/null 2>&1 || die "cmake not found. On Debian/Ubuntu: sudo apt install cmake ninja-build build-essential libssl-dev"
    command -v "${CC:-cc}" >/dev/null 2>&1 || die "C compiler not found"
    if [[ "${CLEAN}" -eq 0 && -f "${BUILD_DIR}/CMakeCache.txt" ]]; then
        : # reuse existing generator
    elif command -v ninja >/dev/null 2>&1; then
        GENERATOR_ARGS=(-G Ninja)
    fi
else
    command -v ninja >/dev/null 2>&1 && GENERATOR_ARGS=(-G Ninja)
fi

run() {
    echo "+ $*"
    if [[ "${DRY_RUN}" -eq 0 ]]; then
        "$@"
    fi
}

# --------------------------------------------------------------------------
# Configure + build
# --------------------------------------------------------------------------
info "Optimization level : ${OPT}  (OQS_DIST_BUILD=${DIST_BUILD}, OQS_OPT_TARGET=${OPT_TARGET}, OQS_REFERENCE_BUILD=${REFERENCE_BUILD}, OQS_ACCEL_SYMMETRIC=${ACCEL_SYMMETRIC}, OQS_MEMOPT_BUILD=$([[ "${MEMOPT}" -eq 1 ]] && echo ON || echo OFF))"
info "Round-2 families   : ${SELECTED_FAMILIES}"
info "Build directory    : ${BUILD_DIR}"
info "Build type         : ${BUILD_TYPE}"

if [[ "${CLEAN}" -eq 1 ]]; then
    # Guard against rm -rf of something silly.
    case "${BUILD_DIR}" in
        /|"${ROOT_DIR}"|"${HOME}") die "refusing to delete '${BUILD_DIR}'" ;;
    esac
    run rm -rf -- "${BUILD_DIR}"
fi

# If a build dir was configured with a different opt level, force a reconfigure
# with the new cache values (they are passed with -D so cmake updates them).
run cmake "${GENERATOR_ARGS[@]}" "${cmake_args[@]}" "${EXTRA_CMAKE_ARGS[@]}"
run cmake --build "${BUILD_DIR}" --parallel "${JOBS}"

if [[ "${DRY_RUN}" -eq 1 ]]; then
    exit 0
fi

# Keep tools/test_sig/Makefile (which uses ../../build/{include,lib}) working.
if [[ "${LINK_BUILD}" -eq 1 ]]; then
    link="${ROOT_DIR}/build"
    if [[ ! -e "${link}" || -L "${link}" ]]; then
        ln -sfn "${BUILD_DIR}" "${link}"
        info "Symlinked ${link} -> ${BUILD_DIR}"
    else
        echo "note: ${link} exists and is not a symlink; leaving it alone" >&2
    fi
fi

info "Build finished: ${BUILD_DIR}/lib"

# Which optional implementations of the Round-2 schemes were compiled in?
# (they are named OQS_ENABLE_SIG_<family>_<scheme>_<impl> in oqsconfig.h)
info "Optional implementations compiled in (implementation x parameter sets):"
for fam in ${SELECTED_FAMILIES}; do
    impls="$( { grep -E "^#define OQS_ENABLE_SIG_${fam}_" "${BUILD_DIR}/include/oqs/oqsconfig.h" || true; } \
        | awk '{print $2}' \
        | sed -nE 's/.*_(ref|opt|avx2|gfni|avx512|neon|arm64|broadwell|ssse3|amd64|memopt|portable64)$/\1/p' \
        | sort | uniq -c | awk '{printf "%s x%s  ", $2, $1}')"
    printf '      %-8s %s\n' "${fam}" "${impls:-(default implementation only)}"
done

if [[ "${RUN_TESTS}" -eq 0 ]]; then
    exit 0
fi

# --------------------------------------------------------------------------
# Tests
# --------------------------------------------------------------------------
INCLUDE_DIR="${BUILD_DIR}/include"
LIB_DIR="${BUILD_DIR}/lib"
LOG_DIR="${BUILD_DIR}/round2_test_logs"
CC_BIN="${CC:-cc}"
# Link the same libcrypto liboqs was configured with: on macOS, Homebrew/MacPorts
# OpenSSL is not on the default linker path, so a bare -lcrypto fails there.
CACHE_FILE="${BUILD_DIR}/CMakeCache.txt"
USE_OPENSSL="$(sed -n 's/^OQS_USE_OPENSSL:[A-Z]*=//p' "${CACHE_FILE}" 2>/dev/null)"
CRYPTO_LIB="$(sed -n 's/^OPENSSL_CRYPTO_LIBRARY:[A-Z]*=//p' "${CACHE_FILE}" 2>/dev/null)"
if [[ "${USE_OPENSSL}" == "OFF" ]]; then
    CRYPTO_LINK=()
elif [[ -n "${CRYPTO_LIB}" ]]; then
    CRYPTO_LINK=("${CRYPTO_LIB}")
else
    CRYPTO_LINK=(-lcrypto)
fi
LINK_LIBS=(-L"${LIB_DIR}" -Wl,-rpath,"${LIB_DIR}" -loqs "${CRYPTO_LINK[@]}" -lm -lpthread)

rm -rf -- "${LOG_DIR}"
mkdir -p "${LOG_DIR}"

# Tiny helper that prints every signature identifier known to sig.h together
# with whether this build enabled it ("<id>\t1" / "<id>\t0").
cat >"${LOG_DIR}/list_algs.c" <<'EOF'
#include <stdio.h>
#include <oqs/oqs.h>
int main(void) {
    OQS_init();
    for (int i = 0; i < OQS_SIG_alg_count(); i++) {
        const char *name = OQS_SIG_alg_identifier((size_t)i);
        printf("%s\t%d\n", name, OQS_SIG_alg_is_enabled(name) ? 1 : 0);
    }
    OQS_destroy();
    return 0;
}
EOF

info "Compiling test programs"
# CFLAGS/LDFLAGS from the environment (e.g. -fsanitize=...) also apply to the test programs
# (CMake picks them up for the library itself).
read -r -a EXTRA_CFLAGS <<< "${CFLAGS:-}"
read -r -a EXTRA_LDFLAGS <<< "${LDFLAGS:-}"
"${CC_BIN}" -O2 "${EXTRA_CFLAGS[@]}" -I"${INCLUDE_DIR}" "${LOG_DIR}/list_algs.c" "${LINK_LIBS[@]}" "${EXTRA_LDFLAGS[@]}" -o "${LOG_DIR}/list_algs"
"${CC_BIN}" -O2 "${EXTRA_CFLAGS[@]}" -I"${INCLUDE_DIR}" "${ROOT_DIR}/tools/test_sig/test_sig.c" "${LINK_LIBS[@]}" "${EXTRA_LDFLAGS[@]}" -o "${LOG_DIR}/round2_test_sig"

UPSTREAM_TEST="${BUILD_DIR}/tests/test_sig"
[[ -x "${UPSTREAM_TEST}" ]] || { echo "note: ${UPSTREAM_TEST} not found; skipping upstream test_sig" >&2; UPSTREAM_TEST=""; }

family_regex=""
for fam in ${SELECTED_FAMILIES}; do
    family_regex+="${family_regex:+|}${FAMILY_ID_REGEX[$fam]}"
done

ALL_LISTED="$("${LOG_DIR}/list_algs" | grep -i -E "${family_regex}" || true)"
if [[ -n "${TEST_FILTER}" ]]; then
    # Match the algorithm name only (column 1), so anchors like '$' work.
    ALL_LISTED="$(printf '%s\n' "${ALL_LISTED}" \
        | awk -F'\t' -v re="${TEST_FILTER}" 'BEGIN { re = tolower(re) } tolower($1) ~ re' || true)"
fi
mapfile -t ALGS < <(printf '%s\n' "${ALL_LISTED}" | awk -F'\t' '$2 == 1 {print $1}')
mapfile -t NOT_ENABLED < <(printf '%s\n' "${ALL_LISTED}" | awk -F'\t' '$2 == 0 {print $1}')
[[ "${#ALGS[@]}" -gt 0 && -n "${ALGS[0]}" ]] \
    || die "no enabled round-2 algorithms matched; check the build configuration/filter"

info "Testing ${#ALGS[@]} round-2 variants (${TEST_JOBS} parallel, ${TEST_TIMEOUT}s timeout each)"

# run_one <alg>: writes <log>.log and <log>.result ("PASS|FAIL|TIMEOUT|SKIP <secs>" per test)
run_one() {
    local alg="$1" safe start rc status=PASS
    safe="$(echo "${alg}" | tr -c 'A-Za-z0-9._-' '_')"
    local log="${LOG_DIR}/${safe}.log"
    : >"${log}"

    local -a result=()
    local name bin
    for name in round2_test_sig upstream_test_sig; do
        if [[ "${name}" == round2_test_sig ]]; then
            bin="${LOG_DIR}/round2_test_sig"
        else
            bin="${UPSTREAM_TEST}"
        fi
        if [[ -z "${bin}" ]]; then
            result+=("SKIP")
            continue
        fi
        echo "##### ${name} ${alg}" >>"${log}"
        start=$SECONDS
        set +e
        timeout "${TEST_TIMEOUT}" "${bin}" "${alg}" >>"${log}" 2>&1
        rc=$?
        set -e
        case "${rc}" in
            0)   status=PASS ;;
            124) status=TIMEOUT ;;
            *)   status="FAIL(rc=${rc})" ;;
        esac
        result+=("${status}:$((SECONDS - start))s")
    done
    if [[ "${RUN_KAT}" -eq 1 ]]; then
        echo "##### kat_sig ${alg}" >>"${log}"
        start=$SECONDS
        local want got
        want="$(python3 -c 'import json,sys; print(json.load(open(sys.argv[1]))[sys.argv[2]]["single"])' \
                "${ROOT_DIR}/tests/KATs/sig/kats.json" "${alg}" 2>/dev/null || true)"
        if [[ -z "${want}" ]]; then
            status=NOKAT
        else
            set +e
            got="$(timeout "${TEST_TIMEOUT}" "${BUILD_DIR}/tests/kat_sig" "${alg}" 2>>"${log}" | sha256sum | cut -d' ' -f1)"
            set -e
            printf 'expected %s\ngot      %s\n' "${want}" "${got}" >>"${log}"
            if [[ "${got}" == "${want}" ]]; then status=PASS; else status=FAIL; fi
        fi
        result+=("${status}:$((SECONDS - start))s")
    else
        result+=("SKIP")
    fi
    printf '%s\t%s\t%s\t%s\n' "${alg}" "${result[0]}" "${result[1]}" "${result[2]}" >"${LOG_DIR}/${safe}.result"
}

running=0
for alg in "${ALGS[@]}"; do
    run_one "${alg}" &
    running=$((running + 1))
    if [[ "${running}" -ge "${TEST_JOBS}" ]]; then
        wait -n || true
        running=$((running - 1))
    fi
done
wait || true

# Summarize.
fail=0
printf '\n%-34s %-16s %-16s %-16s\n' "ALGORITHM" "tools/test_sig" "tests/test_sig" "KAT"
printf '%-34s %-16s %-16s %-16s\n' "---------" "--------------" "--------------" "---"
for alg in "${ALGS[@]}"; do
    safe="$(echo "${alg}" | tr -c 'A-Za-z0-9._-' '_')"
    IFS=$'\t' read -r _ mine upstream kat <"${LOG_DIR}/${safe}.result"
    printf '%-34s %-16s %-16s %-16s\n' "${alg}" "${mine}" "${upstream}" "${kat}"
    for r in "${mine}" "${upstream}" "${kat}"; do
        [[ "${r}" == PASS* || "${r}" == SKIP* ]] || fail=$((fail + 1))
    done
done
echo
if [[ "${#NOT_ENABLED[@]}" -gt 0 && -n "${NOT_ENABLED[0]}" ]]; then
    echo "==> ${#NOT_ENABLED[@]} round-2 identifier(s) listed in sig.h are NOT enabled in this build (not tested):" >&2
    printf '      %s\n' "${NOT_ENABLED[@]}" >&2
    echo "    (expected only if they were switched off with -DOQS_ENABLE_SIG_<alg>=OFF)" >&2
    echo >&2
fi
if [[ "${fail}" -eq 0 ]]; then
    info "All ${#ALGS[@]} variants passed (opt=${OPT}). Logs: ${LOG_DIR}"
else
    echo "==> ${fail} test run(s) failed (opt=${OPT}). Logs: ${LOG_DIR}" >&2
    exit 1
fi
