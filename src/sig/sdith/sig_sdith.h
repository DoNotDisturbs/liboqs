// SPDX-License-Identifier: MIT
#ifndef OQS_SIG_SDITH_H
#define OQS_SIG_SDITH_H

#include <oqs/oqs.h>

#ifdef __cplusplus
extern "C" {
#endif

#define OQS_SIG_alg_sdith_cat1_short_ref "sdith_cat1_short_ref"
#define OQS_SIG_sdith_cat1_short_ref_length_public_key 70
#define OQS_SIG_sdith_cat1_short_ref_length_secret_key 163
#define OQS_SIG_sdith_cat1_short_ref_length_signature 3705

#if defined(OQS_ENABLE_SIG_sdith_cat1_short_ref)
OQS_SIG *OQS_SIG_sdith_cat1_short_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_sdith_cat1_short_avx2 "sdith_cat1_short_avx2"
#define OQS_SIG_sdith_cat1_short_avx2_length_public_key 70
#define OQS_SIG_sdith_cat1_short_avx2_length_secret_key 163
#define OQS_SIG_sdith_cat1_short_avx2_length_signature 3705

#if defined(OQS_ENABLE_SIG_sdith_cat1_short_avx2)
OQS_SIG *OQS_SIG_sdith_cat1_short_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_sdith_cat3_short_ref "sdith_cat3_short_ref"
#define OQS_SIG_sdith_cat3_short_ref_length_public_key 98
#define OQS_SIG_sdith_cat3_short_ref_length_secret_key 232
#define OQS_SIG_sdith_cat3_short_ref_length_signature 7964

#if defined(OQS_ENABLE_SIG_sdith_cat3_short_ref)
OQS_SIG *OQS_SIG_sdith_cat3_short_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_sdith_cat3_short_avx2 "sdith_cat3_short_avx2"
#define OQS_SIG_sdith_cat3_short_avx2_length_public_key 98
#define OQS_SIG_sdith_cat3_short_avx2_length_secret_key 232
#define OQS_SIG_sdith_cat3_short_avx2_length_signature 7964

#if defined(OQS_ENABLE_SIG_sdith_cat3_short_avx2)
OQS_SIG *OQS_SIG_sdith_cat3_short_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_sdith_cat5_short_ref "sdith_cat5_short_ref"
#define OQS_SIG_sdith_cat5_short_ref_length_public_key 132
#define OQS_SIG_sdith_cat5_short_ref_length_secret_key 307
#define OQS_SIG_sdith_cat5_short_ref_length_signature 14121

#if defined(OQS_ENABLE_SIG_sdith_cat5_short_ref)
OQS_SIG *OQS_SIG_sdith_cat5_short_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_sdith_cat5_short_avx2 "sdith_cat5_short_avx2"
#define OQS_SIG_sdith_cat5_short_avx2_length_public_key 132
#define OQS_SIG_sdith_cat5_short_avx2_length_secret_key 307
#define OQS_SIG_sdith_cat5_short_avx2_length_signature 14121

#if defined(OQS_ENABLE_SIG_sdith_cat5_short_avx2)
OQS_SIG *OQS_SIG_sdith_cat5_short_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#ifdef __cplusplus
}
#endif

#endif