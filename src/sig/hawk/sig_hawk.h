// SPDX-License-Identifier: MIT

#ifndef OQS_SIG_HAWK_H
#define OQS_SIG_HAWK_H

#include <oqs/oqs.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * HAWK Round-2-era source:
 *   https://github.com/hawk-sign/dev
 *   commit 1b9fef52559273fe7b40fe3e22968eaedd3a4c2a
 *
 * Generic Hawk-512 / Hawk-1024 remain temporary compatibility aliases to
 * the REF backend until the centralized Round-2 registration pass.
 * Benchmarking must use the explicit -ref / -avx2 methods.
 */

/* ---------------- Hawk-512 ---------------- */

#define OQS_SIG_alg_hawk_512 "Hawk-512"
#define OQS_SIG_alg_hawk_512_ref "Hawk-512-ref"
#define OQS_SIG_alg_hawk_512_avx2 "Hawk-512-avx2"

#define OQS_SIG_hawk_512_length_public_key 1024
#define OQS_SIG_hawk_512_length_secret_key 184
#define OQS_SIG_hawk_512_length_signature 555

#if defined(OQS_ENABLE_SIG_hawk_512)
OQS_SIG *OQS_SIG_hawk_512_new(void);
OQS_API OQS_STATUS OQS_SIG_hawk_512_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_512_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_512_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_hawk_512_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_512_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#if defined(OQS_ENABLE_SIG_hawk_512_ref)
OQS_SIG *OQS_SIG_hawk_512_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_hawk_512_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_512_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_512_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_hawk_512_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_512_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#if defined(OQS_ENABLE_SIG_hawk_512_avx2)
OQS_SIG *OQS_SIG_hawk_512_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_hawk_512_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_512_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_512_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_hawk_512_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_512_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

/* ---------------- Hawk-1024 ---------------- */

#define OQS_SIG_alg_hawk_1024 "Hawk-1024"
#define OQS_SIG_alg_hawk_1024_ref "Hawk-1024-ref"
#define OQS_SIG_alg_hawk_1024_avx2 "Hawk-1024-avx2"

#define OQS_SIG_hawk_1024_length_public_key 2440
#define OQS_SIG_hawk_1024_length_secret_key 360
#define OQS_SIG_hawk_1024_length_signature 1221

#if defined(OQS_ENABLE_SIG_hawk_1024)
OQS_SIG *OQS_SIG_hawk_1024_new(void);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#if defined(OQS_ENABLE_SIG_hawk_1024_ref)
OQS_SIG *OQS_SIG_hawk_1024_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#if defined(OQS_ENABLE_SIG_hawk_1024_avx2)
OQS_SIG *OQS_SIG_hawk_1024_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_hawk_1024_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#ifdef __cplusplus
}
#endif

#endif /* OQS_SIG_HAWK_H */
