// SPDX-License-Identifier: MIT
//
// liboqs adapter for QR-UOV: detached NIST-style signature API for the parameter set
// selected at compile time (QRUOV_PARAM_*, PRG_IS_AES). Mirrors src/sign.c of the
// NIST package (same randomness consumption, hence identical KATs); the signature is
// salt || s, i.e. the first QRUOV_SIG_LEN bytes of the package's signed message.

#include <stdint.h>
#include <string.h>

#include <oqs/rand.h>

#include "qruov.h"
#include "qrop.h"
#include "util.h"

#define QRUOV_OQS_PASTE2(a, b) a##b
#define QRUOV_OQS_XPASTE2(a, b) QRUOV_OQS_PASTE2(a, b)
#define QRUOV_OQS_API(fn) QRUOV_OQS_XPASTE2(QRUOV_OQS_API_PREFIX, fn)

int QRUOV_OQS_API(keypair)(uint8_t *pk, uint8_t *sk);
int QRUOV_OQS_API(signature)(uint8_t *sig, size_t *siglen, const uint8_t *m, size_t mlen, const uint8_t *sk);
int QRUOV_OQS_API(verify)(const uint8_t *sig, size_t siglen, const uint8_t *m, size_t mlen, const uint8_t *pk);

int QRUOV_OQS_API(keypair)(uint8_t *pk, uint8_t *sk)
{
    SEED_PK seed_pk;
    SEED_SK seed_sk;
    OQS_randombytes(seed_sk, SEED_SK_LEN);
    prepare_seed_pk_from_seed(seed_pk, seed_sk);
    qruov_init();
    memcpy(pk, seed_pk, SEED_PK_LEN);
    qruov_keygen(seed_pk, seed_sk, pk + SEED_PK_LEN);
    memcpy(sk, seed_sk, SEED_SK_LEN);
    secure_zero(seed_sk, sizeof(seed_sk));
    return 0;
}

int QRUOV_OQS_API(signature)(uint8_t *sig, size_t *siglen, const uint8_t *m, size_t mlen, const uint8_t *sk)
{
    int ret = -1;
    SEED_PK seed_pk;
    SEED_SK seed_sk, seed_y, seed_r, seed_sol;
    SALT sig_r;
    SIG_S sig_s;
    *siglen = 0;
    memcpy(seed_sk, sk, SEED_SK_LEN);
    prepare_seed_pk_from_seed(seed_pk, seed_sk);
    OQS_randombytes(seed_y, SEED_SK_LEN);
    OQS_randombytes(seed_r, SEED_SK_LEN);
    OQS_randombytes(seed_sol, SEED_SK_LEN);
    qruov_init();
    if (qruov_sign(seed_pk, seed_sk, seed_y, seed_r, seed_sol, m, mlen, sig_r, sig_s) != 0) goto cleanup;
    memcpy(sig, sig_r, SALT_LEN);
    store_fq(sig + SALT_LEN, sig_s, SIG_S_COEFF_LEN);
    *siglen = QRUOV_SIG_LEN;
    ret = 0;
cleanup:
    secure_zero(seed_sk, sizeof(seed_sk));
    secure_zero(seed_y, sizeof(seed_y));
    secure_zero(seed_r, sizeof(seed_r));
    secure_zero(seed_sol, sizeof(seed_sol));
    return ret;
}

int QRUOV_OQS_API(verify)(const uint8_t *sig, size_t siglen, const uint8_t *m, size_t mlen, const uint8_t *pk)
{
    SEED_PK seed_pk;
    SALT sig_r;
    SIG_S sig_s;
    if (siglen != QRUOV_SIG_LEN) {
        return -1;
    }
    memcpy(seed_pk, pk, SEED_PK_LEN);
    memcpy(sig_r, sig, SALT_LEN);
    if (!load_fq_checked(sig_s, sig + SALT_LEN, SIG_S_COEFF_LEN)) {
        return -1;
    }
    qruov_init();
    if (!qruov_verify(seed_pk, pk + SEED_PK_LEN, m, mlen, sig_r, sig_s)) {
        return -1;
    }
    return 0;
}
