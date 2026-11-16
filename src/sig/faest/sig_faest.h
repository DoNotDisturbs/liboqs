// SPDX-License-Identifier: MIT

#ifndef OQS_SIG_FAEST_H
#define OQS_SIG_FAEST_H

#include <oqs/oqs.h>

#ifdef __cplusplus
extern "C" {
#endif

#define OQS_SIG_alg_faest_128s_ref "FAEST-128s-ref"
#define OQS_SIG_faest_128s_ref_length_public_key 32
#define OQS_SIG_faest_128s_ref_length_secret_key 32
#define OQS_SIG_faest_128s_ref_length_signature 4506
OQS_SIG *OQS_SIG_faest_128s_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_faest_128s_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_128s_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_128s_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_faest_128s_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_128s_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);

#define OQS_SIG_alg_faest_128s_avx2 "FAEST-128s-avx2"
#define OQS_SIG_faest_128s_avx2_length_public_key 32
#define OQS_SIG_faest_128s_avx2_length_secret_key 32
#define OQS_SIG_faest_128s_avx2_length_signature 4506
OQS_SIG *OQS_SIG_faest_128s_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_faest_128s_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_128s_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_128s_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_faest_128s_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_128s_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);

#define OQS_SIG_alg_faest_192s_ref "FAEST-192s-ref"
#define OQS_SIG_faest_192s_ref_length_public_key 48
#define OQS_SIG_faest_192s_ref_length_secret_key 40
#define OQS_SIG_faest_192s_ref_length_signature 11260
OQS_SIG *OQS_SIG_faest_192s_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_faest_192s_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_192s_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_192s_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_faest_192s_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_192s_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);

#define OQS_SIG_alg_faest_192s_avx2 "FAEST-192s-avx2"
#define OQS_SIG_faest_192s_avx2_length_public_key 48
#define OQS_SIG_faest_192s_avx2_length_secret_key 40
#define OQS_SIG_faest_192s_avx2_length_signature 11260
OQS_SIG *OQS_SIG_faest_192s_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_faest_192s_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_192s_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_192s_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_faest_192s_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_192s_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);

#define OQS_SIG_alg_faest_256s_ref "FAEST-256s-ref"
#define OQS_SIG_faest_256s_ref_length_public_key 48
#define OQS_SIG_faest_256s_ref_length_secret_key 48
#define OQS_SIG_faest_256s_ref_length_signature 20696
OQS_SIG *OQS_SIG_faest_256s_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_faest_256s_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_256s_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_256s_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_faest_256s_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_256s_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);

#define OQS_SIG_alg_faest_256s_avx2 "FAEST-256s-avx2"
#define OQS_SIG_faest_256s_avx2_length_public_key 48
#define OQS_SIG_faest_256s_avx2_length_secret_key 48
#define OQS_SIG_faest_256s_avx2_length_signature 20696
OQS_SIG *OQS_SIG_faest_256s_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_faest_256s_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_256s_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_256s_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_faest_256s_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_256s_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);

#define OQS_SIG_alg_faest_em_128s_ref "FAEST-EM-128s-ref"
#define OQS_SIG_faest_em_128s_ref_length_public_key 32
#define OQS_SIG_faest_em_128s_ref_length_secret_key 32
#define OQS_SIG_faest_em_128s_ref_length_signature 3906
OQS_SIG *OQS_SIG_faest_em_128s_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_faest_em_128s_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_128s_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_128s_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_128s_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_128s_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);

#define OQS_SIG_alg_faest_em_128s_avx2 "FAEST-EM-128s-avx2"
#define OQS_SIG_faest_em_128s_avx2_length_public_key 32
#define OQS_SIG_faest_em_128s_avx2_length_secret_key 32
#define OQS_SIG_faest_em_128s_avx2_length_signature 3906
OQS_SIG *OQS_SIG_faest_em_128s_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_faest_em_128s_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_128s_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_128s_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_128s_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_128s_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);

#define OQS_SIG_alg_faest_em_192s_ref "FAEST-EM-192s-ref"
#define OQS_SIG_faest_em_192s_ref_length_public_key 48
#define OQS_SIG_faest_em_192s_ref_length_secret_key 48
#define OQS_SIG_faest_em_192s_ref_length_signature 9340
OQS_SIG *OQS_SIG_faest_em_192s_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_faest_em_192s_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_192s_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_192s_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_192s_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_192s_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);

#define OQS_SIG_alg_faest_em_192s_avx2 "FAEST-EM-192s-avx2"
#define OQS_SIG_faest_em_192s_avx2_length_public_key 48
#define OQS_SIG_faest_em_192s_avx2_length_secret_key 48
#define OQS_SIG_faest_em_192s_avx2_length_signature 9340
OQS_SIG *OQS_SIG_faest_em_192s_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_faest_em_192s_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_192s_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_192s_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_192s_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_192s_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);

#define OQS_SIG_alg_faest_em_256s_ref "FAEST-EM-256s-ref"
#define OQS_SIG_faest_em_256s_ref_length_public_key 64
#define OQS_SIG_faest_em_256s_ref_length_secret_key 64
#define OQS_SIG_faest_em_256s_ref_length_signature 17984
OQS_SIG *OQS_SIG_faest_em_256s_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_faest_em_256s_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_256s_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_256s_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_256s_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_256s_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);

#define OQS_SIG_alg_faest_em_256s_avx2 "FAEST-EM-256s-avx2"
#define OQS_SIG_faest_em_256s_avx2_length_public_key 64
#define OQS_SIG_faest_em_256s_avx2_length_secret_key 64
#define OQS_SIG_faest_em_256s_avx2_length_signature 17984
OQS_SIG *OQS_SIG_faest_em_256s_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_faest_em_256s_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_256s_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_256s_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_256s_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_faest_em_256s_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // OQS_SIG_FAEST_H
