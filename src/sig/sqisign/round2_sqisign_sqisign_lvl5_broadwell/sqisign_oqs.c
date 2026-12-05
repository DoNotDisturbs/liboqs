// SPDX-License-Identifier: Apache-2.0
// liboqs glue: detached-signature API on top of the SQIsign NIST API (src/sqisign.c).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <oqs/common.h>
#include <sig.h>
#include <encoded_sizes.h>

#define SQISIGN_OQS_API_CAT_(a, b) a##b
#define SQISIGN_OQS_API_CAT(a, b) SQISIGN_OQS_API_CAT_(a, b)
#define SQISIGN_OQS_API(f) SQISIGN_OQS_API_CAT(SQISIGN_OQS_API_PREFIX, f)

int SQISIGN_OQS_API(keypair)(uint8_t *pk, uint8_t *sk);
int SQISIGN_OQS_API(signature)(uint8_t *sig, size_t *siglen, const uint8_t *m, size_t mlen, const uint8_t *sk);
int SQISIGN_OQS_API(verify)(const uint8_t *sig, size_t siglen, const uint8_t *m, size_t mlen, const uint8_t *pk);

int
SQISIGN_OQS_API(keypair)(uint8_t *pk, uint8_t *sk)
{
    return sqisign_keypair(pk, sk);
}

int
SQISIGN_OQS_API(signature)(uint8_t *sig, size_t *siglen, const uint8_t *m, size_t mlen, const uint8_t *sk)
{
    unsigned long long smlen = 0;
    unsigned char *sm = OQS_MEM_malloc(SIGNATURE_BYTES + mlen);
    int ret;

    if (sm == NULL) {
        return -1;
    }
    ret = sqisign_sign(sm, &smlen, m, (unsigned long long)mlen, sk);
    if (ret == 0 && smlen == SIGNATURE_BYTES + (unsigned long long)mlen) {
        memcpy(sig, sm, SIGNATURE_BYTES);
        *siglen = SIGNATURE_BYTES;
    } else {
        ret = -1;
    }
    // sm only holds the (public) signature and message
    OQS_MEM_insecure_free(sm);
    return ret;
}

int
SQISIGN_OQS_API(verify)(const uint8_t *sig, size_t siglen, const uint8_t *m, size_t mlen, const uint8_t *pk)
{
    if (siglen != SIGNATURE_BYTES) {
        return -1;
    }
    return sqisign_verify(m, (unsigned long long)mlen, sig, (unsigned long long)siglen, pk);
}
