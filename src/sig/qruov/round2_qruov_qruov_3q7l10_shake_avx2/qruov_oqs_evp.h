// SPDX-License-Identifier: MIT
//
// liboqs integration of the QR-UOV Round-2 implementations: replacement for the
// subset of the OpenSSL EVP API that the QR-UOV sources use (the integration patch
// replaces their #include <openssl/...> lines with this header).
//
//  * AES-128/192/256-CTR (EVP_aes_{128,192,256}_ctr) with OpenSSL's streaming
//    semantics: 128-bit big-endian counter, unused key-stream bytes of the last
//    block are kept for the next EVP_EncryptUpdate() call, re-initialising the IV
//    restarts the stream.  When the compiler targets AES-NI (__AES__) all three are
//    inline AES-NI counter mode with 8 interleaved blocks.  Otherwise AES-128/256 use
//    liboqs' AES (OQS_AES*_ECB_*) and AES-192 (not provided by liboqs) the bitsliced
//    constant-time core that liboqs has for AES-128/256.
//  * SHAKE128/256 (EVP_shake128/EVP_shake256) on top of liboqs' incremental SHAKE,
//    including EVP_DigestSqueeze()-style sequential squeezing, which is what the
//    package's MGF obtains through OpenSSL internals.
//
// All functions are namespaced per parameter set / implementation through
// QRUOV_OQS_NS (see qruov_oqs_config.h).

#ifndef QRUOV_OQS_EVP_H
#define QRUOV_OQS_EVP_H

#include <stddef.h>
#include <stdint.h>

#include <oqs/common.h>
#include <oqs/sha3.h>

#if !defined(QRUOV_OQS_NS)
#error "QRUOV_OQS_NS must be defined (qruov_oqs_config.h is force-included)"
#endif

/* Use the AES-NI instructions when the compiler targets a CPU that has them. */
#if defined(__AES__) && defined(__x86_64__)
#define QRUOV_OQS_AES_NI
#define QRUOV_OQS_SK_WORDS (2 * 15) /* up to 15 round keys */
#else
#define QRUOV_OQS_SK_WORDS (8 * 13) /* AES-192: 13 bitsliced round keys */
#endif

typedef struct {
	unsigned int key_len; /* 16, 24 or 32 */
} qruov_oqs_cipher;

typedef struct {
	unsigned int rate; /* 168 (SHAKE128) or 136 (SHAKE256) */
} qruov_oqs_md;

typedef struct {
	unsigned int key_len;
	void *schedule;          /* liboqs AES-128/256 key schedule (not used with AES-NI) */
	uint64_t sk[QRUOV_OQS_SK_WORDS]; /* AES-NI round keys, or AES-192 expanded bitsliced */
	uint8_t key[32];
	uint8_t ctr[16];         /* next counter block */
	uint8_t ks[16];          /* key stream of the current block */
	unsigned int num;        /* bytes of ks already used (0: none buffered) */
} qruov_oqs_cipher_ctx;

typedef struct {
	unsigned int rate;
	int initialised;
	int finalised;
	OQS_SHA3_shake128_inc_ctx s128;
	OQS_SHA3_shake256_inc_ctx s256;
} qruov_oqs_md_ctx;

static inline const qruov_oqs_cipher *qruov_oqs_aes_128_ctr(void) {
	static const qruov_oqs_cipher c = {16};
	return &c;
}
static inline const qruov_oqs_cipher *qruov_oqs_aes_192_ctr(void) {
	static const qruov_oqs_cipher c = {24};
	return &c;
}
static inline const qruov_oqs_cipher *qruov_oqs_aes_256_ctr(void) {
	static const qruov_oqs_cipher c = {32};
	return &c;
}
static inline const qruov_oqs_md *qruov_oqs_shake128(void) {
	static const qruov_oqs_md m = {168};
	return &m;
}
static inline const qruov_oqs_md *qruov_oqs_shake256(void) {
	static const qruov_oqs_md m = {136};
	return &m;
}

