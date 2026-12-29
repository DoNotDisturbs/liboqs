// SPDX-License-Identifier: MIT
//
// liboqs integration of the FAEST Round-3 reference implementation.
// This header is force-included (-include faest_oqs_config.h) into every FAEST
// translation unit built inside liboqs. It
//  1. re-enables the x86 AES code paths (AES-NI, SSE2 or AVX2 encoded, selected at run time
//     through OQS_CPU_has_extension) that compat.h only auto-detects when *not*
//     building with -DOQS, so liboqs uses the AES code of the NIST package;
//     on other architectures (e.g. ARM64), where those paths do not exist, it enables
//     the package's own optional OpenSSL backend for the PRG's AES (HAVE_OPENSSL in
//     aes.c/aes.h), so OpenSSL's hardware AES (e.g. ARMv8 Crypto Extensions) is used
//     instead of the constant-time software AES. Output is identical (KAT-verified);
//  2. prefixes every global FAEST symbol that does not already start with "faest_"
//     so that the library only exports namespaced symbols.

#ifndef FAEST_OQS_CONFIG_H
#define FAEST_OQS_CONFIG_H

/* OQS_MEM_* (the package's malloc/calloc/free calls are mapped to them by the integration patch) */
#include <oqs/common.h>

#if defined(__x86_64__) || defined(__i386__) || defined(_M_IX86) || defined(_M_AMD64)
#if __has_include(<wmmintrin.h>)
#define HAVE_AESNI
#endif
#if __has_include(<emmintrin.h>)
#define HAVE_SSE2
#endif
#if __has_include(<immintrin.h>)
#define HAVE_AVX2
#endif
#if (defined(__GNUC__) && !defined(__clang__) && __GNUC__ >= 9) || (defined(__clang__) && __clang_major__ >= 8)
#define HAVE_MM_LOADU_SI64
#endif
#elif defined(OQS_USE_OPENSSL) && defined(OQS_USE_AES_OPENSSL) && !defined(OQS_DLOPEN_OPENSSL)
/* Non-x86: use the package's OpenSSL AES backend whenever liboqs itself uses
 * OpenSSL for AES. Not with OQS_DLOPEN_OPENSSL, where libcrypto is not linked. */
#define HAVE_OPENSSL
#endif

/* x86: the `ref` implementation runs the package's plain C code, with only the AES
 * accelerated (Keccak comes from liboqs). This leaves out the GCC vector types in fields.c and the SSE2/AVX2 versions of
 * the XOR and matrix-transpose helpers in utils.c.
 * They are the authors' optimizations of the algorithm itself, for which there is the
 * `avx2` implementation. Without AVX2 the 32-byte vector types are also far slower than
 * the plain C (FAEST-256f signing: 7 to 12 times with GCC 15). Output is identical (KAT-verified). */
#if defined(__x86_64__) || defined(__i386__) || defined(_M_IX86) || defined(_M_AMD64)
#define FAEST_OQS_PLAIN_C
#endif

