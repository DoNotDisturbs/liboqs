// SPDX-License-Identifier: MIT
//
// liboqs integration of the FAEST Round-2 reference implementation.
// This header is force-included (-include faest_oqs_config.h) into every FAEST
// translation unit built inside liboqs. It
//  1. makes OQS_MEM_* available (the package's malloc/calloc/free calls are mapped
//     to them by the integration patch; with -DOQS the package itself maps its
//     aligned-allocation helpers to OQS_MEM_aligned_*);
//  1b. on non-x86 targets (e.g. ARM64), where the authors' AVX2/AES-NI implementation
//     cannot run, enables the package's own optional OpenSSL backend for AES
//     (HAVE_OPENSSL in aes.c and owf.c: the PRG and the one-way function), so
//     OpenSSL's hardware AES (e.g. ARMv8 Crypto Extensions) replaces the
//     constant-time software AES. Output is identical (KAT-verified);
//  1c. on x86 targets compiled with AES-NI (__AES__), selects the authors' Round-3 AES-NI
//     code for the PRG and the one-way function (faest_oqs_aesni.h). Output is identical (KAT-verified); and
//  2. prefixes every global FAEST symbol that does not already start with "faest_"
//     so that the library only exports namespaced symbols.

#ifndef FAEST_OQS_CONFIG_H
#define FAEST_OQS_CONFIG_H

#include <oqs/common.h>

/* Non-x86: use the package's OpenSSL AES backend whenever liboqs itself uses
 * OpenSSL for AES. Not with OQS_DLOPEN_OPENSSL, where libcrypto is not linked.
 * x86 builds use FAEST_OQS_AESNI below instead. */
#if !(defined(__x86_64__) || defined(__i386__) || defined(_M_IX86) || defined(_M_AMD64)) && \
    defined(OQS_USE_OPENSSL) && defined(OQS_USE_AES_OPENSSL) && !defined(OQS_DLOPEN_OPENSSL)
#define HAVE_OPENSSL
#endif

/* x86 with AES-NI enabled at compile time: hardware AES for the PRG and the one-way function. */
#if (defined(__x86_64__) || defined(__i386__)) && defined(__AES__)
#define FAEST_OQS_AESNI
#endif

/* x86: the `ref` implementation runs the package's plain C code, with only the AES
 * accelerated (Keccak comes from liboqs). This leaves out the GCC vector types in fields.c.
 * They are the authors' optimizations of the algorithm itself, for which there is the
 * `avx2` implementation. Without AVX2 the 32-byte vector types are also far slower than
 * the plain C (FAEST-256f signing: 7 to 12 times with GCC 15). Output is identical (KAT-verified). */
#if defined(__x86_64__) || defined(__i386__) || defined(_M_IX86) || defined(_M_AMD64)
#define FAEST_OQS_PLAIN_C
#endif

