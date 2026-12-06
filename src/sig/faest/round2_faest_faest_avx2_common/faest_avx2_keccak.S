// SPDX-License-Identifier: MIT
//
// liboqs wrapper around the XKCP AVX2 Keccak-p[1600] assembly shipped with the FAEST
// AVX2 additional implementation (sha3/KeccakP-1600-AVX2.s, renamed to
// KeccakP-1600-AVX2.s.inc by the liboqs integration patch so that it is only assembled
// through this file). Assembling it through the C preprocessor lets the symbol renames
// of faest_avx2_oqs_config.h (force-included) apply to the assembly as well.

#ifdef __APPLE__
// Mach-O has no ELF .type/.size directives and no PLT.
.set no_type, 1
.set no_size, 1
.set no_plt, 1
#endif

#include "sha3/KeccakP-1600-AVX2.s.inc"
