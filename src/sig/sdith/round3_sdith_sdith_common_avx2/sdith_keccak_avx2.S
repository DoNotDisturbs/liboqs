// SPDX-License-Identifier: MIT
//
// liboqs wrapper around the XKCP AVX2 Keccak-p[1600] assembly shipped in the SDitH
// optimized implementation (lib/sha3/avx2/KeccakP-1600-AVX2.s, renamed to
// KeccakP-1600-AVX2.s.inc by the liboqs integration patch so that it is only
// assembled through this file). Assembling it through the C preprocessor lets the
// symbol prefixes of sdith_oqs_config.h (force-included) apply to the assembly as well.

#include "KeccakP-1600-AVX2.s.inc"
