/**
 * \file sig.h
 * \brief Signature schemes
 *
 * The file `tests/example_sig.c` contains two examples on using the OQS_SIG API.
 *
 * The first example uses the individual scheme's algorithms directly and uses
 * no dynamic memory allocation -- all buffers are allocated on the stack, with
 * sizes indicated using preprocessor macros.  Since algorithms can be disabled at
 * compile-time, the programmer should wrap the code in \#ifdefs.
 *
 * The second example uses an OQS_SIG object to use an algorithm specified at
 * runtime.  Therefore it uses dynamic memory allocation -- all buffers must be
 * malloc'ed by the programmer, with sizes indicated using the corresponding length
 * member of the OQS_SIG object in question.  Since algorithms can be disabled at
 * compile-time, the programmer should check that the OQS_SIG object is not `NULL`.
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef OQS_SIG_H
#define OQS_SIG_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <oqs/oqs.h>

#if defined(__cplusplus)
extern "C" {
#endif

///// OQS_COPY_FROM_UPSTREAM_FRAGMENT_ALG_IDENTIFIER_START
/** Algorithm identifier for https://github.com/pq-crystals/dilithium/commit/d9c885d3f2e11c05529eeeb7d70d808c972b8409 */
#define OQS_SIG_alg_dilithium_2 "https://github.com/pq-crystals/dilithium/commit/d9c885d3f2e11c05529eeeb7d70d808c972b8409"
/** Algorithm identifier for https://github.com/pq-crystals/dilithium/commit/d9c885d3f2e11c05529eeeb7d70d808c972b8409 */
#define OQS_SIG_alg_dilithium_3 "https://github.com/pq-crystals/dilithium/commit/d9c885d3f2e11c05529eeeb7d70d808c972b8409"
/** Algorithm identifier for https://github.com/pq-crystals/dilithium/commit/d9c885d3f2e11c05529eeeb7d70d808c972b8409 */
#define OQS_SIG_alg_dilithium_5 "https://github.com/pq-crystals/dilithium/commit/d9c885d3f2e11c05529eeeb7d70d808c972b8409"
/** Algorithm identifier for FIPS204 */
#define OQS_SIG_alg_ml_dsa_44 "FIPS204"
/** Algorithm identifier for FIPS204 */
#define OQS_SIG_alg_ml_dsa_65 "FIPS204"
/** Algorithm identifier for FIPS204 */
#define OQS_SIG_alg_ml_dsa_87 "FIPS204"
/** Algorithm identifier for 20211101 with PQClean patches */
#define OQS_SIG_alg_falcon_512 "20211101 with PQClean patches"
/** Algorithm identifier for 20211101 with PQClean patches */
#define OQS_SIG_alg_falcon_1024 "20211101 with PQClean patches"
/** Algorithm identifier for 20211101 with PQClean patches */
#define OQS_SIG_alg_falcon_padded_512 "20211101 with PQClean patches"
/** Algorithm identifier for 20211101 with PQClean patches */
#define OQS_SIG_alg_falcon_padded_1024 "20211101 with PQClean patches"
/** Algorithm identifier for https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96 */
#define OQS_SIG_alg_sphincs_sha2_128f_simple "https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96"
/** Algorithm identifier for https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96 */
#define OQS_SIG_alg_sphincs_sha2_128s_simple "https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96"
/** Algorithm identifier for https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96 */
#define OQS_SIG_alg_sphincs_sha2_192f_simple "https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96"
/** Algorithm identifier for https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96 */
#define OQS_SIG_alg_sphincs_sha2_192s_simple "https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96"
/** Algorithm identifier for https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96 */
#define OQS_SIG_alg_sphincs_sha2_256f_simple "https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96"
/** Algorithm identifier for https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96 */
#define OQS_SIG_alg_sphincs_sha2_256s_simple "https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96"
/** Algorithm identifier for https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96 */
#define OQS_SIG_alg_sphincs_shake_128f_simple "https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96"
/** Algorithm identifier for https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96 */
#define OQS_SIG_alg_sphincs_shake_128s_simple "https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96"
/** Algorithm identifier for https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96 */
#define OQS_SIG_alg_sphincs_shake_192f_simple "https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96"
/** Algorithm identifier for https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96 */
#define OQS_SIG_alg_sphincs_shake_192s_simple "https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96"
/** Algorithm identifier for https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96 */
#define OQS_SIG_alg_sphincs_shake_256f_simple "https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96"
/** Algorithm identifier for https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96 */
#define OQS_SIG_alg_sphincs_shake_256s_simple "https://github.com/sphincs/sphincsplus/commit/f38d4fdaff9c5889a086955a027f6bd71d8a4a96"
/** Algorithm identifier for MAYO-1 */
#define OQS_SIG_alg_mayo_1 "MAYO-1"
/** Algorithm identifier for MAYO-2 */
#define OQS_SIG_alg_mayo_2 "MAYO-2"
/** Algorithm identifier for MAYO-3 */
#define OQS_SIG_alg_mayo_3 "MAYO-3"
/** Algorithm identifier for MAYO-5 */
#define OQS_SIG_alg_mayo_5 "MAYO-5"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdp_128_balanced "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdp_128_fast "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdp_128_small "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdp_192_balanced "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdp_192_fast "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdp_192_small "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdp_256_balanced "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdp_256_fast "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdp_256_small "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdpg_128_balanced "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdpg_128_fast "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdpg_128_small "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdpg_192_balanced "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdpg_192_fast "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdpg_192_small "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdpg_256_balanced "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdpg_256_fast "2.0 + PQClean and OQS patches"
/** Algorithm identifier for 2.0 + PQClean and OQS patches */
#define OQS_SIG_alg_cross_rsdpg_256_small "2.0 + PQClean and OQS patches"
/** Algorithm identifier for OV-Is */
#define OQS_SIG_alg_uov_ov_Is "OV-Is"
/** Algorithm identifier for OV-Ip */
#define OQS_SIG_alg_uov_ov_Ip "OV-Ip"
/** Algorithm identifier for OV-III */
#define OQS_SIG_alg_uov_ov_III "OV-III"
/** Algorithm identifier for OV-V */
#define OQS_SIG_alg_uov_ov_V "OV-V"
/** Algorithm identifier for OV-Is-pkc */
#define OQS_SIG_alg_uov_ov_Is_pkc "OV-Is-pkc"
/** Algorithm identifier for OV-Ip-pkc */
#define OQS_SIG_alg_uov_ov_Ip_pkc "OV-Ip-pkc"
/** Algorithm identifier for OV-III-pkc */
#define OQS_SIG_alg_uov_ov_III_pkc "OV-III-pkc"
/** Algorithm identifier for OV-V-pkc */
#define OQS_SIG_alg_uov_ov_V_pkc "OV-V-pkc"
/** Algorithm identifier for OV-Is-pkc-skc */
#define OQS_SIG_alg_uov_ov_Is_pkc_skc "OV-Is-pkc-skc"
/** Algorithm identifier for OV-Ip-pkc-skc */
#define OQS_SIG_alg_uov_ov_Ip_pkc_skc "OV-Ip-pkc-skc"
/** Algorithm identifier for OV-III-pkc-skc */
#define OQS_SIG_alg_uov_ov_III_pkc_skc "OV-III-pkc-skc"
/** Algorithm identifier for OV-V-pkc-skc */
#define OQS_SIG_alg_uov_ov_V_pkc_skc "OV-V-pkc-skc"
/** Algorithm identifier for FAEST-128s */
#define OQS_SIG_alg_faest_128s "FAEST-128s"
/** Algorithm identifier for FAEST-192s */
#define OQS_SIG_alg_faest_192s "FAEST-192s"
/** Algorithm identifier for FAEST-256s */
#define OQS_SIG_alg_faest_256s "FAEST-256s"
/** Algorithm identifier for FAEST-EM-128s */
#define OQS_SIG_alg_faest_em_128s "FAEST-EM-128s"
/** Algorithm identifier for FAEST-EM-192s */
#define OQS_SIG_alg_faest_em_192s "FAEST-EM-192s"
/** Algorithm identifier for FAEST-EM-256s */
#define OQS_SIG_alg_faest_em_256s "FAEST-EM-256s"
/** Algorithm identifier for PERK-AK-1-short */
#define OQS_SIG_alg_perk_ak_1_short "PERK-AK-1-short"
/** Algorithm identifier for PERK-AK-3-short */
#define OQS_SIG_alg_perk_ak_3_short "PERK-AK-3-short"
/** Algorithm identifier for PERK-AK-5-short */
#define OQS_SIG_alg_perk_ak_5_short "PERK-AK-5-short"
/** Algorithm identifier for PERK-AES-AES-1-short */
#define OQS_SIG_alg_perk_aes_aes_1_short "PERK-AES-AES-1-short"
/** Algorithm identifier for PERK-AES-AES-3-short */
#define OQS_SIG_alg_perk_aes_aes_3_short "PERK-AES-AES-3-short"
/** Algorithm identifier for PERK-AES-AES-5-short */
#define OQS_SIG_alg_perk_aes_aes_5_short "PERK-AES-AES-5-short"
/** Algorithm identifier for PERK-KECCAK-KECCAK-1-short */
#define OQS_SIG_alg_perk_keccak_keccak_1_short "PERK-KECCAK-KECCAK-1-short"
/** Algorithm identifier for PERK-KECCAK-KECCAK-3-short */
#define OQS_SIG_alg_perk_keccak_keccak_3_short "PERK-KECCAK-KECCAK-3-short"
/** Algorithm identifier for PERK-KECCAK-KECCAK-5-short */
#define OQS_SIG_alg_perk_keccak_keccak_5_short "PERK-KECCAK-KECCAK-5-short"
/** Algorithm identifier for RYDE-1S */
#define OQS_SIG_alg_ryde_1s "RYDE-1S"
/** Algorithm identifier for RYDE-3S */
#define OQS_SIG_alg_ryde_3s "RYDE-3S"
/** Algorithm identifier for RYDE-5S */
#define OQS_SIG_alg_ryde_5s "RYDE-5S"
/** Algorithm identifier for MIRATH-TCITH-1A-SHORT */
#define OQS_SIG_alg_mirath_tcith_1a_short "MIRATH-TCITH-1A-SHORT"
/** Algorithm identifier for MIRATH-TCITH-1B-SHORT */
#define OQS_SIG_alg_mirath_tcith_1b_short "MIRATH-TCITH-1B-SHORT"
/** Algorithm identifier for MIRATH-TCITH-3A-SHORT */
#define OQS_SIG_alg_mirath_tcith_3a_short "MIRATH-TCITH-3A-SHORT"
/** Algorithm identifier for MIRATH-TCITH-3B-SHORT */
#define OQS_SIG_alg_mirath_tcith_3b_short "MIRATH-TCITH-3B-SHORT"
/** Algorithm identifier for MIRATH-TCITH-5A-SHORT */
#define OQS_SIG_alg_mirath_tcith_5a_short "MIRATH-TCITH-5A-SHORT"
/** Algorithm identifier for MIRATH-TCITH-5B-SHORT */
#define OQS_SIG_alg_mirath_tcith_5b_short "MIRATH-TCITH-5B-SHORT"
/** Algorithm identifier for 1.2 */
#define OQS_SIG_alg_less_252_192 "1.2"
/** Algorithm identifier for 1.2 */
#define OQS_SIG_alg_less_252_68 "1.2"
/** Algorithm identifier for 1.2 */
#define OQS_SIG_alg_less_252_45 "1.2"
/** Algorithm identifier for 1.2 */
#define OQS_SIG_alg_less_400_220 "1.2"
/** Algorithm identifier for 1.2 */
#define OQS_SIG_alg_less_400_102 "1.2"
/** Algorithm identifier for 1.2 */
#define OQS_SIG_alg_less_548_345 "1.2"
/** Algorithm identifier for 1.2 */
#define OQS_SIG_alg_less_548_137 "1.2"
/** Algorithm identifier for Hawk-512-ref */
#define OQS_SIG_alg_hawk_512_ref "Hawk-512-ref"
/** Algorithm identifier for Hawk-512-avx2 */
#define OQS_SIG_alg_hawk_512_avx2 "Hawk-512-avx2"
/** Algorithm identifier for Hawk-1024-ref */
#define OQS_SIG_alg_hawk_1024_ref "Hawk-1024-ref"
/** Algorithm identifier for Hawk-1024-avx2 */
#define OQS_SIG_alg_hawk_1024_avx2 "Hawk-1024-avx2"
/** Algorithm identifier for MAYO-1-ref */
#define OQS_SIG_alg_mayo_1_ref "MAYO-1-ref"
/** Algorithm identifier for MAYO-1-avx2 */
#define OQS_SIG_alg_mayo_1_avx2 "MAYO-1-avx2"
/** Algorithm identifier for MAYO-2-ref */
#define OQS_SIG_alg_mayo_2_ref "MAYO-2-ref"
/** Algorithm identifier for MAYO-2-avx2 */
#define OQS_SIG_alg_mayo_2_avx2 "MAYO-2-avx2"
/** Algorithm identifier for MAYO-3-ref */
#define OQS_SIG_alg_mayo_3_ref "MAYO-3-ref"
/** Algorithm identifier for MAYO-3-avx2 */
#define OQS_SIG_alg_mayo_3_avx2 "MAYO-3-avx2"
/** Algorithm identifier for MAYO-5-ref */
#define OQS_SIG_alg_mayo_5_ref "MAYO-5-ref"
/** Algorithm identifier for MAYO-5-avx2 */
#define OQS_SIG_alg_mayo_5_avx2 "MAYO-5-avx2"
/** Algorithm identifier for MQOM2-Cat1-GF16-Short-R3-ref */
#define OQS_SIG_alg_mqom2_cat1_gf16_short_r3_ref "MQOM2-Cat1-GF16-Short-R3-ref"
/** Algorithm identifier for MQOM2-Cat1-GF16-Short-R3-avx2 */
#define OQS_SIG_alg_mqom2_cat1_gf16_short_r3_avx2 "MQOM2-Cat1-GF16-Short-R3-avx2"
/** Algorithm identifier for MQOM2-Cat1-GF16-Short-R5-ref */
#define OQS_SIG_alg_mqom2_cat1_gf16_short_r5_ref "MQOM2-Cat1-GF16-Short-R5-ref"
/** Algorithm identifier for MQOM2-Cat1-GF16-Short-R5-avx2 */
#define OQS_SIG_alg_mqom2_cat1_gf16_short_r5_avx2 "MQOM2-Cat1-GF16-Short-R5-avx2"
/** Algorithm identifier for MQOM2-Cat3-GF16-Short-R3-ref */
#define OQS_SIG_alg_mqom2_cat3_gf16_short_r3_ref "MQOM2-Cat3-GF16-Short-R3-ref"
/** Algorithm identifier for MQOM2-Cat3-GF16-Short-R3-avx2 */
#define OQS_SIG_alg_mqom2_cat3_gf16_short_r3_avx2 "MQOM2-Cat3-GF16-Short-R3-avx2"
/** Algorithm identifier for MQOM2-Cat3-GF16-Short-R5-ref */
#define OQS_SIG_alg_mqom2_cat3_gf16_short_r5_ref "MQOM2-Cat3-GF16-Short-R5-ref"
/** Algorithm identifier for MQOM2-Cat3-GF16-Short-R5-avx2 */
#define OQS_SIG_alg_mqom2_cat3_gf16_short_r5_avx2 "MQOM2-Cat3-GF16-Short-R5-avx2"
/** Algorithm identifier for MQOM2-Cat5-GF16-Short-R3-ref */
#define OQS_SIG_alg_mqom2_cat5_gf16_short_r3_ref "MQOM2-Cat5-GF16-Short-R3-ref"
/** Algorithm identifier for MQOM2-Cat5-GF16-Short-R3-avx2 */
#define OQS_SIG_alg_mqom2_cat5_gf16_short_r3_avx2 "MQOM2-Cat5-GF16-Short-R3-avx2"
/** Algorithm identifier for MQOM2-Cat5-GF16-Short-R5-ref */
#define OQS_SIG_alg_mqom2_cat5_gf16_short_r5_ref "MQOM2-Cat5-GF16-Short-R5-ref"
/** Algorithm identifier for MQOM2-Cat5-GF16-Short-R5-avx2 */
#define OQS_SIG_alg_mqom2_cat5_gf16_short_r5_avx2 "MQOM2-Cat5-GF16-Short-R5-avx2"
/** Algorithm identifier for qruov1q31L3v165m60_refa */
#define OQS_SIG_alg_qruov1q31L3v165m60_refa "qruov1q31L3v165m60_refa"
/** Algorithm identifier for qruov1q31L3v165m60_avx2a */
#define OQS_SIG_alg_qruov1q31L3v165m60_avx2a "qruov1q31L3v165m60_avx2a"
/** Algorithm identifier for qruov3q31L3v246m87_refa */
#define OQS_SIG_alg_qruov3q31L3v246m87_refa "qruov3q31L3v246m87_refa"
/** Algorithm identifier for qruov3q31L3v246m87_avx2a */
#define OQS_SIG_alg_qruov3q31L3v246m87_avx2a "qruov3q31L3v246m87_avx2a"
/** Algorithm identifier for qruov5q31L3v324m114_refa */
#define OQS_SIG_alg_qruov5q31L3v324m114_refa "qruov5q31L3v324m114_refa"
/** Algorithm identifier for qruov5q31L3v324m114_avx2a */
#define OQS_SIG_alg_qruov5q31L3v324m114_avx2a "qruov5q31L3v324m114_avx2a"
/** Algorithm identifier for sdith_cat1_short_ref */
#define OQS_SIG_alg_sdith_cat1_short_ref "sdith_cat1_short_ref"
/** Algorithm identifier for sdith_cat1_short_avx2 */
#define OQS_SIG_alg_sdith_cat1_short_avx2 "sdith_cat1_short_avx2"
/** Algorithm identifier for sdith_cat3_short_ref */
#define OQS_SIG_alg_sdith_cat3_short_ref "sdith_cat3_short_ref"
/** Algorithm identifier for sdith_cat3_short_avx2 */
#define OQS_SIG_alg_sdith_cat3_short_avx2 "sdith_cat3_short_avx2"
/** Algorithm identifier for sdith_cat5_short_ref */
#define OQS_SIG_alg_sdith_cat5_short_ref "sdith_cat5_short_ref"
/** Algorithm identifier for sdith_cat5_short_avx2 */
#define OQS_SIG_alg_sdith_cat5_short_avx2 "sdith_cat5_short_avx2"
/** Algorithm identifier for SNOVA_24_5_16_4-ref */
#define OQS_SIG_alg_snova_SNOVA_24_5_16_4_ref "SNOVA_24_5_16_4-ref"
/** Algorithm identifier for SNOVA_24_5_16_4-avx2 */
#define OQS_SIG_alg_snova_SNOVA_24_5_16_4_avx2 "SNOVA_24_5_16_4-avx2"
/** Algorithm identifier for SNOVA_24_5_16_4_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_24_5_16_4_AES_ref "SNOVA_24_5_16_4_AES-ref"
/** Algorithm identifier for SNOVA_24_5_16_4_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_24_5_16_4_AES_avx2 "SNOVA_24_5_16_4_AES-avx2"
/** Algorithm identifier for SNOVA_28_4_16_4x5-ref */
#define OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_ref "SNOVA_28_4_16_4x5-ref"
/** Algorithm identifier for SNOVA_28_4_16_4x5-avx2 */
#define OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_avx2 "SNOVA_28_4_16_4x5-avx2"
/** Algorithm identifier for SNOVA_28_4_16_4x5_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_AES_ref "SNOVA_28_4_16_4x5_AES-ref"
/** Algorithm identifier for SNOVA_28_4_16_4x5_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_AES_avx2 "SNOVA_28_4_16_4x5_AES-avx2"
/** Algorithm identifier for SNOVA_28_4_19_4x5-ref */
#define OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_ref "SNOVA_28_4_19_4x5-ref"
/** Algorithm identifier for SNOVA_28_4_19_4x5-avx2 */
#define OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_avx2 "SNOVA_28_4_19_4x5-avx2"
/** Algorithm identifier for SNOVA_28_4_19_4x5_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_AES_ref "SNOVA_28_4_19_4x5_AES-ref"
/** Algorithm identifier for SNOVA_28_4_19_4x5_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_AES_avx2 "SNOVA_28_4_19_4x5_AES-avx2"
/** Algorithm identifier for SNOVA_28_5_19_4-ref */
#define OQS_SIG_alg_snova_SNOVA_28_5_19_4_ref "SNOVA_28_5_19_4-ref"
/** Algorithm identifier for SNOVA_28_5_19_4-avx2 */
#define OQS_SIG_alg_snova_SNOVA_28_5_19_4_avx2 "SNOVA_28_5_19_4-avx2"
/** Algorithm identifier for SNOVA_28_5_19_4_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_28_5_19_4_AES_ref "SNOVA_28_5_19_4_AES-ref"
/** Algorithm identifier for SNOVA_28_5_19_4_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_28_5_19_4_AES_avx2 "SNOVA_28_5_19_4_AES-avx2"
/** Algorithm identifier for SNOVA_48_16_19_2-ref */
#define OQS_SIG_alg_snova_SNOVA_48_16_19_2_ref "SNOVA_48_16_19_2-ref"
/** Algorithm identifier for SNOVA_48_16_19_2-avx2 */
#define OQS_SIG_alg_snova_SNOVA_48_16_19_2_avx2 "SNOVA_48_16_19_2-avx2"
/** Algorithm identifier for SNOVA_48_16_19_2_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_48_16_19_2_AES_ref "SNOVA_48_16_19_2_AES-ref"
/** Algorithm identifier for SNOVA_48_16_19_2_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_48_16_19_2_AES_avx2 "SNOVA_48_16_19_2_AES-avx2"
/** Algorithm identifier for SNOVA_48_17_16_2-ref */
#define OQS_SIG_alg_snova_SNOVA_48_17_16_2_ref "SNOVA_48_17_16_2-ref"
/** Algorithm identifier for SNOVA_48_17_16_2-avx2 */
#define OQS_SIG_alg_snova_SNOVA_48_17_16_2_avx2 "SNOVA_48_17_16_2-avx2"
/** Algorithm identifier for SNOVA_48_17_16_2_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_48_17_16_2_AES_ref "SNOVA_48_17_16_2_AES-ref"
/** Algorithm identifier for SNOVA_48_17_16_2_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_48_17_16_2_AES_avx2 "SNOVA_48_17_16_2_AES-avx2"
/** Algorithm identifier for SNOVA_37_8_16_4-ref */
#define OQS_SIG_alg_snova_SNOVA_37_8_16_4_ref "SNOVA_37_8_16_4-ref"
/** Algorithm identifier for SNOVA_37_8_16_4-avx2 */
#define OQS_SIG_alg_snova_SNOVA_37_8_16_4_avx2 "SNOVA_37_8_16_4-avx2"
/** Algorithm identifier for SNOVA_37_8_16_4_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_37_8_16_4_AES_ref "SNOVA_37_8_16_4_AES-ref"
/** Algorithm identifier for SNOVA_37_8_16_4_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_37_8_16_4_AES_avx2 "SNOVA_37_8_16_4_AES-avx2"
/** Algorithm identifier for SNOVA_38_5_16_4x5-ref */
#define OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_ref "SNOVA_38_5_16_4x5-ref"
/** Algorithm identifier for SNOVA_38_5_16_4x5-avx2 */
#define OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_avx2 "SNOVA_38_5_16_4x5-avx2"
/** Algorithm identifier for SNOVA_38_5_16_4x5_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_AES_ref "SNOVA_38_5_16_4x5_AES-ref"
/** Algorithm identifier for SNOVA_38_5_16_4x5_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_AES_avx2 "SNOVA_38_5_16_4x5_AES-avx2"
/** Algorithm identifier for SNOVA_38_5_19_4x5-ref */
#define OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_ref "SNOVA_38_5_19_4x5-ref"
/** Algorithm identifier for SNOVA_38_5_19_4x5-avx2 */
#define OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_avx2 "SNOVA_38_5_19_4x5-avx2"
/** Algorithm identifier for SNOVA_38_5_19_4x5_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_AES_ref "SNOVA_38_5_19_4x5_AES-ref"
/** Algorithm identifier for SNOVA_38_5_19_4x5_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_AES_avx2 "SNOVA_38_5_19_4x5_AES-avx2"
/** Algorithm identifier for SNOVA_40_7_19_4-ref */
#define OQS_SIG_alg_snova_SNOVA_40_7_19_4_ref "SNOVA_40_7_19_4-ref"
/** Algorithm identifier for SNOVA_40_7_19_4-avx2 */
#define OQS_SIG_alg_snova_SNOVA_40_7_19_4_avx2 "SNOVA_40_7_19_4-avx2"
/** Algorithm identifier for SNOVA_40_7_19_4_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_40_7_19_4_AES_ref "SNOVA_40_7_19_4_AES-ref"
/** Algorithm identifier for SNOVA_40_7_19_4_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_40_7_19_4_AES_avx2 "SNOVA_40_7_19_4_AES-avx2"
/** Algorithm identifier for SNOVA_72_25_16_2-ref */
#define OQS_SIG_alg_snova_SNOVA_72_25_16_2_ref "SNOVA_72_25_16_2-ref"
/** Algorithm identifier for SNOVA_72_25_16_2-avx2 */
#define OQS_SIG_alg_snova_SNOVA_72_25_16_2_avx2 "SNOVA_72_25_16_2-avx2"
/** Algorithm identifier for SNOVA_72_25_16_2_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_72_25_16_2_AES_ref "SNOVA_72_25_16_2_AES-ref"
/** Algorithm identifier for SNOVA_72_25_16_2_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_72_25_16_2_AES_avx2 "SNOVA_72_25_16_2_AES-avx2"
/** Algorithm identifier for SNOVA_50_9_19_4-ref */
#define OQS_SIG_alg_snova_SNOVA_50_9_19_4_ref "SNOVA_50_9_19_4-ref"
/** Algorithm identifier for SNOVA_50_9_19_4-avx2 */
#define OQS_SIG_alg_snova_SNOVA_50_9_19_4_avx2 "SNOVA_50_9_19_4-avx2"
/** Algorithm identifier for SNOVA_50_9_19_4_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_50_9_19_4_AES_ref "SNOVA_50_9_19_4_AES-ref"
/** Algorithm identifier for SNOVA_50_9_19_4_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_50_9_19_4_AES_avx2 "SNOVA_50_9_19_4_AES-avx2"
/** Algorithm identifier for SNOVA_60_10_16_4-ref */
#define OQS_SIG_alg_snova_SNOVA_60_10_16_4_ref "SNOVA_60_10_16_4-ref"
/** Algorithm identifier for SNOVA_60_10_16_4-avx2 */
#define OQS_SIG_alg_snova_SNOVA_60_10_16_4_avx2 "SNOVA_60_10_16_4-avx2"
/** Algorithm identifier for SNOVA_60_10_16_4_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_60_10_16_4_AES_ref "SNOVA_60_10_16_4_AES-ref"
/** Algorithm identifier for SNOVA_60_10_16_4_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_60_10_16_4_AES_avx2 "SNOVA_60_10_16_4_AES-avx2"
/** Algorithm identifier for SNOVA_97_33_16_2-ref */
#define OQS_SIG_alg_snova_SNOVA_97_33_16_2_ref "SNOVA_97_33_16_2-ref"
/** Algorithm identifier for SNOVA_97_33_16_2-avx2 */
#define OQS_SIG_alg_snova_SNOVA_97_33_16_2_avx2 "SNOVA_97_33_16_2-avx2"
/** Algorithm identifier for SNOVA_97_33_16_2_AES-ref */
#define OQS_SIG_alg_snova_SNOVA_97_33_16_2_AES_ref "SNOVA_97_33_16_2_AES-ref"
/** Algorithm identifier for SNOVA_97_33_16_2_AES-avx2 */
#define OQS_SIG_alg_snova_SNOVA_97_33_16_2_AES_avx2 "SNOVA_97_33_16_2_AES-avx2"
/** Algorithm identifier for sqisign_lvl1_ref */
#define OQS_SIG_alg_sqisign_lvl1_ref "sqisign_lvl1_ref"
/** Algorithm identifier for sqisign_lvl1_broadwell */
#define OQS_SIG_alg_sqisign_lvl1_broadwell "sqisign_lvl1_broadwell"
/** Algorithm identifier for sqisign_lvl3_ref */
#define OQS_SIG_alg_sqisign_lvl3_ref "sqisign_lvl3_ref"
/** Algorithm identifier for sqisign_lvl3_broadwell */
#define OQS_SIG_alg_sqisign_lvl3_broadwell "sqisign_lvl3_broadwell"
/** Algorithm identifier for sqisign_lvl5_ref */
#define OQS_SIG_alg_sqisign_lvl5_ref "sqisign_lvl5_ref"
/** Algorithm identifier for sqisign_lvl5_broadwell */
#define OQS_SIG_alg_sqisign_lvl5_broadwell "sqisign_lvl5_broadwell"
/** Algorithm identifier for OV-Is-ref */
#define OQS_SIG_alg_uov_ov_Is_ref "OV-Is-ref"
/** Algorithm identifier for OV-Is-avx2 */
#define OQS_SIG_alg_uov_ov_Is_avx2 "OV-Is-avx2"
/** Algorithm identifier for OV-Ip-ref */
#define OQS_SIG_alg_uov_ov_Ip_ref "OV-Ip-ref"
/** Algorithm identifier for OV-Ip-avx2 */
#define OQS_SIG_alg_uov_ov_Ip_avx2 "OV-Ip-avx2"
/** Algorithm identifier for OV-III-ref */
#define OQS_SIG_alg_uov_ov_III_ref "OV-III-ref"
/** Algorithm identifier for OV-III-avx2 */
#define OQS_SIG_alg_uov_ov_III_avx2 "OV-III-avx2"
/** Algorithm identifier for OV-V-ref */
#define OQS_SIG_alg_uov_ov_V_ref "OV-V-ref"
/** Algorithm identifier for OV-V-avx2 */
#define OQS_SIG_alg_uov_ov_V_avx2 "OV-V-avx2"
/** Algorithm identifier for OV-Is-pkc-ref */
#define OQS_SIG_alg_uov_ov_Is_pkc_ref "OV-Is-pkc-ref"
/** Algorithm identifier for OV-Is-pkc-avx2 */
#define OQS_SIG_alg_uov_ov_Is_pkc_avx2 "OV-Is-pkc-avx2"
/** Algorithm identifier for OV-Ip-pkc-ref */
#define OQS_SIG_alg_uov_ov_Ip_pkc_ref "OV-Ip-pkc-ref"
/** Algorithm identifier for OV-Ip-pkc-avx2 */
#define OQS_SIG_alg_uov_ov_Ip_pkc_avx2 "OV-Ip-pkc-avx2"
/** Algorithm identifier for OV-III-pkc-ref */
#define OQS_SIG_alg_uov_ov_III_pkc_ref "OV-III-pkc-ref"
/** Algorithm identifier for OV-III-pkc-avx2 */
#define OQS_SIG_alg_uov_ov_III_pkc_avx2 "OV-III-pkc-avx2"
/** Algorithm identifier for OV-V-pkc-ref */
#define OQS_SIG_alg_uov_ov_V_pkc_ref "OV-V-pkc-ref"
/** Algorithm identifier for OV-V-pkc-avx2 */
#define OQS_SIG_alg_uov_ov_V_pkc_avx2 "OV-V-pkc-avx2"
/** Algorithm identifier for OV-Is-pkc-skc-ref */
#define OQS_SIG_alg_uov_ov_Is_pkc_skc_ref "OV-Is-pkc-skc-ref"
/** Algorithm identifier for OV-Is-pkc-skc-avx2 */
#define OQS_SIG_alg_uov_ov_Is_pkc_skc_avx2 "OV-Is-pkc-skc-avx2"
/** Algorithm identifier for OV-Ip-pkc-skc-ref */
#define OQS_SIG_alg_uov_ov_Ip_pkc_skc_ref "OV-Ip-pkc-skc-ref"
/** Algorithm identifier for OV-Ip-pkc-skc-avx2 */
#define OQS_SIG_alg_uov_ov_Ip_pkc_skc_avx2 "OV-Ip-pkc-skc-avx2"
/** Algorithm identifier for OV-III-pkc-skc-ref */
#define OQS_SIG_alg_uov_ov_III_pkc_skc_ref "OV-III-pkc-skc-ref"
/** Algorithm identifier for OV-III-pkc-skc-avx2 */
#define OQS_SIG_alg_uov_ov_III_pkc_skc_avx2 "OV-III-pkc-skc-avx2"
/** Algorithm identifier for OV-V-pkc-skc-ref */
#define OQS_SIG_alg_uov_ov_V_pkc_skc_ref "OV-V-pkc-skc-ref"
/** Algorithm identifier for OV-V-pkc-skc-avx2 */
#define OQS_SIG_alg_uov_ov_V_pkc_skc_avx2 "OV-V-pkc-skc-avx2"
///// OQS_COPY_FROM_UPSTREAM_FRAGMENT_ALG_IDENTIFIER_END
// EDIT-WHEN-ADDING-SIG
///// OQS_COPY_FROM_UPSTREAM_FRAGMENT_ALGS_LENGTH_START