/* namespacing (generated from the global symbols of the FAEST objects) */
#define H0_clear faest_oqs_H0_clear
#define H0_final faest_oqs_H0_final
#define H0_final_for_squeeze faest_oqs_H0_final_for_squeeze
#define H0_init faest_oqs_H0_init
#define H0_squeeze faest_oqs_H0_squeeze
#define H0_update faest_oqs_H0_update
#define H0_x4_final faest_oqs_H0_x4_final
#define H0_x4_init faest_oqs_H0_x4_init
#define H0_x4_update faest_oqs_H0_x4_update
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
#define H3_final faest_oqs_H3_final
#define H3_init faest_oqs_H3_init
#define H3_update faest_oqs_H3_update
#define H4_final faest_oqs_H4_final
#define H4_init faest_oqs_H4_init
#define H4_update faest_oqs_H4_update
#define aes128_encrypt_block faest_oqs_aes128_encrypt_block
#define aes128_init_round_keys faest_oqs_aes128_init_round_keys
#define aes192_encrypt_block faest_oqs_aes192_encrypt_block
#define aes192_init_round_keys faest_oqs_aes192_init_round_keys
#define aes256_encrypt_block faest_oqs_aes256_encrypt_block
#define aes256_init_round_keys faest_oqs_aes256_init_round_keys
#define aes_128_inv_norm_constraints_prover faest_oqs_aes_128_inv_norm_constraints_prover
#define aes_128_inv_norm_constraints_verifier faest_oqs_aes_128_inv_norm_constraints_verifier
#define aes_128_state_to_bytes_prover faest_oqs_aes_128_state_to_bytes_prover
#define aes_128_state_to_bytes_verifier faest_oqs_aes_128_state_to_bytes_verifier
#define aes_192_inv_norm_constraints_prover faest_oqs_aes_192_inv_norm_constraints_prover
#define aes_192_inv_norm_constraints_verifier faest_oqs_aes_192_inv_norm_constraints_verifier
#define aes_192_state_to_bytes_prover faest_oqs_aes_192_state_to_bytes_prover
#define aes_192_state_to_bytes_verifier faest_oqs_aes_192_state_to_bytes_verifier
#define aes_256_inv_norm_constraints_prover faest_oqs_aes_256_inv_norm_constraints_prover
#define aes_256_inv_norm_constraints_verifier faest_oqs_aes_256_inv_norm_constraints_verifier
#define aes_256_state_to_bytes_prover faest_oqs_aes_256_state_to_bytes_prover
#define aes_256_state_to_bytes_verifier faest_oqs_aes_256_state_to_bytes_verifier
#define aes_extend_witness faest_oqs_aes_extend_witness
#define aes_prove faest_oqs_aes_prove
#define aes_verify faest_oqs_aes_verify
#define bavc_clear faest_oqs_bavc_clear
#define bavc_commit faest_oqs_bavc_commit
#define bavc_open faest_oqs_bavc_open
#define bavc_reconstruct faest_oqs_bavc_reconstruct
#define bf128_byte_combine faest_oqs_bf128_byte_combine
#define bf128_byte_combine_bits faest_oqs_bf128_byte_combine_bits
#define bf128_byte_combine_bits_sq faest_oqs_bf128_byte_combine_bits_sq
#define bf128_byte_combine_sq faest_oqs_bf128_byte_combine_sq
#define bf128_get_alpha faest_oqs_bf128_get_alpha
#define bf128_mul faest_oqs_bf128_mul
#define bf128_mul_bit faest_oqs_bf128_mul_bit
#define bf192_mul_bit faest_oqs_bf192_mul_bit
#define bf256_mul_bit faest_oqs_bf256_mul_bit
#define bf128_mul_64 faest_oqs_bf128_mul_64
#define bf128_rand faest_oqs_bf128_rand
#define bf128_sq_bit faest_oqs_bf128_sq_bit
#define bf128_sum_poly faest_oqs_bf128_sum_poly
#define bf192_byte_combine faest_oqs_bf192_byte_combine
#define bf192_byte_combine_bits faest_oqs_bf192_byte_combine_bits
#define bf192_byte_combine_bits_sq faest_oqs_bf192_byte_combine_bits_sq
#define bf192_byte_combine_sq faest_oqs_bf192_byte_combine_sq
#define bf192_get_alpha faest_oqs_bf192_get_alpha
#define bf192_mul faest_oqs_bf192_mul
#define bf192_mul_64 faest_oqs_bf192_mul_64
#define bf192_rand faest_oqs_bf192_rand
#define bf192_sq_bit faest_oqs_bf192_sq_bit
#define bf192_sum_poly faest_oqs_bf192_sum_poly
#define bf256_byte_combine faest_oqs_bf256_byte_combine
#define bf256_byte_combine_bits faest_oqs_bf256_byte_combine_bits
#define bf256_byte_combine_bits_sq faest_oqs_bf256_byte_combine_bits_sq
#define bf256_byte_combine_sq faest_oqs_bf256_byte_combine_sq
#define bf256_get_alpha faest_oqs_bf256_get_alpha
#define bf256_mul faest_oqs_bf256_mul
#define bf256_mul_64 faest_oqs_bf256_mul_64
#define bf256_rand faest_oqs_bf256_rand
#define bf256_sq_bit faest_oqs_bf256_sq_bit
#define bf256_sum_poly faest_oqs_bf256_sum_poly
#define bf384_mul_128 faest_oqs_bf384_mul_128
#define bf576_mul_192 faest_oqs_bf576_mul_192
#define bf64_mul faest_oqs_bf64_mul
#define bf64_rand faest_oqs_bf64_rand
#define bf768_mul_256 faest_oqs_bf768_mul_256
#define bf8_byte_combine_bits faest_oqs_bf8_byte_combine_bits
#define bf8_inv faest_oqs_bf8_inv
#define bf8_mul faest_oqs_bf8_mul
#define bf8_rand faest_oqs_bf8_rand
#define bf8_square faest_oqs_bf8_square
#define bits_sq faest_oqs_bits_sq
#define decode_all_chall_3 faest_oqs_decode_all_chall_3
#define decode_chall_3 faest_oqs_decode_chall_3
#define expand_key faest_oqs_expand_key
#define leaf_hash faest_oqs_leaf_hash
#define leaf_hash_128 faest_oqs_leaf_hash_128
#define leaf_hash_192 faest_oqs_leaf_hash_192
#define leaf_hash_256 faest_oqs_leaf_hash_256
#define owf_128 faest_oqs_owf_128
#define owf_192 faest_oqs_owf_192
#define owf_256 faest_oqs_owf_256
#define owf_em_128 faest_oqs_owf_em_128
#define owf_em_192 faest_oqs_owf_em_192
#define owf_em_256 faest_oqs_owf_em_256
#define prg faest_oqs_prg
#define rand_bytes faest_oqs_rand_bytes
#define rijndael192_encrypt_block faest_oqs_rijndael192_encrypt_block
#define rijndael192_init_round_keys faest_oqs_rijndael192_init_round_keys
#define rijndael256_encrypt_block faest_oqs_rijndael256_encrypt_block
#define rijndael256_init_round_keys faest_oqs_rijndael256_init_round_keys
#define vole_commit faest_oqs_vole_commit
#define vole_hash faest_oqs_vole_hash
#define vole_hash_128 faest_oqs_vole_hash_128
#define vole_hash_192 faest_oqs_vole_hash_192
#define vole_hash_256 faest_oqs_vole_hash_256
#define vole_reconstruct faest_oqs_vole_reconstruct
#define zk_hash_128_finalize faest_oqs_zk_hash_128_finalize
#define zk_hash_128_init faest_oqs_zk_hash_128_init
#define zk_hash_128_update faest_oqs_zk_hash_128_update
#define zk_hash_192_finalize faest_oqs_zk_hash_192_finalize
#define zk_hash_192_init faest_oqs_zk_hash_192_init
#define zk_hash_192_update faest_oqs_zk_hash_192_update
#define zk_hash_256_finalize faest_oqs_zk_hash_256_finalize
#define zk_hash_256_init faest_oqs_zk_hash_256_init
#define zk_hash_256_update faest_oqs_zk_hash_256_update

#endif /* FAEST_OQS_CONFIG_H */
