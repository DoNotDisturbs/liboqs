#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
#
# Run scripts/copy_from_upstream/copy_from_upstream.py with the NIST
# additional-signatures Round-3 submission packages that are vendored under
# src/round3bin/ available as git upstreams.
#
# copy_from_upstream.yml refers to those packages through placeholder URLs of
# the form https://round3bin.local/<name>.git.  This wrapper
#   1. (re)creates the corresponding local repositories with
#      make_local_upstreams.sh (deterministic commits, see that script), and
#   2. tells git -- for the duration of this run only, through GIT_CONFIG_*
#      environment variables -- to fetch https://round3bin.local/ from those
#      local repositories instead.
# All other upstreams are fetched from their normal public locations.
#
# Usage: scripts/copy_from_upstream/round3/copy_from_upstream_round3.sh [copy_from_upstream.py args]
#        (default args: -k copy)

set -euo pipefail

HERE=$(cd "$(dirname "$0")" && pwd)
export LIBOQS_DIR=${LIBOQS_DIR:-$(git -C "$HERE" rev-parse --show-toplevel)}
UPSTREAMS=$LIBOQS_DIR/scripts/copy_from_upstream/repos/round3bin-upstreams

"$HERE/make_local_upstreams.sh" "$UPSTREAMS"

# copy_from_upstream.py commits the patches it applies, so git needs an identity.
export GIT_AUTHOR_NAME=${GIT_AUTHOR_NAME:-copy_from_upstream}
export GIT_AUTHOR_EMAIL=${GIT_AUTHOR_EMAIL:-copy_from_upstream@localhost}
export GIT_COMMITTER_NAME=${GIT_COMMITTER_NAME:-$GIT_AUTHOR_NAME}
export GIT_COMMITTER_EMAIL=${GIT_COMMITTER_EMAIL:-$GIT_AUTHOR_EMAIL}

export GIT_CONFIG_COUNT=2
export GIT_CONFIG_KEY_0="url.file://$UPSTREAMS/.insteadOf"
export GIT_CONFIG_VALUE_0="https://round3bin.local/"
# allow fetching the pinned commit by SHA from the local repositories
export GIT_CONFIG_KEY_1="uploadpack.allowAnySHA1InWant"
export GIT_CONFIG_VALUE_1="true"

cd "$LIBOQS_DIR/scripts/copy_from_upstream"
if [ $# -eq 0 ]; then
    set -- -k copy
fi
python3 copy_from_upstream.py "$@"