/** Number of algorithm identifiers above. */
#define OQS_SIG_algs_length 209
///// OQS_COPY_FROM_UPSTREAM_FRAGMENT_ALGS_LENGTH_END

/**
 * Returns identifiers for available signature schemes in liboqs.  Used with OQS_SIG_new.
 *
 * Note that algorithm identifiers are present in this list even when the algorithm is disabled
 * at compile time.
 *
 * @param[in] i Index of the algorithm identifier to return, 0 <= i < OQS_SIG_algs_length
 * @return Algorithm identifier as a string, or NULL.
 */
OQS_API const char *OQS_SIG_alg_identifier(size_t i);

/**
 * Returns the number of signature mechanisms in liboqs.  They can be enumerated with
 * OQS_SIG_alg_identifier.
 *
 * Note that some mechanisms may be disabled at compile time.
 *
 * @return The number of signature mechanisms.
 */
OQS_API int OQS_SIG_alg_count(void);

/**
 * Indicates whether the specified algorithm was enabled at compile-time or not.
 *
 * @param[in] method_name Name of the desired algorithm; one of the names in `OQS_SIG_algs`.
 * @return 1 if enabled, 0 if disabled or not found
 */
OQS_API int OQS_SIG_alg_is_enabled(const char *method_name);

/**
 * Signature schemes object
 */
