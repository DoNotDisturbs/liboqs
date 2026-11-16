// SPDX-License-Identifier: MIT
#include <oqs/sig_faest.h>

#if defined(OQS_ENABLE_SIG_faest_em_256s_avx2)
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

extern int OQS_FAEST_R2_AVX2_FAEST_EM_256S_crypto_sign_keypair(unsigned char *pk, unsigned char *sk);
extern int OQS_FAEST_R2_AVX2_FAEST_EM_256S_crypto_sign(unsigned char *sm, unsigned long long *smlen, const unsigned char *m, unsigned long long mlen, const unsigned char *sk);
extern int OQS_FAEST_R2_AVX2_FAEST_EM_256S_crypto_sign_open(unsigned char *m, unsigned long long *mlen, const unsigned char *sm, unsigned long long smlen, const unsigned char *pk);

OQS_SIG *OQS_SIG_faest_em_256s_avx2_new(void) {
    OQS_SIG *obj = malloc(sizeof(OQS_SIG));
    if (obj == NULL) return NULL;
    memset(obj, 0, sizeof(*obj));
    obj->method_name = OQS_SIG_alg_faest_em_256s_avx2;
    obj->alg_version = "FAEST Round-2 AVX2 v2.0.2";
    obj->claimed_nist_level = 5;
    obj->euf_cma = true;
    obj->sig_with_ctx_support = false;
    obj->length_public_key = OQS_SIG_faest_em_256s_avx2_length_public_key;
    obj->length_secret_key = OQS_SIG_faest_em_256s_avx2_length_secret_key;
    obj->length_signature = OQS_SIG_faest_em_256s_avx2_length_signature;
    obj->keypair = OQS_SIG_faest_em_256s_avx2_keypair;
    obj->sign = OQS_SIG_faest_em_256s_avx2_sign;
    obj->verify = OQS_SIG_faest_em_256s_avx2_verify;
    obj->sign_with_ctx_str = OQS_SIG_faest_em_256s_avx2_sign_with_ctx_str;
    obj->verify_with_ctx_str = OQS_SIG_faest_em_256s_avx2_verify_with_ctx_str;
    return obj;
}

OQS_API OQS_STATUS OQS_SIG_faest_em_256s_avx2_keypair(uint8_t *public_key, uint8_t *secret_key) {
    return OQS_FAEST_R2_AVX2_FAEST_EM_256S_crypto_sign_keypair(public_key, secret_key) == 0 ? OQS_SUCCESS : OQS_ERROR;
}

OQS_API OQS_STATUS OQS_SIG_faest_em_256s_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key) {
    const size_t sig_bytes = OQS_SIG_faest_em_256s_avx2_length_signature;
    if (message_len > SIZE_MAX - sig_bytes) return OQS_ERROR;
    size_t sm_bytes = message_len + sig_bytes;
    unsigned char *sm = malloc(sm_bytes == 0 ? 1 : sm_bytes);
    if (sm == NULL) return OQS_ERROR;
    unsigned long long smlen = 0;
    int rc = OQS_FAEST_R2_AVX2_FAEST_EM_256S_crypto_sign(sm, &smlen, message, (unsigned long long)message_len, secret_key);
    if (rc != 0 || smlen != (unsigned long long)sm_bytes) { free(sm); return OQS_ERROR; }
    memcpy(signature, sm + message_len, sig_bytes);
    *signature_len = sig_bytes;
    free(sm);
    return OQS_SUCCESS;
}

OQS_API OQS_STATUS OQS_SIG_faest_em_256s_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key) {
    if (signature_len != OQS_SIG_faest_em_256s_avx2_length_signature) return OQS_ERROR;
    if (message_len > SIZE_MAX - signature_len) return OQS_ERROR;
    size_t sm_bytes = message_len + signature_len;
    unsigned char *sm = malloc(sm_bytes == 0 ? 1 : sm_bytes);
    unsigned char *recovered = malloc(message_len == 0 ? 1 : message_len);
    if (sm == NULL || recovered == NULL) { free(sm); free(recovered); return OQS_ERROR; }
    memcpy(sm, message, message_len);
    memcpy(sm + message_len, signature, signature_len);
    unsigned long long recovered_len = 0;
    int rc = OQS_FAEST_R2_AVX2_FAEST_EM_256S_crypto_sign_open(recovered, &recovered_len, sm, (unsigned long long)sm_bytes, public_key);
    int ok = (rc == 0 && recovered_len == (unsigned long long)message_len && (message_len == 0 || memcmp(recovered, message, message_len) == 0));
    free(sm); free(recovered);
    return ok ? OQS_SUCCESS : OQS_ERROR;
}

OQS_API OQS_STATUS OQS_SIG_faest_em_256s_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key) {
    (void)ctx_str;
    if (ctx_str_len != 0) return OQS_ERROR;
    return OQS_SIG_faest_em_256s_avx2_sign(signature, signature_len, message, message_len, secret_key);
}

OQS_API OQS_STATUS OQS_SIG_faest_em_256s_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key) {
    (void)ctx_str;
    if (ctx_str_len != 0) return OQS_ERROR;
    return OQS_SIG_faest_em_256s_avx2_verify(message, message_len, signature, signature_len, public_key);
}
#endif
