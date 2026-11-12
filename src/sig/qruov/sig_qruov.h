// SPDX-License-Identifier: MIT
#ifndef OQS_SIG_QRUOV_H
#define OQS_SIG_QRUOV_H

#include <oqs/oqs.h>

#ifdef __cplusplus
extern "C" {
#endif

#define OQS_SIG_alg_qruov1q31L3v165m60_refa "qruov1q31L3v165m60_refa"
#define OQS_SIG_qruov1q31L3v165m60_refa_length_public_key 23641
#define OQS_SIG_qruov1q31L3v165m60_refa_length_secret_key 32
#define OQS_SIG_qruov1q31L3v165m60_refa_length_signature 157

#if defined(OQS_ENABLE_SIG_qruov1q31L3v165m60_refa)
OQS_SIG *OQS_SIG_qruov1q31L3v165m60_refa_new(void);
OQS_API OQS_STATUS OQS_SIG_qruov1q31L3v165m60_refa_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov1q31L3v165m60_refa_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov1q31L3v165m60_refa_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_qruov1q31L3v165m60_refa_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov1q31L3v165m60_refa_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_qruov1q31L3v165m60_avx2a "qruov1q31L3v165m60_avx2a"
#define OQS_SIG_qruov1q31L3v165m60_avx2a_length_public_key 23641
#define OQS_SIG_qruov1q31L3v165m60_avx2a_length_secret_key 32
#define OQS_SIG_qruov1q31L3v165m60_avx2a_length_signature 157

#if defined(OQS_ENABLE_SIG_qruov1q31L3v165m60_avx2a)
OQS_SIG *OQS_SIG_qruov1q31L3v165m60_avx2a_new(void);
OQS_API OQS_STATUS OQS_SIG_qruov1q31L3v165m60_avx2a_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov1q31L3v165m60_avx2a_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov1q31L3v165m60_avx2a_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_qruov1q31L3v165m60_avx2a_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov1q31L3v165m60_avx2a_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_qruov3q31L3v246m87_refa "qruov3q31L3v246m87_refa"
#define OQS_SIG_qruov3q31L3v246m87_refa_length_public_key 70984
#define OQS_SIG_qruov3q31L3v246m87_refa_length_secret_key 48
#define OQS_SIG_qruov3q31L3v246m87_refa_length_signature 233

#if defined(OQS_ENABLE_SIG_qruov3q31L3v246m87_refa)
OQS_SIG *OQS_SIG_qruov3q31L3v246m87_refa_new(void);
OQS_API OQS_STATUS OQS_SIG_qruov3q31L3v246m87_refa_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov3q31L3v246m87_refa_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov3q31L3v246m87_refa_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_qruov3q31L3v246m87_refa_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov3q31L3v246m87_refa_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_qruov3q31L3v246m87_avx2a "qruov3q31L3v246m87_avx2a"
#define OQS_SIG_qruov3q31L3v246m87_avx2a_length_public_key 70984
#define OQS_SIG_qruov3q31L3v246m87_avx2a_length_secret_key 48
#define OQS_SIG_qruov3q31L3v246m87_avx2a_length_signature 233

#if defined(OQS_ENABLE_SIG_qruov3q31L3v246m87_avx2a)
OQS_SIG *OQS_SIG_qruov3q31L3v246m87_avx2a_new(void);
OQS_API OQS_STATUS OQS_SIG_qruov3q31L3v246m87_avx2a_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov3q31L3v246m87_avx2a_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov3q31L3v246m87_avx2a_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_qruov3q31L3v246m87_avx2a_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov3q31L3v246m87_avx2a_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_qruov5q31L3v324m114_refa "qruov5q31L3v324m114_refa"
#define OQS_SIG_qruov5q31L3v324m114_refa_length_public_key 158421
#define OQS_SIG_qruov5q31L3v324m114_refa_length_secret_key 64
#define OQS_SIG_qruov5q31L3v324m114_refa_length_signature 306

#if defined(OQS_ENABLE_SIG_qruov5q31L3v324m114_refa)
OQS_SIG *OQS_SIG_qruov5q31L3v324m114_refa_new(void);
OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_refa_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_refa_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_refa_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_refa_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_refa_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_qruov5q31L3v324m114_avx2a "qruov5q31L3v324m114_avx2a"
#define OQS_SIG_qruov5q31L3v324m114_avx2a_length_public_key 158421
#define OQS_SIG_qruov5q31L3v324m114_avx2a_length_secret_key 64
#define OQS_SIG_qruov5q31L3v324m114_avx2a_length_signature 306

#if defined(OQS_ENABLE_SIG_qruov5q31L3v324m114_avx2a)
OQS_SIG *OQS_SIG_qruov5q31L3v324m114_avx2a_new(void);
OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_avx2a_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_avx2a_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_avx2a_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_avx2a_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_qruov5q31L3v324m114_avx2a_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#ifdef __cplusplus
}
#endif

#endif