typedef struct OQS_SIG {

	/** Printable string representing the name of the signature scheme. */
	const char *method_name;

	/**
	 * Printable string representing the version of the cryptographic algorithm.
	 *
	 * Implementations with the same method_name and same alg_version will be interoperable.
	 * See README.md for information about algorithm compatibility.
	 */
	const char *alg_version;

	/** The NIST security level (1, 2, 3, 4, 5) claimed in this algorithm's original NIST submission. */
	uint8_t claimed_nist_level;

	/** Whether the signature offers EUF-CMA security (TRUE) or not (FALSE). */
	bool euf_cma;

	/** Whether the signature offers SUF-CMA security (TRUE) or not (FALSE). */
	bool suf_cma;

	/** Whether the signature supports signing with a context string (TRUE) or not (FALSE). */
	bool sig_with_ctx_support;

	/** The length, in bytes, of public keys for this signature scheme. */
	size_t length_public_key;
	/** The length, in bytes, of secret keys for this signature scheme. */
	size_t length_secret_key;
	/** The (maximum) length, in bytes, of signatures for this signature scheme. */
	size_t length_signature;

	/**
	 * Keypair generation algorithm.
	 *
	 * Caller is responsible for allocating sufficient memory for `public_key` and
	 * `secret_key`, based on the `length_*` members in this object or the per-scheme
	 * compile-time macros `OQS_SIG_*_length_*`.
	 *
	 * @param[out] public_key The public key represented as a byte string.
	 * @param[out] secret_key The secret key represented as a byte string.
	 * @return OQS_SUCCESS or OQS_ERROR
	 */
	OQS_STATUS (*keypair)(uint8_t *public_key, uint8_t *secret_key);

	/**
	 * Signature generation algorithm.
	 *
	 * Caller is responsible for allocating sufficient memory for `signature`,
	 * based on the `length_*` members in this object or the per-scheme
	 * compile-time macros `OQS_SIG_*_length_*`.
	 *
	 * @param[out] signature The signature on the message represented as a byte string.
	 * @param[out] signature_len The actual length of the signature. May be smaller than `length_signature` for some algorithms since some algorithms have variable length signatures.
	 * @param[in] message The message to sign represented as a byte string.
	 * @param[in] message_len The length of the message to sign.
	 * @param[in] secret_key The secret key represented as a byte string.
	 * @return OQS_SUCCESS or OQS_ERROR
	 */
	OQS_STATUS (*sign)(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);

	/**
	 * Signature generation algorithm, with custom context string.
	 *
	 * Caller is responsible for allocating sufficient memory for `signature`,
	 * based on the `length_*` members in this object or the per-scheme
	 * compile-time macros `OQS_SIG_*_length_*`.
	 *
	 * @param[out] signature The signature on the message represented as a byte string.
	 * @param[out] signature_len The actual length of the signature. May be smaller than `length_signature` for some algorithms since some algorithms have variable length signatures.
	 * @param[in] message The message to sign represented as a byte string.
	 * @param[in] message_len The length of the message to sign.
	 * @param[in] ctx_str The context string used for the signature. This value can be set to NULL if a context string is not needed (i.e., for algorithms that do not support context strings or if an empty context string is used).
	 * @param[in] ctx_str_len The context string used for the signature. This value can be set to 0 if a context string is not needed (i.e., for algorithms that do not support context strings or if an empty context string is used).
	 * @param[in] secret_key The secret key represented as a byte string.
	 * @return OQS_SUCCESS or OQS_ERROR
	 */
	OQS_STATUS (*sign_with_ctx_str)(uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);

	/**
	 * Signature verification algorithm.
	 *
	 * @param[in] message The message represented as a byte string.
	 * @param[in] message_len The length of the message.
	 * @param[in] signature The signature on the message represented as a byte string.
	 * @param[in] signature_len The length of the signature.
	 * @param[in] public_key The public key represented as a byte string.
	 * @return OQS_SUCCESS or OQS_ERROR
	 */
	OQS_STATUS (*verify)(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);

	/**
	 * Signature verification algorithm, with custom context string.
	 *
	 * @param[in] message The message represented as a byte string.
	 * @param[in] message_len The length of the message.
	 * @param[in] signature The signature on the message represented as a byte string.
	 * @param[in] signature_len The length of the signature.
	 * @param[in] ctx_str The context string for the signature. This value can be set to NULL if a context string is not needed (i.e., for algorithms that do not support context strings or if an empty context string is used).
	 * @param[in] ctx_str_len The length of the context string. This value can be set to 0 if a context string is not needed (i.e., for algorithms that do not support context strings or if an empty context string is used).
	 * @param[in] public_key The public key represented as a byte string.
	 * @return OQS_SUCCESS or OQS_ERROR
	 */
	OQS_STATUS (*verify_with_ctx_str)(const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);


} OQS_SIG;

