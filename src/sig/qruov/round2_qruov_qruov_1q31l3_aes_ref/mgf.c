#include <string.h>
#include "qruov.h"

MGF_CTX_s * MGF_init (const uint8_t * seed, const size_t n0, MGF_CTX ctx) {
  ctx->counter    = 0 ;
  ctx->pool_bytes = 0 ;

  ctx->mdctx = EVP_MD_CTX_new() ;
  EVP_DigestInit_ex(ctx->mdctx, QRUOV_MGF_CORE(), NULL);
  EVP_DigestUpdate(ctx->mdctx, seed, n0) ;
  return ctx ;
}

MGF_CTX_s * MGF_update (const uint8_t * seed, const size_t n0, MGF_CTX ctx) {
  EVP_DigestUpdate(ctx->mdctx, seed, n0) ;
  return ctx ;
}

#ifdef QRUOV_HASH_LEGACY

#define HASH_LEN (QRUOV_SEED_LEN<<1)

static inline uint32_t MGF_htonl(uint32_t x) {
  uint8_t y[4] ;
  y[0] = (x>>24) & 0xFF ;
  y[1] = (x>>16) & 0xFF ;
  y[2] = (x>> 8) & 0xFF ;
  y[3] =  x      & 0xFF ;
  return * (uint32_t *) y ;
} ;

static void MGF_hash (MGF_CTX ctx) {
  uint32_t counter = MGF_htonl(ctx->counter) ;
  EVP_MD_CTX * mdctx  = EVP_MD_CTX_new() ;
  EVP_MD_CTX_copy_ex(mdctx, ctx->mdctx) ;
  EVP_DigestUpdate(mdctx, &counter, 4) ;
  EVP_DigestFinal_ex(mdctx, ctx->pool, NULL) ;
  EVP_MD_CTX_free(mdctx) ;
  ctx->pool_bytes = HASH_LEN ;
  ctx->counter++ ;
  return ;
}

uint8_t * MGF_yield (MGF_CTX ctx, uint8_t * dest, const size_t n1) {
  for(size_t i=0; i<n1; i++){
    if(ctx->pool_bytes == 0) MGF_hash (ctx) ;
    dest[i] = ctx->pool[ HASH_LEN - ctx->pool_bytes ] ;
    ctx->pool_bytes -- ;
  }
  return dest ;
}

void MGF_final (MGF_CTX ctx) {
  EVP_MD_CTX_free(ctx->mdctx) ;
  OPENSSL_cleanse(ctx->pool, HASH_LEN) ;
  return ;
}

#else

/* liboqs: the original code reaches into OpenSSL-internal KECCAK1600_CTX state
   (EVP_DigestFinalXOF_BEGIN/SQUEEZE/END) to read the SHAKE output stream block by
   block; the same sequential SHAKE output stream is produced here through
   EVP_DigestSqueeze() of qruov_oqs_evp.h (liboqs incremental SHAKE). */
uint8_t * MGF_yield (MGF_CTX ctx, uint8_t * dest, const size_t n1) {
  for(size_t i=0; i<n1; i++){
    if(ctx->pool_bytes == 0){
      EVP_DigestSqueeze(ctx->mdctx, ctx->pool, QRUOV_SHAKE_BSZ) ;
      ctx->pool_bytes = QRUOV_SHAKE_BSZ ;
    }
    dest[i] = ctx->pool[ QRUOV_SHAKE_BSZ - ctx->pool_bytes ] ;
    ctx->pool_bytes -- ;
  }
  return dest ;
}

void MGF_final (MGF_CTX ctx) {
  EVP_MD_CTX_free(ctx->mdctx);
  OPENSSL_cleanse(ctx->pool, QRUOV_SHAKE_BSZ+1);
  return ;
}

#endif

void MGF_CTX_copy (MGF_CTX src, MGF_CTX dst) {
  memcpy(dst, src, sizeof(MGF_CTX)) ;
  dst->mdctx = EVP_MD_CTX_new() ;
  EVP_MD_CTX_copy_ex(dst->mdctx, src->mdctx) ;
  return ;
}
