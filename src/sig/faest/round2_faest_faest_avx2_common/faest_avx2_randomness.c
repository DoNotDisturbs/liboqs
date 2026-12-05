// SPDX-License-Identifier: MIT
//
// liboqs glue for the FAEST AVX2 implementation: rand_bytes (randomness.h) draws from
// OQS_randombytes (replaces randomness_os.c / randomness_randombytes.c of the package).

#include <oqs/rand.h>

#include "randomness.h"

int rand_bytes(uint8_t *dst, size_t num_bytes) {
	OQS_randombytes(dst, num_bytes);
	return 0;
}