/**
 * Constructs an OQS_SIG object for a particular algorithm.
 *
 * Callers should always check whether the return value is `NULL`, which indicates either than an
 * invalid algorithm name was provided, or that the requested algorithm was disabled at compile-time.
 *
 * @param[in] method_name Name of the desired algorithm; one of the names in `OQS_SIG_algs`.
 * @return An OQS_SIG for the particular algorithm, or `NULL` if the algorithm has been disabled at compile-time.
 */
OQS_API OQS_SIG *OQS_SIG_new(const char *method_name);

/**
 * Keypair generation algorithm.
 *
 * Caller is responsible for allocating sufficient memory for `public_key` and
 * `secret_key`, based on the `length_*` members in this object or the per-scheme
 * compile-time macros `OQS_SIG_*_length_*`.
 *
 * @param[in] sig The OQS_SIG object representing the signature scheme.
 * @param[out] public_key The public key represented as a byte string.
 * @param[out] secret_key The secret key represented as a byte string.
 * @return OQS_SUCCESS or OQS_ERROR
 */
OQS_API OQS_STATUS OQS_SIG_keypair(const OQS_SIG *sig, uint8_t *public_key, uint8_t *secret_key);

/**
 * Signature generation algorithm.
 *
 * Caller is responsible for allocating sufficient memory for `signnature`,
 * based on the `length_*` members in this object or the per-scheme
 * compile-time macros `OQS_SIG_*_length_*`.
 *
 * @param[in] sig The OQS_SIG object representing the signature scheme.
 * @param[out] signature The signature on the message represented as a byte string.
 * @param[out] signature_len The length of the signature.
 * @param[in] message The message to sign represented as a byte string.
 * @param[in] message_len The length of the message to sign.
 * @param[in] secret_key The secret key represented as a byte string.
 * @return OQS_SUCCESS or OQS_ERROR
 */
