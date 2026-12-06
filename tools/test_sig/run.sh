#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
#
# Build and run the standalone OQS_SIG test harness.
#
# Examples:
#   ./tools/test_sig/run.sh FAEST-128s
#   ./tools/test_sig/run.sh --all
#   ./tools/test_sig/run.sh --list
#   ./tools/test_sig/run.sh --build-dir build-native MAYO-1
#   ./tools/test_sig/run.sh --asan SQIsign-lvl1
#   ./tools/test_sig/run.sh -n 10 --all
#
# Besides the functional tests, every algorithm gets a freshness check: ROUNDS
# keypairs (all keys must differ) and ROUNDS signatures of one message (all must
# verify; randomized schemes must give distinct signatures). Afterwards two
# separate processes each generate one keypair per algorithm; their keys must
# differ, which catches an RNG seeded with a fixed value at start-up.

set -euo pipefail

SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)
REPO_ROOT=$(cd "$SCRIPT_DIR/../.." && pwd)

BUILD_DIR="$REPO_ROOT/build"
EXTRA_CFLAGS=""
EXTRA_LDFLAGS=""
FORCE_REBUILD=0
ROUNDS=5
CROSS_PROCESS=1
ARGS=()

usage() {
	cat <<EOF
Usage: $0 [options] (<algorithm> | --all | --list)

Options:
  -b, --build-dir <dir>   liboqs build directory (default: <repo>/build)
  -n, --rounds <N>        Keypairs/signatures per algorithm in the uniqueness check (default: 5, min 2)
  --no-cross-process      Skip the check that two separate processes generate different keys
  --asan                  Compile test_sig with AddressSanitizer + UBSan
  -r, --rebuild           Force clean rebuild before running
  -h, --help              Show this help message

Examples:
  $0 FAEST-128s
  $0 --all
  $0 --list
  $0 --build-dir build-native MAYO-1
  $0 --asan SQIsign-lvl1
  $0 -n 10 --all
EOF
}

while [[ $# -gt 0 ]]; do
	case "$1" in
		-b|--build-dir)
			[[ $# -ge 2 ]] || { echo "Missing value for $1" >&2; exit 2; }
			if [[ "$2" = /* ]]; then
				BUILD_DIR="$2"
			else
				BUILD_DIR="$(cd "$2" && pwd)"
			fi
			FORCE_REBUILD=1
			shift 2
			;;
		--asan)
			EXTRA_CFLAGS="-g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer"
			EXTRA_LDFLAGS="-fsanitize=address,undefined"
			FORCE_REBUILD=1
			shift
			;;
		-n|--rounds)
			[[ $# -ge 2 && "$2" =~ ^[0-9]+$ && "$2" -ge 2 ]] || { echo "$1 needs an integer >= 2" >&2; exit 2; }
			ROUNDS="$2"
			shift 2
			;;
		--no-cross-process)
			CROSS_PROCESS=0
			shift
			;;
		-r|--rebuild)
			FORCE_REBUILD=1
			shift
			;;
		-h|--help)
			usage
			exit 0
			;;
		*)
			ARGS+=("$1")
			shift
			;;
	esac
done

if [[ ${#ARGS[@]} -eq 0 ]]; then
	usage
	exit 1
fi

if [[ ! -f "$BUILD_DIR/lib/liboqs.a" && ! -f "$BUILD_DIR/lib/liboqs.so" && ! -f "$BUILD_DIR/lib/liboqs.dylib" ]]; then
	echo "ERROR: liboqs not found in $BUILD_DIR/lib" >&2
	echo "Build liboqs first (e.g. scripts/build_round2.sh --opt native) or pass --build-dir <dir>." >&2
	exit 1
fi

MAKE_ARGS=( -C "$SCRIPT_DIR" "BUILD_DIR=$BUILD_DIR" )
if [[ -n "$EXTRA_CFLAGS" ]]; then
	MAKE_ARGS+=( "CFLAGS=-Wall -Wextra $EXTRA_CFLAGS" "LDFLAGS=-L$BUILD_DIR/lib $EXTRA_LDFLAGS" )
fi

if [[ $FORCE_REBUILD -eq 1 ]]; then
	make -s -C "$SCRIPT_DIR" clean
fi
make -s "${MAKE_ARGS[@]}"

if [[ "${ARGS[0]}" == "--list" ]]; then
	exec "$SCRIPT_DIR/test_sig" "${ARGS[@]}"
fi

set +e
"$SCRIPT_DIR/test_sig" -n "$ROUNDS" "${ARGS[@]}"
rc=$?
set -e

if [[ $CROSS_PROCESS -eq 1 ]]; then
	# Two fresh processes start from the same state. With a working RNG their keys
	# differ; an RNG seeded with a constant at start-up repeats them.
	echo
	echo "Cross-process check: one keypair per algorithm in each of two separate processes..."
	set +e
	run1="$("$SCRIPT_DIR/test_sig" --keygen-fp "${ARGS[@]}")"; rc1=$?
	run2="$("$SCRIPT_DIR/test_sig" --keygen-fp "${ARGS[@]}")"; rc2=$?
	set -e
	repeated="$(awk 'NR == FNR { seen[$0] = 1; next } ($0 in seen) { print $1 }' <(printf '%s\n' "$run1") <(printf '%s\n' "$run2") | sort -u)"
	checked=$(printf '%s\n' "$run2" | grep -c . || true)
	if [[ $rc1 -ne 0 || $rc2 -ne 0 ]]; then
		echo "[FAIL] Key generation failed in the cross-process check"
		rc=1
	elif [[ -n "$repeated" ]]; then
		echo "[FAIL] Two separate processes generated the same public key (RNG seeded with a fixed value?):"
		printf '         %s\n' $repeated
		rc=1
	else
		echo "[PASS] Cross-process: $checked algorithm(s) generated different keys in two separate processes"
	fi
fi

exit $rc
