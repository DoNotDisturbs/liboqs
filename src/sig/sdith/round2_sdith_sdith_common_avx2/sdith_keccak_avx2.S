// SPDX-License-Identifier: MIT
//
// liboqs wrapper around the XKCP AVX2 Keccak-p[1600] assembly shipped in the SDitH
// optimized implementation (lib/sha3/avx2/KeccakP-1600-AVX2.s, renamed to
// KeccakP-1600-AVX2.s.inc by the liboqs integration patch so that it is only
// assembled through this file). Assembling it through the C preprocessor lets the
// symbol prefixes of sdith_oqs_config.h (force-included) apply to the assembly as well.
//
// The reference build assembles it only when OQS_ACCEL_SYMMETRIC is on.

#if !defined(ONLY_REF_IMPLEMENTATION) || defined(SDITH_OQS_REF_ACCEL)

#ifdef __APPLE__
#define SDITH_OQS_US(s) SDITH_OQS_XPASTE3(_sdith_, SDITH_OQS_IMPL, _##s)
#define _KeccakP1600_Initialize               SDITH_OQS_US(KeccakP1600_Initialize)
#define _KeccakP1600_AddByte                  SDITH_OQS_US(KeccakP1600_AddByte)
#define _KeccakP1600_AddBytes                 SDITH_OQS_US(KeccakP1600_AddBytes)
#define _KeccakP1600_OverwriteBytes           SDITH_OQS_US(KeccakP1600_OverwriteBytes)
#define _KeccakP1600_OverwriteWithZeroes      SDITH_OQS_US(KeccakP1600_OverwriteWithZeroes)
#define _KeccakP1600_ExtractBytes             SDITH_OQS_US(KeccakP1600_ExtractBytes)
#define _KeccakP1600_ExtractAndAddBytes       SDITH_OQS_US(KeccakP1600_ExtractAndAddBytes)
#define _KeccakP1600_Permute_24rounds         SDITH_OQS_US(KeccakP1600_Permute_24rounds)
#define _KeccakP1600_Permute_12rounds         SDITH_OQS_US(KeccakP1600_Permute_12rounds)
#define _KeccakP1600_Permute_Nrounds          SDITH_OQS_US(KeccakP1600_Permute_Nrounds)
#define _KeccakF1600_FastLoop_Absorb          SDITH_OQS_US(KeccakF1600_FastLoop_Absorb)
#define _KeccakP1600_12rounds_FastLoop_Absorb SDITH_OQS_US(KeccakP1600_12rounds_FastLoop_Absorb)
.set add_underscore, 1
.set no_type, 1
.set no_size, 1
.set no_plt, 1
#endif

#include "lib/sha3/avx2/KeccakP-1600-AVX2.s.inc"

#elif defined(__ELF__)
.section .note.GNU-stack,"",%progbits
#endif