OQS_API OQS_STATUS OQS_SIG_sign(const OQS_SIG *sig, uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key);

/**
 * Signature generation algorithm, with custom context string.
 *
 * Caller is responsible for allocating sufficient memory for `signature`,
 * based on the `length_*` members in this object or the per-scheme
 * compile-time macros `OQS_SIG_*_length_*`.
 *
 * @param[in] sig The OQS_SIG object representing the signature scheme.
 * @param[out] signature The signature on the message represented as a byte string.
 * @param[out] signature_len The actual length of the signature. May be smaller than `length_signature` for some algorithms since some algorithms have variable length signatures.
 * @param[in] message The message to sign represented as a byte string.
 * @param[in] message_len The length of the message to sign.
 * @param[in] ctx_str The context string used for the signature. This value can be set to NULL if a context string is not needed (i.e., for algorithms that do not support context strings or if an empty context string is used).
 * @param[in] ctx_str_len The context string used for the signature. This value can be set to 0 if a context string is not needed (i.e., for algorithms that do not support context strings or if an empty context string is used).
 * @param[in] secret_key The secret key represented as a byte string.
 * @return OQS_SUCCESS or OQS_ERROR
 */
OQS_API OQS_STATUS OQS_SIG_sign_with_ctx_str(const OQS_SIG *sig, uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key);

