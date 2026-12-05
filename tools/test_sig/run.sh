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

set -euo pipefail

SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)
REPO_ROOT=$(cd "$SCRIPT_DIR/../.." && pwd)

BUILD_DIR="$REPO_ROOT/build"
EXTRA_CFLAGS=""
EXTRA_LDFLAGS=""
FORCE_REBUILD=0
ARGS=()

usage() {
	cat <<EOF
Usage: $0 [options] (<algorithm> | --all | --list)

Options:
  -b, --build-dir <dir>   liboqs build directory (default: <repo>/build)
  --asan                  Compile test_sig with AddressSanitizer + UBSan
  -r, --rebuild           Force clean rebuild before running
  -h, --help              Show this help message

Examples:
  $0 FAEST-128s
  $0 --all
  $0 --list
  $0 --build-dir build-native MAYO-1
  $0 --asan SQIsign-lvl1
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

if [[ ! -f "$BUILD_DIR/lib/liboqs.a" && ! -f "$BUILD_DIR/lib/liboqs.so" ]]; then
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

exec "$SCRIPT_DIR/test_sig" "${ARGS[@]}"
