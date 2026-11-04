// SPDX-License-Identifier: MIT

#include <stddef.h>
#include <stdint.h>

#include <oqs/rand.h>
#include <oqs/sig_hawk.h>

/*
 * The namespace header is force-included by CMake before this file.
 * It rewrites the HAWK public names to the selected backend namespace.
 */
#include "hawk.h"

#if defined(OQS_ENABLE_SIG_hawk_1024_avx2)

#define HAWK_LOGN 10

static void oqs_hawk_rng(void *ctx, void *dst, size_t len) {
    (void)ctx;
    OQS_randombytes((uint8_t *)dst, len);
}

OQS_SIG *OQS_SIG_hawk_1024_avx2_new(void) {
    OQS_SIG *sig = OQS_MEM_malloc(sizeof(OQS_SIG));
    if (sig == NULL) {
        return NULL;
    }

    sig->method_name = OQS_SIG_alg_hawk_1024_avx2;
    sig->alg_version = "1b9fef52559273fe7b40fe3e22968eaedd3a4c2a";
    sig->claimed_nist_level = 5;
    sig->euf_cma = true;
    sig->suf_cma = false;
    sig->sig_with_ctx_support = false;

    sig->length_public_key = OQS_SIG_hawk_1024_length_public_key;
    sig->length_secret_key = OQS_SIG_hawk_1024_length_secret_key;
    sig->length_signature = OQS_SIG_hawk_1024_length_signature;

    sig->keypair = OQS_SIG_hawk_1024_avx2_keypair;
    sig->sign = OQS_SIG_hawk_1024_avx2_sign;
    sig->verify = OQS_SIG_hawk_1024_avx2_verify;
    sig->sign_with_ctx_str = OQS_SIG_hawk_1024_avx2_sign_with_ctx_str;
    sig->verify_with_ctx_str = OQS_SIG_hawk_1024_avx2_verify_with_ctx_str;

    return sig;
}

OQS_API OQS_STATUS OQS_SIG_hawk_1024_avx2_keypair(uint8_t *public_key, uint8_t *secret_key) {
    uint8_t tmp[HAWK_TMPSIZE_KEYGEN(HAWK_LOGN)];

    if (!hawk_keygen(HAWK_LOGN, secret_key, public_key,
                     oqs_hawk_rng, NULL, tmp, sizeof(tmp))) {
        return OQS_ERROR;
    }
    return OQS_SUCCESS;
}

OQS_API OQS_STATUS OQS_SIG_hawk_1024_avx2_sign(
        uint8_t *signature, size_t *signature_len,
        const uint8_t *message, size_t message_len,
        const uint8_t *secret_key) {
    uint8_t tmp[HAWK_TMPSIZE_SIGN(HAWK_LOGN)];
    shake_context sc;

    hawk_sign_start(&sc);
    shake_inject(&sc, message, message_len);

    if (!hawk_sign_finish(HAWK_LOGN, oqs_hawk_rng, NULL,
                          signature, &sc, secret_key,
                          tmp, sizeof(tmp))) {
        return OQS_ERROR;
    }

    *signature_len = HAWK_SIG_SIZE(HAWK_LOGN);
    return OQS_SUCCESS;
}

OQS_API OQS_STATUS OQS_SIG_hawk_1024_avx2_verify(
        const uint8_t *message, size_t message_len,
        const uint8_t *signature, size_t signature_len,
        const uint8_t *public_key) {
    uint8_t tmp[HAWK_TMPSIZE_VERIFY_FAST(HAWK_LOGN)];
    shake_context sc;

    if (signature_len != HAWK_SIG_SIZE(HAWK_LOGN)) {
        return OQS_ERROR;
    }

    hawk_verify_start(&sc);
    shake_inject(&sc, message, message_len);

    return hawk_verify_finish(
               HAWK_LOGN,
               signature, signature_len,
               &sc,
               public_key, HAWK_PUBKEY_SIZE(HAWK_LOGN),
               tmp, sizeof(tmp))
           ? OQS_SUCCESS
           : OQS_ERROR;
}

OQS_API OQS_STATUS OQS_SIG_hawk_1024_avx2_sign_with_ctx_str(
        uint8_t *signature, size_t *signature_len,
        const uint8_t *message, size_t message_len,
        const uint8_t *ctx_str, size_t ctx_str_len,
        const uint8_t *secret_key) {
    (void)ctx_str;
    if (ctx_str_len != 0) {
        return OQS_ERROR;
    }
    return OQS_SIG_hawk_1024_avx2_sign(
        signature, signature_len, message, message_len, secret_key);
}

OQS_API OQS_STATUS OQS_SIG_hawk_1024_avx2_verify_with_ctx_str(
        const uint8_t *message, size_t message_len,
        const uint8_t *signature, size_t signature_len,
        const uint8_t *ctx_str, size_t ctx_str_len,
        const uint8_t *public_key) {
    (void)ctx_str;
    if (ctx_str_len != 0) {
        return OQS_ERROR;
    }
    return OQS_SIG_hawk_1024_avx2_verify(
        message, message_len, signature, signature_len, public_key);
}

#endif /* OQS_ENABLE_SIG_hawk_1024_avx2 */