/**
 * Signature verification algorithm.
 *
 * @param[in] sig The OQS_SIG object representing the signature scheme.
 * @param[in] message The message represented as a byte string.
 * @param[in] message_len The length of the message.
 * @param[in] signature The signature on the message represented as a byte string.
 * @param[in] signature_len The length of the signature.
 * @param[in] public_key The public key represented as a byte string.
 * @return OQS_SUCCESS or OQS_ERROR
 */
OQS_API OQS_STATUS OQS_SIG_verify(const OQS_SIG *sig, const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key);

/**
 * Signature verification algorithm, with custom context string.
 *
 * @param[in] sig The OQS_SIG object representing the signature scheme.
 * @param[in] message The message represented as a byte string.
 * @param[in] message_len The length of the message.
 * @param[in] signature The signature on the message represented as a byte string.
 * @param[in] signature_len The length of the signature.
 * @param[in] ctx_str The context string used for the signature. This value can be set to NULL if a context string is not needed (i.e., for algorithms that do not support context strings or if an empty context string is used).
 * @param[in] ctx_str_len The context string used for the signature. This value can be set to 0 if a context string is not needed (i.e., for algorithms that do not support context strings or if an empty context string is used).
 * @param[in] public_key The public key represented as a byte string.
 * @return OQS_SUCCESS or OQS_ERROR
 */
