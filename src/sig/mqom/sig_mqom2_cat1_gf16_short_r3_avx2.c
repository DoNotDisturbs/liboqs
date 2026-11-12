// SPDX-License-Identifier: MIT

#include <stddef.h>
#include <stdint.h>

#include <oqs/sig_mqom.h>

/*
 * Upstream MQOM API symbols are namespaced at compile time by CMake via:
 *   APPLY_NAMESPACE=mqom2_cat1_gf16_short_r3_avx2_
 *   APPLY_PUBLIC_API_NAMESPACE=mqom2_cat1_gf16_short_r3_avx2_
 *
 * No upstream MQOM source file is modified.
 */
int mqom2_cat1_gf16_short_r3_avx2_crypto_sign_keypair(unsigned char *pk, unsigned char *sk);
int mqom2_cat1_gf16_short_r3_avx2_crypto_sign_signature(unsigned char *sig, size_t *siglen,
                                  const unsigned char *m, size_t mlen,
                                  const unsigned char *sk);
int mqom2_cat1_gf16_short_r3_avx2_crypto_sign_verify(const unsigned char *sig, size_t siglen,
                               const unsigned char *m, size_t mlen,
                               const unsigned char *pk);

#if defined(OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r3_avx2)

OQS_SIG *OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_new(void) {
    OQS_SIG *sig = OQS_MEM_malloc(sizeof(OQS_SIG));
    if (sig == NULL) {
        return NULL;
    }

    sig->method_name = OQS_SIG_alg_mqom2_cat1_gf16_short_r3_avx2;
    sig->alg_version = "MQOM v2.1.1 / 01af24ad01203ad08e84f71f59cfa47cbb574050";
    sig->claimed_nist_level = 1;
    sig->euf_cma = true;
    sig->suf_cma = false;
    sig->sig_with_ctx_support = false;

    sig->length_public_key = OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_length_public_key;
    sig->length_secret_key = OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_length_secret_key;
    sig->length_signature = OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_length_signature;

    sig->keypair = OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_keypair;
    sig->sign = OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_sign;
    sig->verify = OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_verify;
    sig->sign_with_ctx_str = OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_sign_with_ctx_str;
    sig->verify_with_ctx_str = OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_verify_with_ctx_str;

    return sig;
}

OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_keypair(uint8_t *public_key, uint8_t *secret_key) {
    return mqom2_cat1_gf16_short_r3_avx2_crypto_sign_keypair(public_key, secret_key) == 0
               ? OQS_SUCCESS
               : OQS_ERROR;
}

OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_sign(
        uint8_t *signature, size_t *signature_len,
        const uint8_t *message, size_t message_len,
        const uint8_t *secret_key) {
    return mqom2_cat1_gf16_short_r3_avx2_crypto_sign_signature(
               signature, signature_len, message, message_len, secret_key) == 0
               ? OQS_SUCCESS
               : OQS_ERROR;
}

OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_verify(
        const uint8_t *message, size_t message_len,
        const uint8_t *signature, size_t signature_len,
        const uint8_t *public_key) {
    return mqom2_cat1_gf16_short_r3_avx2_crypto_sign_verify(
               signature, signature_len, message, message_len, public_key) == 0
               ? OQS_SUCCESS
               : OQS_ERROR;
}

OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_sign_with_ctx_str(
        uint8_t *signature, size_t *signature_len,
        const uint8_t *message, size_t message_len,
        const uint8_t *ctx_str, size_t ctx_str_len,
        const uint8_t *secret_key) {
    (void)ctx_str;
    if (ctx_str_len != 0) {
        return OQS_ERROR;
    }
    return OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_sign(signature, signature_len, message, message_len, secret_key);
}

OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_verify_with_ctx_str(
        const uint8_t *message, size_t message_len,
        const uint8_t *signature, size_t signature_len,
        const uint8_t *ctx_str, size_t ctx_str_len,
        const uint8_t *public_key) {
    (void)ctx_str;
    if (ctx_str_len != 0) {
        return OQS_ERROR;
    }
    return OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_verify(message, message_len, signature, signature_len, public_key);
}

#endif /* OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r3_avx2 */
