// SPDX-License-Identifier: MIT
//
// liboqs wrapper around the AES-128 CTR AVX2/AES-NI assembly shipped in the SDitH
// optimized implementation (lib/aes/aes128_ctrle_special_avx2_unix.s, renamed to
// aes128_ctrle_special_avx2_unix.s.inc by the liboqs integration patch so that it is
// only assembled through this file). Assembling it through the C preprocessor lets the
// symbol prefixes of sdith_oqs_config.h (force-included) apply to the assembly as well.
//
// The reference build assembles it only when OQS_ACCEL_SYMMETRIC is on.

#if !defined(ONLY_REF_IMPLEMENTATION) || defined(SDITH_OQS_REF_ACCEL)

#ifdef __APPLE__
// Mach-O: C symbols carry a leading underscore, and there is no ELF .size directive.
#define SDITH_OQS_US(s) SDITH_OQS_XPASTE3(_sdith_, SDITH_OQS_IMPL, _##s)
#undef aes128_ctrle_set_key_avx2
#undef aes128_ctrle_oneshot_encrypt_2blocks_avx2
#undef aes128_encrypt_1block_avx2
#undef aes128_encrypt_2blocks_avx2
#undef aes128_encrypt_4blocks_avx2
#define aes128_ctrle_set_key_avx2                 SDITH_OQS_US(aes128_ctrle_set_key_avx2)
#define aes128_ctrle_oneshot_encrypt_2blocks_avx2 SDITH_OQS_US(aes128_ctrle_oneshot_encrypt_2blocks_avx2)
#define aes128_encrypt_1block_avx2                SDITH_OQS_US(aes128_encrypt_1block_avx2)
#define aes128_encrypt_2blocks_avx2               SDITH_OQS_US(aes128_encrypt_2blocks_avx2)
#define aes128_encrypt_4blocks_avx2               SDITH_OQS_US(aes128_encrypt_4blocks_avx2)
#define SDITH_ASM_SIZE(s)
#else
#define SDITH_ASM_SIZE(s) .size s, .-s
#endif

#include "lib/aes/aes128_ctrle_special_avx2_unix.s.inc"

#elif defined(__ELF__)
.section .note.GNU-stack,"",%progbits
#endif
