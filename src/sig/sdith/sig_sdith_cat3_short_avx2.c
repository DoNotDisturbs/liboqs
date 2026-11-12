// SPDX-License-Identifier: MIT
#include <oqs/sig_sdith.h>

#if defined(OQS_ENABLE_SIG_sdith_cat3_short_avx2)

#include <stdint.h>
#include <stddef.h>
#include <string.h>

/* Backend-specific native declarations must be renamed before
 * including the upstream header so prototypes match the linked symbols. */
#define CAT3_SHORT_PARAMETERS OQS_SDITH_R2_AVX2_CAT3_SHORT_PARAMETERS
#define sdith_secret_key_bytes OQS_SDITH_R2_AVX2_sdith_secret_key_bytes
#define sdith_public_key_bytes OQS_SDITH_R2_AVX2_sdith_public_key_bytes
#define sdith_signature_bytes OQS_SDITH_R2_AVX2_sdith_signature_bytes
#define sdith_keygen_entropy_bytes OQS_SDITH_R2_AVX2_sdith_keygen_entropy_bytes
#define sdith_keygen_tmp_bytes OQS_SDITH_R2_AVX2_sdith_keygen_tmp_bytes
#define sdith_keygen OQS_SDITH_R2_AVX2_sdith_keygen
#define sdith_signature_entropy_bytes OQS_SDITH_R2_AVX2_sdith_signature_entropy_bytes
#define sdith_signature_tmp_bytes OQS_SDITH_R2_AVX2_sdith_signature_tmp_bytes
#define sdith_sign OQS_SDITH_R2_AVX2_sdith_sign
#define sdith_verify_tmp_bytes OQS_SDITH_R2_AVX2_sdith_verify_tmp_bytes
#define sdith_verify OQS_SDITH_R2_AVX2_sdith_verify

#include "sdith_signature.h"

#define SDITH_PARAMS CAT3_SHORT_PARAMETERS


OQS_SIG *OQS_SIG_sdith_cat3_short_avx2_new(void) {
    OQS_SIG *sig = OQS_MEM_calloc(1, sizeof(OQS_SIG));
    if (sig == NULL) return NULL;

    sig->method_name = OQS_SIG_alg_sdith_cat3_short_avx2;
    sig->alg_version = "SDitH Round-2 v2";
    sig->claimed_nist_level = 3;
    sig->euf_cma = true;
    sig->suf_cma = false;
    sig->sig_with_ctx_support = false;

    sig->length_public_key = OQS_SIG_sdith_cat3_short_avx2_length_public_key;
    sig->length_secret_key = OQS_SIG_sdith_cat3_short_avx2_length_secret_key;
    sig->length_signature = OQS_SIG_sdith_cat3_short_avx2_length_signature;

    sig->keypair = OQS_SIG_sdith_cat3_short_avx2_keypair;
    sig->sign = OQS_SIG_sdith_cat3_short_avx2_sign;
    sig->verify = OQS_SIG_sdith_cat3_short_avx2_verify;
    sig->sign_with_ctx_str = OQS_SIG_sdith_cat3_short_avx2_sign_with_ctx_str;
    sig->verify_with_ctx_str = OQS_SIG_sdith_cat3_short_avx2_verify_with_ctx_str;
    return sig;
}

OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_avx2_keypair(uint8_t *public_key, uint8_t *secret_key) {
    if (!public_key || !secret_key) return OQS_ERROR;

    if (sdith_public_key_bytes(&SDITH_PARAMS) != OQS_SIG_sdith_cat3_short_avx2_length_public_key ||
        sdith_secret_key_bytes(&SDITH_PARAMS) != OQS_SIG_sdith_cat3_short_avx2_length_secret_key ||
        sdith_signature_bytes(&SDITH_PARAMS) != OQS_SIG_sdith_cat3_short_avx2_length_signature) {
        return OQS_ERROR;
    }

    uint64_t entropy_bytes = sdith_keygen_entropy_bytes(&SDITH_PARAMS);
    uint64_t tmp_bytes = sdith_keygen_tmp_bytes(&SDITH_PARAMS);
    uint8_t *entropy = OQS_MEM_malloc((size_t)entropy_bytes);
    uint8_t *tmp = OQS_MEM_malloc((size_t)tmp_bytes);
    if (!entropy || !tmp) {
        OQS_MEM_secure_free(entropy, (size_t)entropy_bytes);
        OQS_MEM_secure_free(tmp, (size_t)tmp_bytes);
        return OQS_ERROR;
    }

    OQS_randombytes(entropy, (size_t)entropy_bytes);
    sdith_keygen(&SDITH_PARAMS, secret_key, public_key, entropy, tmp);

    OQS_MEM_secure_free(entropy, (size_t)entropy_bytes);
    OQS_MEM_secure_free(tmp, (size_t)tmp_bytes);
    return OQS_SUCCESS;
}

OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_avx2_sign(
        uint8_t *signature, size_t *signature_len,
        const uint8_t *message, size_t message_len,
        const uint8_t *secret_key) {
    if (!signature || !signature_len || !secret_key ||
        (!message && message_len != 0)) return OQS_ERROR;

    uint64_t entropy_bytes = sdith_signature_entropy_bytes(&SDITH_PARAMS);
    uint64_t tmp_bytes = sdith_signature_tmp_bytes(&SDITH_PARAMS);
    uint8_t *entropy = OQS_MEM_malloc((size_t)entropy_bytes);
    uint8_t *tmp = OQS_MEM_malloc((size_t)tmp_bytes);
    if (!entropy || !tmp) {
        OQS_MEM_secure_free(entropy, (size_t)entropy_bytes);
        OQS_MEM_secure_free(tmp, (size_t)tmp_bytes);
        return OQS_ERROR;
    }

    OQS_randombytes(entropy, (size_t)entropy_bytes);
    sdith_sign(&SDITH_PARAMS, signature, message, (uint64_t)message_len,
               secret_key, entropy, tmp);

    OQS_MEM_secure_free(entropy, (size_t)entropy_bytes);
    OQS_MEM_secure_free(tmp, (size_t)tmp_bytes);

    *signature_len = OQS_SIG_sdith_cat3_short_avx2_length_signature;
    return OQS_SUCCESS;
}

OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_avx2_verify(
        const uint8_t *message, size_t message_len,
        const uint8_t *signature, size_t signature_len,
        const uint8_t *public_key) {
    if (!signature || !public_key || (!message && message_len != 0))
        return OQS_ERROR;

    if (signature_len != OQS_SIG_sdith_cat3_short_avx2_length_signature)
        return OQS_ERROR;

    uint64_t tmp_bytes = sdith_verify_tmp_bytes(&SDITH_PARAMS);
    uint8_t *tmp = OQS_MEM_malloc((size_t)tmp_bytes);
    if (!tmp) return OQS_ERROR;

    uint8_t ok = sdith_verify(&SDITH_PARAMS, signature, message,
                              (uint64_t)message_len, public_key, tmp);
    OQS_MEM_secure_free(tmp, (size_t)tmp_bytes);
    return ok ? OQS_SUCCESS : OQS_ERROR;
}

OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_avx2_sign_with_ctx_str(
        uint8_t *signature, size_t *signature_len,
        const uint8_t *message, size_t message_len,
        const uint8_t *ctx_str, size_t ctx_str_len,
        const uint8_t *secret_key) {
    if (ctx_str != NULL || ctx_str_len != 0) return OQS_ERROR;
    return OQS_SIG_sdith_cat3_short_avx2_sign(signature, signature_len, message, message_len, secret_key);
}

OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_avx2_verify_with_ctx_str(
        const uint8_t *message, size_t message_len,
        const uint8_t *signature, size_t signature_len,
        const uint8_t *ctx_str, size_t ctx_str_len,
        const uint8_t *public_key) {
    if (ctx_str != NULL || ctx_str_len != 0) return OQS_ERROR;
    return OQS_SIG_sdith_cat3_short_avx2_verify(message, message_len, signature, signature_len, public_key);
}

#endif
