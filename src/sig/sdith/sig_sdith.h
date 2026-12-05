// SPDX-License-Identifier: MIT

#ifndef OQS_SIG_SDITH_H
#define OQS_SIG_SDITH_H

#include <oqs/oqs.h>

#if defined(OQS_ENABLE_SIG_sdith_cat1_short)
#define OQS_SIG_sdith_cat1_short_length_public_key 70
#define OQS_SIG_sdith_cat1_short_length_secret_key 163
#define OQS_SIG_sdith_cat1_short_length_signature 3705

OQS_SIG *OQS_SIG_sdith_cat1_short_new(void);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx, size_t ctxlen, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_short_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx, size_t ctxlen, const uint8_t *public_key);
#endif

#if defined(OQS_ENABLE_SIG_sdith_cat1_fast)
#define OQS_SIG_sdith_cat1_fast_length_public_key 70
#define OQS_SIG_sdith_cat1_fast_length_secret_key 163
#define OQS_SIG_sdith_cat1_fast_length_signature 4484

OQS_SIG *OQS_SIG_sdith_cat1_fast_new(void);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_fast_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_fast_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_fast_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_fast_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx, size_t ctxlen, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat1_fast_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx, size_t ctxlen, const uint8_t *public_key);
#endif

#if defined(OQS_ENABLE_SIG_sdith_cat3_short)
#define OQS_SIG_sdith_cat3_short_length_public_key 98
#define OQS_SIG_sdith_cat3_short_length_secret_key 232
#define OQS_SIG_sdith_cat3_short_length_signature 7964

OQS_SIG *OQS_SIG_sdith_cat3_short_new(void);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx, size_t ctxlen, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_short_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx, size_t ctxlen, const uint8_t *public_key);
#endif

#if defined(OQS_ENABLE_SIG_sdith_cat3_fast)
#define OQS_SIG_sdith_cat3_fast_length_public_key 98
#define OQS_SIG_sdith_cat3_fast_length_secret_key 232
#define OQS_SIG_sdith_cat3_fast_length_signature 9916

OQS_SIG *OQS_SIG_sdith_cat3_fast_new(void);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_fast_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_fast_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_fast_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_fast_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx, size_t ctxlen, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat3_fast_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx, size_t ctxlen, const uint8_t *public_key);
#endif

#if defined(OQS_ENABLE_SIG_sdith_cat5_short)
#define OQS_SIG_sdith_cat5_short_length_public_key 132
#define OQS_SIG_sdith_cat5_short_length_secret_key 307
#define OQS_SIG_sdith_cat5_short_length_signature 14121

OQS_SIG *OQS_SIG_sdith_cat5_short_new(void);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx, size_t ctxlen, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_short_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx, size_t ctxlen, const uint8_t *public_key);
#endif

#if defined(OQS_ENABLE_SIG_sdith_cat5_fast)
#define OQS_SIG_sdith_cat5_fast_length_public_key 132
#define OQS_SIG_sdith_cat5_fast_length_secret_key 307
#define OQS_SIG_sdith_cat5_fast_length_signature 17540

OQS_SIG *OQS_SIG_sdith_cat5_fast_new(void);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_fast_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_fast_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_fast_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_fast_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx, size_t ctxlen, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_sdith_cat5_fast_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx, size_t ctxlen, const uint8_t *public_key);
#endif

#endif
