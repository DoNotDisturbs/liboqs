// SPDX-License-Identifier: MIT
#include <oqs/sig_qruov.h>

#if defined(OQS_ENABLE_SIG_qruov5q31L3v324m114_avx2a)

#include "api.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int OQS_qruov5q31L3v324m114_avx2a_randombytes(unsigned char *out, unsigned long long outlen) {
    OQS_randombytes(out, (size_t)outlen);
    return 0;
}

OQS_SIG *OQS_SIG_qruov5q31L3v324m114_avx2a_new(void) {
    OQS_SIG *sig = OQS_MEM_calloc(1, sizeof(OQS_SIG));
    if (sig == NULL) {
        return NULL;
    }

    sig->method_name = OQS_SIG_alg_qruov5q31L3v324m114_avx2a;
    sig->alg_version = "QR-UOV Round-2 / bc2c9616c5f8b2b9ba4688733d7b1488f900b336";
    sig->claimed_nist_level = 5;
    sig->euf_cma = true;
    sig->suf_cma = false;
    sig->sig_with_ctx_support = false;

    sig->length_public_key = OQS_SIG_qruov5q31L3v324m114_avx2a_length_public_key;
    sig->length_secret_key = OQS_SIG_qruov5q31L3v324m114_avx2a_length_secret_key;
    sig->length_signature = OQS_SIG_qruov5q31L3v324m114_avx2a_length_signature;

    sig->keypair = OQS_SIG_qruov5q31L3v324m114_avx2a_keypair;
    sig->sign = OQS_SIG_qruov5q31L3v324m114_avx2a_sign;
    sig->verify = OQS_SIG_qruov5q31L3v324m114_avx2a_verify;
    sig->sign_with_ctx_str = OQS_SIG_qruov5q31L3v324m114_avx2a_sign_with_ctx_str;
    sig->verify_with_ctx_str = OQS_SIG_qruov5q31L3v324m114_avx2a_verify_with_ctx_str;

    return sig;
}

OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_avx2a_keypair(uint8_t *public_key, uint8_t *secret_key) {
    return crypto_sign_keypair(public_key, secret_key) == 0 ? OQS_SUCCESS : OQS_ERROR;
}

OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_avx2a_sign(
        uint8_t *signature, size_t *signature_len,
        const uint8_t *message, size_t message_len,
        const uint8_t *secret_key) {

    if (signature == NULL || signature_len == NULL || secret_key == NULL ||
        (message == NULL && message_len != 0)) {
        return OQS_ERROR;
    }

    if (message_len > SIZE_MAX - CRYPTO_BYTES) {
        return OQS_ERROR;
    }

    size_t sm_len = CRYPTO_BYTES + message_len;
    uint8_t *sm = OQS_MEM_malloc(sm_len);
    if (sm == NULL) {
        return OQS_ERROR;
    }

    unsigned long long produced = 0;
    int rc = crypto_sign(sm, &produced, message,
                         (unsigned long long)message_len, secret_key);

    if (rc != 0 || produced != (unsigned long long)sm_len) {
        OQS_MEM_secure_free(sm, sm_len);
        return OQS_ERROR;
    }

    memcpy(signature, sm, CRYPTO_BYTES);
    *signature_len = CRYPTO_BYTES;
    OQS_MEM_secure_free(sm, sm_len);
    return OQS_SUCCESS;
}

OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_avx2a_verify(
        const uint8_t *message, size_t message_len,
        const uint8_t *signature, size_t signature_len,
        const uint8_t *public_key) {

    if (signature == NULL || public_key == NULL ||
        (message == NULL && message_len != 0) ||
        signature_len != CRYPTO_BYTES ||
        message_len > SIZE_MAX - signature_len) {
        return OQS_ERROR;
    }

    size_t sm_len = signature_len + message_len;
    uint8_t *sm = OQS_MEM_malloc(sm_len);
    uint8_t *opened = OQS_MEM_malloc(message_len ? message_len : 1);

    if (sm == NULL || opened == NULL) {
        OQS_MEM_insecure_free(sm);
        OQS_MEM_insecure_free(opened);
        return OQS_ERROR;
    }

    memcpy(sm, signature, signature_len);
    if (message_len) {
        memcpy(sm + signature_len, message, message_len);
    }

    unsigned long long opened_len = 0;
    int rc = crypto_sign_open(opened, &opened_len, sm,
                              (unsigned long long)sm_len, public_key);

    OQS_STATUS status = OQS_ERROR;
    if (rc == 0 &&
        opened_len == (unsigned long long)message_len &&
        (message_len == 0 || memcmp(opened, message, message_len) == 0)) {
        status = OQS_SUCCESS;
    }

    OQS_MEM_insecure_free(sm);
    OQS_MEM_insecure_free(opened);
    return status;
}

OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_avx2a_sign_with_ctx_str(
        uint8_t *signature, size_t *signature_len,
        const uint8_t *message, size_t message_len,
        const uint8_t *ctx_str, size_t ctx_str_len,
        const uint8_t *secret_key) {
    if (ctx_str != NULL || ctx_str_len != 0) {
        return OQS_ERROR;
    }
    return OQS_SIG_qruov5q31L3v324m114_avx2a_sign(signature, signature_len, message, message_len, secret_key);
}

OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_avx2a_verify_with_ctx_str(
        const uint8_t *message, size_t message_len,
        const uint8_t *signature, size_t signature_len,
        const uint8_t *ctx_str, size_t ctx_str_len,
        const uint8_t *public_key) {
    if (ctx_str != NULL || ctx_str_len != 0) {
        return OQS_ERROR;
    }
    return OQS_SIG_qruov5q31L3v324m114_avx2a_verify(message, message_len, signature, signature_len, public_key);
}

#endif
