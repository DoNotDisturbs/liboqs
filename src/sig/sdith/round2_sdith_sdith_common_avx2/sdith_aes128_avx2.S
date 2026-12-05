// SPDX-License-Identifier: MIT
//
// liboqs wrapper around the AES-128 CTR AVX2/AES-NI assembly shipped in the SDitH
// optimized implementation (lib/aes/aes128_ctrle_special_avx2_unix.s, renamed to
// aes128_ctrle_special_avx2_unix.s.inc by the liboqs integration patch so that it is
// only assembled through this file). Assembling it through the C preprocessor lets the
// symbol prefixes of sdith_oqs_config.h (force-included) apply to the assembly as well.

#include "aes128_ctrle_special_avx2_unix.s.inc"