OQS_API OQS_STATUS OQS_SIG_verify_with_ctx_str(const OQS_SIG *sig, const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key);

/**
 * Frees an OQS_SIG object that was constructed by OQS_SIG_new.
 *
 * @param[in] sig The OQS_SIG object to free.
 */
OQS_API void OQS_SIG_free(OQS_SIG *sig);

/**
 * Indicates whether the specified signature algorithm supports signing with a context string.
 *
 * @param[in] alg_name Name of the desired algorithm; one of the names in `OQS_SIG_algs`.
 * @return true if the algorithm supports context string signing, false otherwise.
 */
OQS_API bool OQS_SIG_supports_ctx_str(const char *alg_name);

///// OQS_COPY_FROM_UPSTREAM_FRAGMENT_INCLUDE_START
#ifdef OQS_ENABLE_SIG_DILITHIUM
#include <oqs/sig_dilithium.h>
#endif /* OQS_ENABLE_SIG_DILITHIUM */
#ifdef OQS_ENABLE_SIG_ML_DSA
#include <oqs/sig_ml_dsa.h>
#endif /* OQS_ENABLE_SIG_ML_DSA */
#ifdef OQS_ENABLE_SIG_FALCON
#include <oqs/sig_falcon.h>
#endif /* OQS_ENABLE_SIG_FALCON */
#ifdef OQS_ENABLE_SIG_SPHINCS
#include <oqs/sig_sphincs.h>
#endif /* OQS_ENABLE_SIG_SPHINCS */
#ifdef OQS_ENABLE_SIG_MAYO
#include <oqs/sig_mayo.h>
#endif /* OQS_ENABLE_SIG_MAYO */
#ifdef OQS_ENABLE_SIG_CROSS
#include <oqs/sig_cross.h>
#endif /* OQS_ENABLE_SIG_CROSS */
#ifdef OQS_ENABLE_SIG_UOV
#include <oqs/sig_uov.h>
#endif /* OQS_ENABLE_SIG_UOV */
#ifdef OQS_ENABLE_SIG_SNOVA
#include <oqs/sig_snova.h>
#endif /* OQS_ENABLE_SIG_SNOVA */
#ifdef OQS_ENABLE_SIG_HAWK
#include <oqs/sig_hawk.h>
#endif /* OQS_ENABLE_SIG_HAWK */
#ifdef OQS_ENABLE_SIG_FAEST
#include <oqs/sig_faest.h>
#endif /* OQS_ENABLE_SIG_FAEST */
#ifdef OQS_ENABLE_SIG_PERK
#include <oqs/sig_perk.h>
#endif /* OQS_ENABLE_SIG_PERK */
#ifdef OQS_ENABLE_SIG_RYDE
#include <oqs/sig_ryde.h>
#endif /* OQS_ENABLE_SIG_RYDE */
#ifdef OQS_ENABLE_SIG_MIRATH
#include <oqs/sig_mirath.h>
#endif /* OQS_ENABLE_SIG_MIRATH */
#ifdef OQS_ENABLE_SIG_SDITH
#include <oqs/sig_sdith.h>
#endif /* OQS_ENABLE_SIG_SDITH */
#ifdef OQS_ENABLE_SIG_MQOM
#include <oqs/sig_mqom.h>
#endif /* OQS_ENABLE_SIG_MQOM */
#ifdef OQS_ENABLE_SIG_LESS
#include <oqs/sig_less.h>
#endif /* OQS_ENABLE_SIG_LESS */
#ifdef OQS_ENABLE_SIG_QRUOV
#include <oqs/sig_qruov.h>
#endif /* OQS_ENABLE_SIG_QRUOV */
#ifdef OQS_ENABLE_SIG_SQISIGN
#include <oqs/sig_sqisign.h>
#endif /* OQS_ENABLE_SIG_SQISIGN */
///// OQS_COPY_FROM_UPSTREAM_FRAGMENT_INCLUDE_END
// EDIT-WHEN-ADDING-SIG

#if defined(__cplusplus)
} // extern "C"
#endif

#endif // OQS_SIG_H
