// SPDX-License-Identifier: MIT
#ifndef OQS_SIG_SQISIGN_H
#define OQS_SIG_SQISIGN_H

#include <oqs/oqs.h>

#ifdef __cplusplus
extern "C" {
#endif

#define OQS_SIG_alg_sqisign_lvl1_ref "sqisign_lvl1_ref"
#define OQS_SIG_sqisign_lvl1_ref_length_public_key 65
#define OQS_SIG_sqisign_lvl1_ref_length_secret_key 353
#define OQS_SIG_sqisign_lvl1_ref_length_signature 148
#if defined(OQS_ENABLE_SIG_sqisign_lvl1_ref)
OQS_SIG *OQS_SIG_sqisign_lvl1_ref_new(void);
OQS_STATUS OQS_SIG_sqisign_lvl1_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl1_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl1_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_STATUS OQS_SIG_sqisign_lvl1_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl1_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_sqisign_lvl1_broadwell "sqisign_lvl1_broadwell"
#define OQS_SIG_sqisign_lvl1_broadwell_length_public_key 65
#define OQS_SIG_sqisign_lvl1_broadwell_length_secret_key 353
#define OQS_SIG_sqisign_lvl1_broadwell_length_signature 148
#if defined(OQS_ENABLE_SIG_sqisign_lvl1_broadwell)
OQS_SIG *OQS_SIG_sqisign_lvl1_broadwell_new(void);
OQS_STATUS OQS_SIG_sqisign_lvl1_broadwell_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl1_broadwell_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl1_broadwell_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_STATUS OQS_SIG_sqisign_lvl1_broadwell_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl1_broadwell_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_sqisign_lvl3_ref "sqisign_lvl3_ref"
#define OQS_SIG_sqisign_lvl3_ref_length_public_key 97
#define OQS_SIG_sqisign_lvl3_ref_length_secret_key 529
#define OQS_SIG_sqisign_lvl3_ref_length_signature 224
#if defined(OQS_ENABLE_SIG_sqisign_lvl3_ref)
OQS_SIG *OQS_SIG_sqisign_lvl3_ref_new(void);
OQS_STATUS OQS_SIG_sqisign_lvl3_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl3_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl3_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_STATUS OQS_SIG_sqisign_lvl3_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl3_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_sqisign_lvl3_broadwell "sqisign_lvl3_broadwell"
#define OQS_SIG_sqisign_lvl3_broadwell_length_public_key 97
#define OQS_SIG_sqisign_lvl3_broadwell_length_secret_key 529
#define OQS_SIG_sqisign_lvl3_broadwell_length_signature 224
#if defined(OQS_ENABLE_SIG_sqisign_lvl3_broadwell)
OQS_SIG *OQS_SIG_sqisign_lvl3_broadwell_new(void);
OQS_STATUS OQS_SIG_sqisign_lvl3_broadwell_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl3_broadwell_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl3_broadwell_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_STATUS OQS_SIG_sqisign_lvl3_broadwell_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl3_broadwell_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_sqisign_lvl5_ref "sqisign_lvl5_ref"
#define OQS_SIG_sqisign_lvl5_ref_length_public_key 129
#define OQS_SIG_sqisign_lvl5_ref_length_secret_key 701
#define OQS_SIG_sqisign_lvl5_ref_length_signature 292
#if defined(OQS_ENABLE_SIG_sqisign_lvl5_ref)
OQS_SIG *OQS_SIG_sqisign_lvl5_ref_new(void);
OQS_STATUS OQS_SIG_sqisign_lvl5_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl5_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl5_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_STATUS OQS_SIG_sqisign_lvl5_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl5_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_sqisign_lvl5_broadwell "sqisign_lvl5_broadwell"
#define OQS_SIG_sqisign_lvl5_broadwell_length_public_key 129
#define OQS_SIG_sqisign_lvl5_broadwell_length_secret_key 701
#define OQS_SIG_sqisign_lvl5_broadwell_length_signature 292
#if defined(OQS_ENABLE_SIG_sqisign_lvl5_broadwell)
OQS_SIG *OQS_SIG_sqisign_lvl5_broadwell_new(void);
OQS_STATUS OQS_SIG_sqisign_lvl5_broadwell_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl5_broadwell_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl5_broadwell_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_STATUS OQS_SIG_sqisign_lvl5_broadwell_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_STATUS OQS_SIG_sqisign_lvl5_broadwell_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#ifdef __cplusplus
}
#endif

#endif