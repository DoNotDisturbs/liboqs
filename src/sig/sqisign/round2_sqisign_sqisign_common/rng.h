// SPDX-License-Identifier: Apache-2.0
// liboqs glue: replaces include/rng.h of the SQIsign package; randomness comes from OQS_randombytes.

#ifndef rng_h
#define rng_h

#include <stddef.h>
#include <oqs/rand.h>

static inline int
randombytes(unsigned char *x, unsigned long long xlen)
{
    OQS_randombytes(x, (size_t)xlen);
    return 0;
}

#endif /* rng_h */
