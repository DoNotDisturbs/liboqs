// SPDX-License-Identifier: MIT
#include <oqs/sig_faest.h>

#if defined(OQS_ENABLE_SIG_faest_em_192s_ref)
#include "round2_ref/params/faest_em_192s/faest_em_192s.h"
#include <stdlib.h>
#include <string.h>

OQS_SIG *OQS_SIG_faest_em_192s_ref_new(void) {
    OQS_SIG *obj = malloc(sizeof(OQS_SIG));
    if (obj == NULL) return NULL;
    memset(obj, 0, sizeof(*obj));
    obj->method_name = OQS_SIG_alg_faest_em_192s_ref;
    obj->alg_version = "FAEST Round-2 REF v2.0.5";
    obj->claimed_nist_level = 3;
    obj->euf_cma = true;
    obj->sig_with_ctx_support = false;
    obj->length_public_key = OQS_SIG_faest_em_192s_ref_length_public_key;
    obj->length_secret_key = OQS_SIG_faest_em_192s_ref_length_secret_key;
    obj->length_signature = OQS_SIG_faest_em_192s_ref_length_signature;
    obj->keypair = OQS_SIG_faest_em_192s_ref_keypair;
    obj->sign = OQS_SIG_faest_em_192s_ref_sign;
    obj->verify = OQS_SIG_faest_em_192s_ref_verify;
    obj->sign_with_ctx_str = OQS_SIG_faest_em_192s_ref_sign_with_ctx_str;
    obj->verify_with_ctx_str = OQS_SIG_faest_em_192s_ref_verify_with_ctx_str;
    return obj;
}

OQS_API OQS_STATUS OQS_SIG_faest_em_192s_ref_keypair(uint8_t *public_key, uint8_t *secret_key) {
    return faest_em_192s_keygen(public_key, secret_key) == 0 ? OQS_SUCCESS : OQS_ERROR;
}

OQS_API OQS_STATUS OQS_SIG_faest_em_192s_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key) {
    size_t out_len = OQS_SIG_faest_em_192s_ref_length_signature;
    int rc = faest_em_192s_sign(secret_key, message, message_len, signature, &out_len);
    if (rc != 0) return OQS_ERROR;
    *signature_len = out_len;
    return OQS_SUCCESS;
}

OQS_API OQS_STATUS OQS_SIG_faest_em_192s_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key) {
    return faest_em_192s_verify(public_key, message, message_len, signature, signature_len) == 0 ? OQS_SUCCESS : OQS_ERROR;
}

OQS_API OQS_STATUS OQS_SIG_faest_em_192s_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key) {
    (void)ctx_str;
    if (ctx_str_len != 0) return OQS_ERROR;
    return OQS_SIG_faest_em_192s_ref_sign(signature, signature_len, message, message_len, secret_key);
}

OQS_API OQS_STATUS OQS_SIG_faest_em_192s_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key) {
    (void)ctx_str;
    if (ctx_str_len != 0) return OQS_ERROR;
    return OQS_SIG_faest_em_192s_ref_verify(message, message_len, signature, signature_len, public_key);
}
#endif