/* namespacing (generated from the global symbols of the FAEST objects) */
#define H0_final faest_oqs_H0_final
#define H0_init faest_oqs_H0_init
#define H0_update faest_oqs_H0_update
#define H1_final faest_oqs_H1_final
#define H1_init faest_oqs_H1_init
#define H1_update faest_oqs_H1_update
#define H2_0_final faest_oqs_H2_0_final
#define H2_1_final faest_oqs_H2_1_final
#define H2_2_final faest_oqs_H2_2_final
#define H2_3_final faest_oqs_H2_3_final
#define H2_copy faest_oqs_H2_copy
#define H2_init faest_oqs_H2_init
#define H2_update faest_oqs_H2_update
#define H2_update_u32_le faest_oqs_H2_update_u32_le
#define H3_final faest_oqs_H3_final
#define H3_init faest_oqs_H3_init
#define H3_update faest_oqs_H3_update
#define H4 faest_oqs_H4
#define H5 faest_oqs_H5
#define aes128_init_round_keys faest_oqs_aes128_init_round_keys
#define aes192_init_round_keys faest_oqs_aes192_init_round_keys
#define aes256_init_round_keys faest_oqs_aes256_init_round_keys
#define aes_128_prover faest_oqs_aes_128_prover
#define aes_128_verifier faest_oqs_aes_128_verifier
#define aes_192_prover faest_oqs_aes_192_prover
#define aes_192_verifier faest_oqs_aes_192_verifier
#define aes_256_prover faest_oqs_aes_256_prover
#define aes_256_verifier faest_oqs_aes_256_verifier
#define aes_extend_witness_7 faest_oqs_aes_extend_witness_7
#define alloc_pointer_array faest_oqs_alloc_pointer_array
#define bavc_clear faest_oqs_bavc_clear
#define bavc_commit faest_oqs_bavc_commit
#define bavc_open faest_oqs_bavc_open
#define bavc_reconstruct faest_oqs_bavc_reconstruct
#define bf128_byte_combine faest_oqs_bf128_byte_combine
#define bf128_byte_combine_bits faest_oqs_bf128_byte_combine_bits
#define bf128_byte_combine_sq faest_oqs_bf128_byte_combine_sq
#define bf128_mul faest_oqs_bf128_mul
#define bf128_mul_bit faest_oqs_bf128_mul_bit
#define bf192_mul_bit faest_oqs_bf192_mul_bit
#define bf256_mul_bit faest_oqs_bf256_mul_bit
#define bf128_mul_64_inplace faest_oqs_bf128_mul_64_inplace
#define bf128_mul_inplace faest_oqs_bf128_mul_inplace
#define bf128_sq_bit faest_oqs_bf128_sq_bit
#define bf128_sq_bit_inplace faest_oqs_bf128_sq_bit_inplace
#define bf128_square faest_oqs_bf128_square
#define bf128_sum_poly_bits faest_oqs_bf128_sum_poly_bits
#define bf192_byte_combine faest_oqs_bf192_byte_combine
#define bf192_byte_combine_bits faest_oqs_bf192_byte_combine_bits
#define bf192_byte_combine_sq faest_oqs_bf192_byte_combine_sq
#define bf192_mul faest_oqs_bf192_mul
#define bf192_mul_64_inplace faest_oqs_bf192_mul_64_inplace
#define bf192_mul_inplace faest_oqs_bf192_mul_inplace
#define bf192_sq_bit faest_oqs_bf192_sq_bit
#define bf192_sq_bit_inplace faest_oqs_bf192_sq_bit_inplace
#define bf192_square faest_oqs_bf192_square
#define bf192_sum_poly_bits faest_oqs_bf192_sum_poly_bits
#define bf256_byte_combine faest_oqs_bf256_byte_combine
#define bf256_byte_combine_bits faest_oqs_bf256_byte_combine_bits
#define bf256_byte_combine_sq faest_oqs_bf256_byte_combine_sq
#define bf256_mul faest_oqs_bf256_mul
#define bf256_mul_64_inplace faest_oqs_bf256_mul_64_inplace
#define bf256_mul_inplace faest_oqs_bf256_mul_inplace
#define bf256_sq_bit faest_oqs_bf256_sq_bit
#define bf256_sq_bit_inplace faest_oqs_bf256_sq_bit_inplace
#define bf256_square faest_oqs_bf256_square
#define bf256_sum_poly_bits faest_oqs_bf256_sum_poly_bits
#define bf2_matrix_mul_tbl faest_oqs_bf2_matrix_mul_tbl
#define bf2_poly_mul faest_oqs_bf2_poly_mul
#define bf2_poly_reduce faest_oqs_bf2_poly_reduce
#define bf384_mul_128_inplace faest_oqs_bf384_mul_128_inplace
#define bf576_mul_192_inplace faest_oqs_bf576_mul_192_inplace
#define bf768_mul_256_inplace faest_oqs_bf768_mul_256_inplace
#define bf8_inv faest_oqs_bf8_inv
#define bf8_mul faest_oqs_bf8_mul
#define bf8_square faest_oqs_bf8_square
#define decode_all_chall_3 faest_oqs_decode_all_chall_3
#define expand_key faest_oqs_expand_key
#define extract_bit_slice faest_oqs_extract_bit_slice
#define free_pointer_array faest_oqs_free_pointer_array
#define generic_aes_ecb_encrypt faest_oqs_generic_aes_ecb_encrypt
#define generic_aes_ecb_free faest_oqs_generic_aes_ecb_free
#define generic_aes_ecb_new faest_oqs_generic_aes_ecb_new
#define leaf_hash_128 faest_oqs_leaf_hash_128
#define leaf_hash_192 faest_oqs_leaf_hash_192
#define leaf_hash_256 faest_oqs_leaf_hash_256
#define masked_xor_u8_array faest_oqs_masked_xor_u8_array
#define owf_128 faest_oqs_owf_128
#define owf_192 faest_oqs_owf_192
#define owf_256 faest_oqs_owf_256
#define owf_em_128 faest_oqs_owf_em_128
#define owf_em_192 faest_oqs_owf_em_192
#define owf_em_256 faest_oqs_owf_em_256
#define prg faest_oqs_prg
#define prg_2_lambda faest_oqs_prg_2_lambda
#define prg_4_lambda faest_oqs_prg_4_lambda
#define rand_bytes faest_oqs_rand_bytes
#define rijndael192_encrypt_block faest_oqs_rijndael192_encrypt_block
#define rijndael192_init_round_keys faest_oqs_rijndael192_init_round_keys
#define rijndael256_encrypt_block faest_oqs_rijndael256_encrypt_block
#define rijndael256_init_round_keys faest_oqs_rijndael256_init_round_keys
#define transpose_matrix faest_oqs_transpose_matrix
#define vole_commit faest_oqs_vole_commit
#define vole_hash faest_oqs_vole_hash
#define vole_hash_128 faest_oqs_vole_hash_128
#define vole_hash_192 faest_oqs_vole_hash_192
#define vole_hash_256 faest_oqs_vole_hash_256
#define vole_reconstruct faest_oqs_vole_reconstruct
#define xor_u8_array faest_oqs_xor_u8_array
#define xor_u8_array_inplace faest_oqs_xor_u8_array_inplace
#define zk_hash_128_7_finalize faest_oqs_zk_hash_128_7_finalize
#define zk_hash_128_7_init faest_oqs_zk_hash_128_7_init
#define zk_hash_128_7_raise_and_update faest_oqs_zk_hash_128_7_raise_and_update
#define zk_hash_128_7_update faest_oqs_zk_hash_128_7_update
#define zk_hash_128_finalize faest_oqs_zk_hash_128_finalize
#define zk_hash_128_init faest_oqs_zk_hash_128_init
#define zk_hash_128_update faest_oqs_zk_hash_128_update
#define zk_hash_192_7_finalize faest_oqs_zk_hash_192_7_finalize
#define zk_hash_192_7_init faest_oqs_zk_hash_192_7_init
#define zk_hash_192_7_raise_and_update faest_oqs_zk_hash_192_7_raise_and_update
#define zk_hash_192_7_update faest_oqs_zk_hash_192_7_update
#define zk_hash_192_finalize faest_oqs_zk_hash_192_finalize
#define zk_hash_192_init faest_oqs_zk_hash_192_init
#define zk_hash_192_update faest_oqs_zk_hash_192_update
#define zk_hash_256_7_finalize faest_oqs_zk_hash_256_7_finalize
#define zk_hash_256_7_init faest_oqs_zk_hash_256_7_init
#define zk_hash_256_7_raise_and_update faest_oqs_zk_hash_256_7_raise_and_update
#define zk_hash_256_7_update faest_oqs_zk_hash_256_7_update
#define zk_hash_256_finalize faest_oqs_zk_hash_256_finalize
#define zk_hash_256_init faest_oqs_zk_hash_256_init
#define zk_hash_256_update faest_oqs_zk_hash_256_update

#endif
