// SPDX-License-Identifier: MIT
#include <oqs/sig_sqisign.h>

#if defined(OQS_ENABLE_SIG_sqisign_lvl3_broadwell)

#include <stdint.h>
#include <stddef.h>
#include <string.h>

extern int sqisign_lvl3_broadwell_crypto_sign_keypair(unsigned char *pk, unsigned char *sk);
extern int sqisign_lvl3_broadwell_crypto_sign(unsigned char *sm, unsigned long long *smlen,
                              const unsigned char *m, unsigned long long mlen,
                              const unsigned char *sk);
extern int sqisign_lvl3_broadwell_crypto_sign_open(unsigned char *m, unsigned long long *mlen,
                                   const unsigned char *sm, unsigned long long smlen,
                                   const unsigned char *pk);

OQS_SIG *OQS_SIG_sqisign_lvl3_broadwell_new(void) {
    OQS_SIG *sig = OQS_MEM_calloc(1, sizeof(OQS_SIG));
    if (sig == NULL) return NULL;

    sig->method_name = OQS_SIG_alg_sqisign_lvl3_broadwell;
    sig->alg_version = "SQIsign Round-2";
    sig->claimed_nist_level = 3;
    sig->euf_cma = true;
    sig->suf_cma = false;
    sig->sig_with_ctx_support = false;

    sig->length_public_key = OQS_SIG_sqisign_lvl3_broadwell_length_public_key;
    sig->length_secret_key = OQS_SIG_sqisign_lvl3_broadwell_length_secret_key;
    sig->length_signature = OQS_SIG_sqisign_lvl3_broadwell_length_signature;

    sig->keypair = OQS_SIG_sqisign_lvl3_broadwell_keypair;
    sig->sign = OQS_SIG_sqisign_lvl3_broadwell_sign;
    sig->verify = OQS_SIG_sqisign_lvl3_broadwell_verify;
    sig->sign_with_ctx_str = OQS_SIG_sqisign_lvl3_broadwell_sign_with_ctx_str;
    sig->verify_with_ctx_str = OQS_SIG_sqisign_lvl3_broadwell_verify_with_ctx_str;
    return sig;
}

OQS_STATUS OQS_SIG_sqisign_lvl3_broadwell_keypair(uint8_t *public_key, uint8_t *secret_key) {
    return sqisign_lvl3_broadwell_crypto_sign_keypair(public_key, secret_key) == 0 ? OQS_SUCCESS : OQS_ERROR;
}

OQS_STATUS OQS_SIG_sqisign_lvl3_broadwell_sign(uint8_t *signature, size_t *signature_len,
                              const uint8_t *message, size_t message_len,
                              const uint8_t *secret_key) {
    if (!signature || !signature_len || !secret_key || (!message && message_len != 0))
        return OQS_ERROR;

    size_t sm_cap = message_len + OQS_SIG_sqisign_lvl3_broadwell_length_signature;
    uint8_t *sm = OQS_MEM_malloc(sm_cap);
    if (sm == NULL) return OQS_ERROR;

    unsigned long long smlen = 0;
    int rc = sqisign_lvl3_broadwell_crypto_sign(sm, &smlen, message,
                                (unsigned long long)message_len, secret_key);
    if (rc != 0 || smlen != sm_cap) {
        OQS_MEM_secure_free(sm, sm_cap);
        return OQS_ERROR;
    }

    /* SQIsign NIST API encodes signed message as signature || message. */
    memcpy(signature, sm, OQS_SIG_sqisign_lvl3_broadwell_length_signature);
    *signature_len = OQS_SIG_sqisign_lvl3_broadwell_length_signature;
    OQS_MEM_secure_free(sm, sm_cap);
    return OQS_SUCCESS;
}

OQS_STATUS OQS_SIG_sqisign_lvl3_broadwell_verify(const uint8_t *message, size_t message_len,
                                const uint8_t *signature, size_t signature_len,
                                const uint8_t *public_key) {
    if (!signature || !public_key || (!message && message_len != 0))
        return OQS_ERROR;
    if (signature_len != OQS_SIG_sqisign_lvl3_broadwell_length_signature)
        return OQS_ERROR;

    size_t sm_len = signature_len + message_len;
    uint8_t *sm = OQS_MEM_malloc(sm_len);
    uint8_t *opened = OQS_MEM_malloc(message_len ? message_len : 1);
    if (!sm || !opened) {
        OQS_MEM_secure_free(sm, sm_len);
        OQS_MEM_secure_free(opened, message_len ? message_len : 1);
        return OQS_ERROR;
    }

    memcpy(sm, signature, signature_len);
    if (message_len) memcpy(sm + signature_len, message, message_len);

    unsigned long long opened_len = 0;
    int rc = sqisign_lvl3_broadwell_crypto_sign_open(opened, &opened_len, sm,
                                     (unsigned long long)sm_len, public_key);

    OQS_STATUS out = OQS_ERROR;
    if (rc == 0 && opened_len == message_len &&
        (message_len == 0 || memcmp(opened, message, message_len) == 0))
        out = OQS_SUCCESS;

    OQS_MEM_secure_free(sm, sm_len);
    OQS_MEM_secure_free(opened, message_len ? message_len : 1);
    return out;
}

OQS_STATUS OQS_SIG_sqisign_lvl3_broadwell_sign_with_ctx_str(uint8_t *signature, size_t *signature_len,
                                           const uint8_t *message, size_t message_len,
                                           const uint8_t *ctx_str, size_t ctx_str_len,
                                           const uint8_t *secret_key) {
    if (ctx_str != NULL || ctx_str_len != 0) return OQS_ERROR;
    return OQS_SIG_sqisign_lvl3_broadwell_sign(signature, signature_len, message, message_len, secret_key);
}

OQS_STATUS OQS_SIG_sqisign_lvl3_broadwell_verify_with_ctx_str(const uint8_t *message, size_t message_len,
                                             const uint8_t *signature, size_t signature_len,
                                             const uint8_t *ctx_str, size_t ctx_str_len,
                                             const uint8_t *public_key) {
    if (ctx_str != NULL || ctx_str_len != 0) return OQS_ERROR;
    return OQS_SIG_sqisign_lvl3_broadwell_verify(message, message_len, signature, signature_len, public_key);
}

#endif
