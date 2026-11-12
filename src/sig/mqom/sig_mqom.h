// SPDX-License-Identifier: MIT
#ifndef OQS_SIG_MQOM_H
#define OQS_SIG_MQOM_H

#include <oqs/oqs.h>

#ifdef __cplusplus
extern "C" {
#endif

/* MQOM v2.1.1, NIST Additional Signatures Round-2 line.
 * Upstream: https://github.com/mqom/mqom-v2
 * Pin: 01af24ad01203ad08e84f71f59cfa47cbb574050
 * Selected benchmark family: GF(16), short, r3+r5, NIST levels 1/3/5.
 */

#define OQS_SIG_alg_mqom2_cat1_gf16_short_r3_ref "MQOM2-Cat1-GF16-Short-R3-ref"
#define OQS_SIG_mqom2_cat1_gf16_short_r3_ref_length_public_key 60
#define OQS_SIG_mqom2_cat1_gf16_short_r3_ref_length_secret_key 88
#define OQS_SIG_mqom2_cat1_gf16_short_r3_ref_length_signature 3060

#if defined(OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r3_ref)
OQS_SIG *OQS_SIG_mqom2_cat1_gf16_short_r3_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_mqom2_cat1_gf16_short_r3_avx2 "MQOM2-Cat1-GF16-Short-R3-avx2"
#define OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_length_public_key 60
#define OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_length_secret_key 88
#define OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_length_signature 3060

#if defined(OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r3_avx2)
OQS_SIG *OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_mqom2_cat1_gf16_short_r5_ref "MQOM2-Cat1-GF16-Short-R5-ref"
#define OQS_SIG_mqom2_cat1_gf16_short_r5_ref_length_public_key 60
#define OQS_SIG_mqom2_cat1_gf16_short_r5_ref_length_secret_key 88
#define OQS_SIG_mqom2_cat1_gf16_short_r5_ref_length_signature 2916

#if defined(OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r5_ref)
OQS_SIG *OQS_SIG_mqom2_cat1_gf16_short_r5_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r5_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r5_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r5_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r5_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r5_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_mqom2_cat1_gf16_short_r5_avx2 "MQOM2-Cat1-GF16-Short-R5-avx2"
#define OQS_SIG_mqom2_cat1_gf16_short_r5_avx2_length_public_key 60
#define OQS_SIG_mqom2_cat1_gf16_short_r5_avx2_length_secret_key 88
#define OQS_SIG_mqom2_cat1_gf16_short_r5_avx2_length_signature 2916

#if defined(OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r5_avx2)
OQS_SIG *OQS_SIG_mqom2_cat1_gf16_short_r5_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r5_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r5_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r5_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r5_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat1_gf16_short_r5_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_mqom2_cat3_gf16_short_r3_ref "MQOM2-Cat3-GF16-Short-R3-ref"
#define OQS_SIG_mqom2_cat3_gf16_short_r3_ref_length_public_key 90
#define OQS_SIG_mqom2_cat3_gf16_short_r3_ref_length_secret_key 132
#define OQS_SIG_mqom2_cat3_gf16_short_r3_ref_length_signature 6820

#if defined(OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r3_ref)
OQS_SIG *OQS_SIG_mqom2_cat3_gf16_short_r3_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r3_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r3_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r3_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r3_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r3_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_mqom2_cat3_gf16_short_r3_avx2 "MQOM2-Cat3-GF16-Short-R3-avx2"
#define OQS_SIG_mqom2_cat3_gf16_short_r3_avx2_length_public_key 90
#define OQS_SIG_mqom2_cat3_gf16_short_r3_avx2_length_secret_key 132
#define OQS_SIG_mqom2_cat3_gf16_short_r3_avx2_length_signature 6820

#if defined(OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r3_avx2)
OQS_SIG *OQS_SIG_mqom2_cat3_gf16_short_r3_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r3_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r3_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r3_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r3_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r3_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_mqom2_cat3_gf16_short_r5_ref "MQOM2-Cat3-GF16-Short-R5-ref"
#define OQS_SIG_mqom2_cat3_gf16_short_r5_ref_length_public_key 90
#define OQS_SIG_mqom2_cat3_gf16_short_r5_ref_length_secret_key 132
#define OQS_SIG_mqom2_cat3_gf16_short_r5_ref_length_signature 6496

#if defined(OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r5_ref)
OQS_SIG *OQS_SIG_mqom2_cat3_gf16_short_r5_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r5_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r5_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r5_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r5_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r5_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_mqom2_cat3_gf16_short_r5_avx2 "MQOM2-Cat3-GF16-Short-R5-avx2"
#define OQS_SIG_mqom2_cat3_gf16_short_r5_avx2_length_public_key 90
#define OQS_SIG_mqom2_cat3_gf16_short_r5_avx2_length_secret_key 132
#define OQS_SIG_mqom2_cat3_gf16_short_r5_avx2_length_signature 6496

#if defined(OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r5_avx2)
OQS_SIG *OQS_SIG_mqom2_cat3_gf16_short_r5_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r5_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r5_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r5_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r5_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat3_gf16_short_r5_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_mqom2_cat5_gf16_short_r3_ref "MQOM2-Cat5-GF16-Short-R3-ref"
#define OQS_SIG_mqom2_cat5_gf16_short_r3_ref_length_public_key 122
#define OQS_SIG_mqom2_cat5_gf16_short_r3_ref_length_secret_key 180
#define OQS_SIG_mqom2_cat5_gf16_short_r3_ref_length_signature 12664

#if defined(OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r3_ref)
OQS_SIG *OQS_SIG_mqom2_cat5_gf16_short_r3_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r3_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r3_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r3_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r3_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r3_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_mqom2_cat5_gf16_short_r3_avx2 "MQOM2-Cat5-GF16-Short-R3-avx2"
#define OQS_SIG_mqom2_cat5_gf16_short_r3_avx2_length_public_key 122
#define OQS_SIG_mqom2_cat5_gf16_short_r3_avx2_length_secret_key 180
#define OQS_SIG_mqom2_cat5_gf16_short_r3_avx2_length_signature 12664

#if defined(OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r3_avx2)
OQS_SIG *OQS_SIG_mqom2_cat5_gf16_short_r3_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r3_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r3_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r3_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r3_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r3_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_mqom2_cat5_gf16_short_r5_ref "MQOM2-Cat5-GF16-Short-R5-ref"
#define OQS_SIG_mqom2_cat5_gf16_short_r5_ref_length_public_key 122
#define OQS_SIG_mqom2_cat5_gf16_short_r5_ref_length_secret_key 180
#define OQS_SIG_mqom2_cat5_gf16_short_r5_ref_length_signature 12014

#if defined(OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r5_ref)
OQS_SIG *OQS_SIG_mqom2_cat5_gf16_short_r5_ref_new(void);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r5_ref_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r5_ref_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r5_ref_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r5_ref_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r5_ref_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#define OQS_SIG_alg_mqom2_cat5_gf16_short_r5_avx2 "MQOM2-Cat5-GF16-Short-R5-avx2"
#define OQS_SIG_mqom2_cat5_gf16_short_r5_avx2_length_public_key 122
#define OQS_SIG_mqom2_cat5_gf16_short_r5_avx2_length_secret_key 180
#define OQS_SIG_mqom2_cat5_gf16_short_r5_avx2_length_signature 12014

#if defined(OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r5_avx2)
OQS_SIG *OQS_SIG_mqom2_cat5_gf16_short_r5_avx2_new(void);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r5_avx2_keypair(uint8_t *public_key, uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r5_avx2_sign(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r5_avx2_verify(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r5_avx2_sign_with_ctx_str(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);
OQS_API OQS_STATUS OQS_SIG_mqom2_cat5_gf16_short_r5_avx2_verify_with_ctx_str(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);
#endif

#ifdef __cplusplus
}
#endif

#endif /* OQS_SIG_MQOM_H */