#define QRUOV_OQS_EVP(f) QRUOV_OQS_NS(evp_##f)

qruov_oqs_cipher_ctx *QRUOV_OQS_EVP(cipher_ctx_new)(void);
void QRUOV_OQS_EVP(cipher_ctx_free)(qruov_oqs_cipher_ctx *ctx);
int QRUOV_OQS_EVP(cipher_ctx_copy)(qruov_oqs_cipher_ctx *out, const qruov_oqs_cipher_ctx *in);
int QRUOV_OQS_EVP(encrypt_init_ex)(qruov_oqs_cipher_ctx *ctx, const qruov_oqs_cipher *cipher, void *impl,
                                   const unsigned char *key, const unsigned char *iv);
int QRUOV_OQS_EVP(encrypt_update)(qruov_oqs_cipher_ctx *ctx, unsigned char *out, int *outl,
                                  const unsigned char *in, int inl);

qruov_oqs_md_ctx *QRUOV_OQS_EVP(md_ctx_new)(void);
void QRUOV_OQS_EVP(md_ctx_free)(qruov_oqs_md_ctx *ctx);
int QRUOV_OQS_EVP(md_ctx_copy)(qruov_oqs_md_ctx *out, const qruov_oqs_md_ctx *in);
int QRUOV_OQS_EVP(digest_init_ex)(qruov_oqs_md_ctx *ctx, const qruov_oqs_md *md, void *impl);
int QRUOV_OQS_EVP(digest_update)(qruov_oqs_md_ctx *ctx, const void *d, size_t cnt);
int QRUOV_OQS_EVP(digest_final_xof)(qruov_oqs_md_ctx *ctx, unsigned char *md, size_t len);
int QRUOV_OQS_EVP(digest_squeeze)(qruov_oqs_md_ctx *ctx, unsigned char *out, size_t outlen);

/* OpenSSL names used by the QR-UOV sources */
#define ENGINE void
#define EVP_CIPHER qruov_oqs_cipher
#define EVP_CIPHER_CTX qruov_oqs_cipher_ctx
#define EVP_MD qruov_oqs_md
#define EVP_MD_CTX qruov_oqs_md_ctx
#define EVP_aes_128_ctr qruov_oqs_aes_128_ctr
#define EVP_aes_192_ctr qruov_oqs_aes_192_ctr
#define EVP_aes_256_ctr qruov_oqs_aes_256_ctr
#define EVP_shake128 qruov_oqs_shake128
#define EVP_shake256 qruov_oqs_shake256
#define EVP_CIPHER_CTX_new QRUOV_OQS_EVP(cipher_ctx_new)
#define EVP_CIPHER_CTX_free QRUOV_OQS_EVP(cipher_ctx_free)
#define EVP_CIPHER_CTX_copy QRUOV_OQS_EVP(cipher_ctx_copy)
#define EVP_EncryptInit_ex QRUOV_OQS_EVP(encrypt_init_ex)
#define EVP_EncryptUpdate QRUOV_OQS_EVP(encrypt_update)
#define EVP_MD_CTX_new QRUOV_OQS_EVP(md_ctx_new)
#define EVP_MD_CTX_free QRUOV_OQS_EVP(md_ctx_free)
#define EVP_MD_CTX_copy QRUOV_OQS_EVP(md_ctx_copy)
#define EVP_MD_CTX_copy_ex QRUOV_OQS_EVP(md_ctx_copy)
#define EVP_DigestInit_ex QRUOV_OQS_EVP(digest_init_ex)
#define EVP_DigestUpdate QRUOV_OQS_EVP(digest_update)
#define EVP_DigestFinalXOF QRUOV_OQS_EVP(digest_final_xof)
#define EVP_DigestSqueeze QRUOV_OQS_EVP(digest_squeeze)
#define OPENSSL_cleanse OQS_MEM_cleanse

#endif /* QRUOV_OQS_EVP_H */
