#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
#
# Turn the NIST Round-3 submission packages that are vendored (as committed
# files) under src/round3bin/ into small local git repositories, so that
# scripts/copy_from_upstream/copy_from_upstream.py can import them exactly like
# any other upstream.
#
# Each repository contains exactly one commit whose tree is the committed
# content of the package directory (taken with `git archive` from HEAD), made
# with a fixed author, committer, date and message.  The resulting commit SHA
# is therefore a pure function of the package content and is what
# copy_from_upstream.yml pins as `git_commit`.  If the content of a package
# ever changes, this script prints the new SHA and copy_from_upstream.yml has
# to be updated accordingly.
#
# Usage: scripts/copy_from_upstream/round3/make_local_upstreams.sh [outdir]
#        (default outdir: scripts/copy_from_upstream/repos/round3bin-upstreams,
#         which is git- and SPDX-ignored like the rest of repos/)

set -euo pipefail

LIBOQS_DIR=$(git -C "$(dirname "$0")" rev-parse --show-toplevel)
OUT=${1:-$LIBOQS_DIR/scripts/copy_from_upstream/repos/round3bin-upstreams}

# <repository name> <package directory, relative to src/round3bin>
PACKAGES="
faest   faest_round3/nist_submission_round3
qruov   qruov_v3
sdith   sdith-package-v3/submission_package
sqisign the-sqisign-nist-v3
snova   SNOVA-main/SNOVA-main
"

export GIT_AUTHOR_NAME="NIST Round 3 package import"
export GIT_AUTHOR_EMAIL="round3bin@localhost"
export GIT_AUTHOR_DATE="2026-01-01T00:00:00+0000"
export GIT_COMMITTER_NAME="$GIT_AUTHOR_NAME"
export GIT_COMMITTER_EMAIL="$GIT_AUTHOR_EMAIL"
export GIT_COMMITTER_DATE="$GIT_AUTHOR_DATE"

mkdir -p "$OUT"
echo "$PACKAGES" | while read -r name pkg; do
    [ -z "$name" ] && continue
    repo="$OUT/$name.git"
    rm -rf "$repo"
    mkdir -p "$repo"
    git -C "$LIBOQS_DIR" archive --format=tar "HEAD:src/round3bin/$pkg" | tar -x -C "$repo"
    git -C "$repo" init -q -b main
    git -C "$repo" -c core.autocrlf=false -c core.fileMode=true add -A -f .
    git -C "$repo" -c commit.gpgsign=false commit -q -m "Import src/round3bin/$pkg"
    printf '%-8s %s  (%s)\n' "$name" "$(git -C "$repo" rev-parse HEAD)" "$pkg"
done
