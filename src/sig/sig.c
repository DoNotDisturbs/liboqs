// SPDX-License-Identifier: MIT

#include <assert.h>
#include <stdlib.h>
#if defined(_WIN32)
#include <string.h>
#define strcasecmp _stricmp
#else
#include <strings.h>
#endif

#include <oqs/oqs.h>

OQS_API const char *OQS_SIG_alg_identifier(size_t i) {
	// EDIT-WHEN-ADDING-SIG
	const char *a[OQS_SIG_algs_length] = {
		///// OQS_COPY_FROM_UPSTREAM_FRAGMENT_ALG_IDENTIFIER_START
		OQS_SIG_alg_dilithium_2,
		OQS_SIG_alg_dilithium_3,
		OQS_SIG_alg_dilithium_5,
		OQS_SIG_alg_ml_dsa_44,
		OQS_SIG_alg_ml_dsa_65,
		OQS_SIG_alg_ml_dsa_87,
		OQS_SIG_alg_falcon_512,
		OQS_SIG_alg_falcon_1024,
		OQS_SIG_alg_falcon_padded_512,
		OQS_SIG_alg_falcon_padded_1024,
		OQS_SIG_alg_sphincs_sha2_128f_simple,
		OQS_SIG_alg_sphincs_sha2_128s_simple,
		OQS_SIG_alg_sphincs_sha2_192f_simple,
		OQS_SIG_alg_sphincs_sha2_192s_simple,
		OQS_SIG_alg_sphincs_sha2_256f_simple,
		OQS_SIG_alg_sphincs_sha2_256s_simple,
		OQS_SIG_alg_sphincs_shake_128f_simple,
		OQS_SIG_alg_sphincs_shake_128s_simple,
		OQS_SIG_alg_sphincs_shake_192f_simple,
		OQS_SIG_alg_sphincs_shake_192s_simple,
		OQS_SIG_alg_sphincs_shake_256f_simple,
		OQS_SIG_alg_sphincs_shake_256s_simple,
		OQS_SIG_alg_mayo_1,
		OQS_SIG_alg_mayo_2,
		OQS_SIG_alg_mayo_3,
		OQS_SIG_alg_mayo_5,
		OQS_SIG_alg_cross_rsdp_128_balanced,
		OQS_SIG_alg_cross_rsdp_128_fast,
		OQS_SIG_alg_cross_rsdp_128_small,
		OQS_SIG_alg_cross_rsdp_192_balanced,
		OQS_SIG_alg_cross_rsdp_192_fast,
		OQS_SIG_alg_cross_rsdp_192_small,
		OQS_SIG_alg_cross_rsdp_256_balanced,
		OQS_SIG_alg_cross_rsdp_256_fast,
		OQS_SIG_alg_cross_rsdp_256_small,
		OQS_SIG_alg_cross_rsdpg_128_balanced,
		OQS_SIG_alg_cross_rsdpg_128_fast,
		OQS_SIG_alg_cross_rsdpg_128_small,
		OQS_SIG_alg_cross_rsdpg_192_balanced,
		OQS_SIG_alg_cross_rsdpg_192_fast,
		OQS_SIG_alg_cross_rsdpg_192_small,
		OQS_SIG_alg_cross_rsdpg_256_balanced,
		OQS_SIG_alg_cross_rsdpg_256_fast,
		OQS_SIG_alg_cross_rsdpg_256_small,
		OQS_SIG_alg_uov_ov_Is,
		OQS_SIG_alg_uov_ov_Ip,
		OQS_SIG_alg_uov_ov_III,
		OQS_SIG_alg_uov_ov_V,
		OQS_SIG_alg_uov_ov_Is_pkc,
		OQS_SIG_alg_uov_ov_Ip_pkc,
		OQS_SIG_alg_uov_ov_III_pkc,
		OQS_SIG_alg_uov_ov_V_pkc,
		OQS_SIG_alg_uov_ov_Is_pkc_skc,
		OQS_SIG_alg_uov_ov_Ip_pkc_skc,
		OQS_SIG_alg_uov_ov_III_pkc_skc,
		OQS_SIG_alg_uov_ov_V_pkc_skc,
		OQS_SIG_alg_faest_128s,
		OQS_SIG_alg_faest_192s,
		OQS_SIG_alg_faest_256s,
		OQS_SIG_alg_faest_em_128s,
		OQS_SIG_alg_faest_em_192s,
		OQS_SIG_alg_faest_em_256s,
		OQS_SIG_alg_perk_ak_1_short,
		OQS_SIG_alg_perk_ak_3_short,
		OQS_SIG_alg_perk_ak_5_short,
		OQS_SIG_alg_perk_aes_aes_1_short,
		OQS_SIG_alg_perk_aes_aes_3_short,
		OQS_SIG_alg_perk_aes_aes_5_short,
		OQS_SIG_alg_perk_keccak_keccak_1_short,
		OQS_SIG_alg_perk_keccak_keccak_3_short,
		OQS_SIG_alg_perk_keccak_keccak_5_short,
		OQS_SIG_alg_ryde_1s,
		OQS_SIG_alg_ryde_3s,
		OQS_SIG_alg_ryde_5s,
		OQS_SIG_alg_mirath_tcith_1a_short,
		OQS_SIG_alg_mirath_tcith_1b_short,
		OQS_SIG_alg_mirath_tcith_3a_short,
		OQS_SIG_alg_mirath_tcith_3b_short,
		OQS_SIG_alg_mirath_tcith_5a_short,
		OQS_SIG_alg_mirath_tcith_5b_short,
		OQS_SIG_alg_less_252_192,
		OQS_SIG_alg_less_252_68,
		OQS_SIG_alg_less_252_45,
		OQS_SIG_alg_less_400_220,
		OQS_SIG_alg_less_400_102,
		OQS_SIG_alg_less_548_345,
		OQS_SIG_alg_less_548_137,
		OQS_SIG_alg_hawk_512_ref,
		OQS_SIG_alg_hawk_512_avx2,
		OQS_SIG_alg_hawk_1024_ref,
		OQS_SIG_alg_hawk_1024_avx2,
		OQS_SIG_alg_mayo_1_ref,
		OQS_SIG_alg_mayo_1_avx2,
		OQS_SIG_alg_mayo_2_ref,
		OQS_SIG_alg_mayo_2_avx2,
		OQS_SIG_alg_mayo_3_ref,
		OQS_SIG_alg_mayo_3_avx2,
		OQS_SIG_alg_mayo_5_ref,
		OQS_SIG_alg_mayo_5_avx2,
		OQS_SIG_alg_mqom2_cat1_gf16_short_r3_ref,
		OQS_SIG_alg_mqom2_cat1_gf16_short_r3_avx2,
		OQS_SIG_alg_mqom2_cat1_gf16_short_r5_ref,
		OQS_SIG_alg_mqom2_cat1_gf16_short_r5_avx2,
		OQS_SIG_alg_mqom2_cat3_gf16_short_r3_ref,
		OQS_SIG_alg_mqom2_cat3_gf16_short_r3_avx2,
		OQS_SIG_alg_mqom2_cat3_gf16_short_r5_ref,
		OQS_SIG_alg_mqom2_cat3_gf16_short_r5_avx2,
		OQS_SIG_alg_mqom2_cat5_gf16_short_r3_ref,
		OQS_SIG_alg_mqom2_cat5_gf16_short_r3_avx2,
		OQS_SIG_alg_mqom2_cat5_gf16_short_r5_ref,
		OQS_SIG_alg_mqom2_cat5_gf16_short_r5_avx2,
		OQS_SIG_alg_qruov1q31L3v165m60_refa,
		OQS_SIG_alg_qruov1q31L3v165m60_avx2a,
		OQS_SIG_alg_qruov3q31L3v246m87_refa,
		OQS_SIG_alg_qruov3q31L3v246m87_avx2a,
		OQS_SIG_alg_qruov5q31L3v324m114_refa,
		OQS_SIG_alg_qruov5q31L3v324m114_avx2a,
		OQS_SIG_alg_sdith_cat1_short_ref,
		OQS_SIG_alg_sdith_cat1_short_avx2,
		OQS_SIG_alg_sdith_cat3_short_ref,
		OQS_SIG_alg_sdith_cat3_short_avx2,
		OQS_SIG_alg_sdith_cat5_short_ref,
		OQS_SIG_alg_sdith_cat5_short_avx2,
		OQS_SIG_alg_snova_SNOVA_24_5_16_4_ref,
		OQS_SIG_alg_snova_SNOVA_24_5_16_4_avx2,
		OQS_SIG_alg_snova_SNOVA_24_5_16_4_AES_ref,
		OQS_SIG_alg_snova_SNOVA_24_5_16_4_AES_avx2,
		OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_ref,
		OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_avx2,
		OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_AES_ref,
		OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_AES_avx2,
		OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_ref,
		OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_avx2,
		OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_AES_ref,
		OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_AES_avx2,
		OQS_SIG_alg_snova_SNOVA_28_5_19_4_ref,
		OQS_SIG_alg_snova_SNOVA_28_5_19_4_avx2,
		OQS_SIG_alg_snova_SNOVA_28_5_19_4_AES_ref,
		OQS_SIG_alg_snova_SNOVA_28_5_19_4_AES_avx2,
		OQS_SIG_alg_snova_SNOVA_48_16_19_2_ref,
		OQS_SIG_alg_snova_SNOVA_48_16_19_2_avx2,
		OQS_SIG_alg_snova_SNOVA_48_16_19_2_AES_ref,
		OQS_SIG_alg_snova_SNOVA_48_16_19_2_AES_avx2,
		OQS_SIG_alg_snova_SNOVA_48_17_16_2_ref,
		OQS_SIG_alg_snova_SNOVA_48_17_16_2_avx2,
		OQS_SIG_alg_snova_SNOVA_48_17_16_2_AES_ref,
		OQS_SIG_alg_snova_SNOVA_48_17_16_2_AES_avx2,
		OQS_SIG_alg_snova_SNOVA_37_8_16_4_ref,
		OQS_SIG_alg_snova_SNOVA_37_8_16_4_avx2,
		OQS_SIG_alg_snova_SNOVA_37_8_16_4_AES_ref,
		OQS_SIG_alg_snova_SNOVA_37_8_16_4_AES_avx2,
		OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_ref,
		OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_avx2,
		OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_AES_ref,
		OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_AES_avx2,
		OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_ref,
		OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_avx2,
		OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_AES_ref,
		OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_AES_avx2,
		OQS_SIG_alg_snova_SNOVA_40_7_19_4_ref,
		OQS_SIG_alg_snova_SNOVA_40_7_19_4_avx2,
		OQS_SIG_alg_snova_SNOVA_40_7_19_4_AES_ref,
		OQS_SIG_alg_snova_SNOVA_40_7_19_4_AES_avx2,
		OQS_SIG_alg_snova_SNOVA_72_25_16_2_ref,
		OQS_SIG_alg_snova_SNOVA_72_25_16_2_avx2,
		OQS_SIG_alg_snova_SNOVA_72_25_16_2_AES_ref,
		OQS_SIG_alg_snova_SNOVA_72_25_16_2_AES_avx2,
		OQS_SIG_alg_snova_SNOVA_50_9_19_4_ref,
		OQS_SIG_alg_snova_SNOVA_50_9_19_4_avx2,
		OQS_SIG_alg_snova_SNOVA_50_9_19_4_AES_ref,
		OQS_SIG_alg_snova_SNOVA_50_9_19_4_AES_avx2,
		OQS_SIG_alg_snova_SNOVA_60_10_16_4_ref,
		OQS_SIG_alg_snova_SNOVA_60_10_16_4_avx2,
		OQS_SIG_alg_snova_SNOVA_60_10_16_4_AES_ref,
		OQS_SIG_alg_snova_SNOVA_60_10_16_4_AES_avx2,
		OQS_SIG_alg_snova_SNOVA_97_33_16_2_ref,
		OQS_SIG_alg_snova_SNOVA_97_33_16_2_avx2,
		OQS_SIG_alg_snova_SNOVA_97_33_16_2_AES_ref,
		OQS_SIG_alg_snova_SNOVA_97_33_16_2_AES_avx2,
		OQS_SIG_alg_sqisign_lvl1_ref,
		OQS_SIG_alg_sqisign_lvl1_broadwell,
		OQS_SIG_alg_sqisign_lvl3_ref,
		OQS_SIG_alg_sqisign_lvl3_broadwell,
		OQS_SIG_alg_sqisign_lvl5_ref,
		OQS_SIG_alg_sqisign_lvl5_broadwell,
		OQS_SIG_alg_uov_ov_Is_ref,
		OQS_SIG_alg_uov_ov_Is_avx2,
		OQS_SIG_alg_uov_ov_Ip_ref,
		OQS_SIG_alg_uov_ov_Ip_avx2,
		OQS_SIG_alg_uov_ov_III_ref,
		OQS_SIG_alg_uov_ov_III_avx2,
		OQS_SIG_alg_uov_ov_V_ref,
		OQS_SIG_alg_uov_ov_V_avx2,
		OQS_SIG_alg_uov_ov_Is_pkc_ref,
		OQS_SIG_alg_uov_ov_Is_pkc_avx2,
		OQS_SIG_alg_uov_ov_Ip_pkc_ref,
		OQS_SIG_alg_uov_ov_Ip_pkc_avx2,
		OQS_SIG_alg_uov_ov_III_pkc_ref,
		OQS_SIG_alg_uov_ov_III_pkc_avx2,
		OQS_SIG_alg_uov_ov_V_pkc_ref,
		OQS_SIG_alg_uov_ov_V_pkc_avx2,
		OQS_SIG_alg_uov_ov_Is_pkc_skc_ref,
		OQS_SIG_alg_uov_ov_Is_pkc_skc_avx2,
		OQS_SIG_alg_uov_ov_Ip_pkc_skc_ref,
		OQS_SIG_alg_uov_ov_Ip_pkc_skc_avx2,
		OQS_SIG_alg_uov_ov_III_pkc_skc_ref,
		OQS_SIG_alg_uov_ov_III_pkc_skc_avx2,
		OQS_SIG_alg_uov_ov_V_pkc_skc_ref,
		OQS_SIG_alg_uov_ov_V_pkc_skc_avx2,
		///// OQS_COPY_FROM_UPSTREAM_FRAGMENT_ALG_IDENTIFIER_END
	};
	if (i >= OQS_SIG_algs_length) {
		return NULL;
	} else {
		return a[i];
	}
}

OQS_API int OQS_SIG_alg_count(void) {
	return OQS_SIG_algs_length;
}

OQS_API int OQS_SIG_alg_is_enabled(const char *method_name) {
	if (method_name == NULL) {
		return 0;
	}
	if (0) {
		///// OQS_COPY_FROM_UPSTREAM_FRAGMENT_ENABLED_CASE_START
	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_dilithium_2)) {
#ifdef OQS_ENABLE_SIG_dilithium_2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_dilithium_3)) {
#ifdef OQS_ENABLE_SIG_dilithium_3
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_dilithium_5)) {
#ifdef OQS_ENABLE_SIG_dilithium_5
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_ml_dsa_44)) {
#ifdef OQS_ENABLE_SIG_ml_dsa_44
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_ml_dsa_65)) {
#ifdef OQS_ENABLE_SIG_ml_dsa_65
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_ml_dsa_87)) {
#ifdef OQS_ENABLE_SIG_ml_dsa_87
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_falcon_512)) {
#ifdef OQS_ENABLE_SIG_falcon_512
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_falcon_1024)) {
#ifdef OQS_ENABLE_SIG_falcon_1024
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_falcon_padded_512)) {
#ifdef OQS_ENABLE_SIG_falcon_padded_512
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_falcon_padded_1024)) {
#ifdef OQS_ENABLE_SIG_falcon_padded_1024
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_sha2_128f_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_sha2_128f_simple
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_sha2_128s_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_sha2_128s_simple
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_sha2_192f_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_sha2_192f_simple
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_sha2_192s_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_sha2_192s_simple
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_sha2_256f_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_sha2_256f_simple
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_sha2_256s_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_sha2_256s_simple
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_shake_128f_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_shake_128f_simple
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_shake_128s_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_shake_128s_simple
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_shake_192f_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_shake_192f_simple
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_shake_192s_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_shake_192s_simple
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_shake_256f_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_shake_256f_simple
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_shake_256s_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_shake_256s_simple
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_1)) {
#ifdef OQS_ENABLE_SIG_mayo_1
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_2)) {
#ifdef OQS_ENABLE_SIG_mayo_2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_3)) {
#ifdef OQS_ENABLE_SIG_mayo_3
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_5)) {
#ifdef OQS_ENABLE_SIG_mayo_5
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_128_balanced)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_128_balanced
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_128_fast)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_128_fast
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_128_small)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_128_small
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_192_balanced)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_192_balanced
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_192_fast)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_192_fast
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_192_small)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_192_small
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_256_balanced)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_256_balanced
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_256_fast)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_256_fast
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_256_small)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_256_small
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_128_balanced)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_128_balanced
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_128_fast)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_128_fast
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_128_small)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_128_small
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_192_balanced)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_192_balanced
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_192_fast)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_192_fast
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_192_small)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_192_small
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_256_balanced)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_256_balanced
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_256_fast)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_256_fast
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_256_small)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_256_small
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_pkc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_pkc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_pkc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_pkc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_pkc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_pkc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_pkc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_pkc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_pkc_skc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_pkc_skc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_pkc_skc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_pkc_skc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_pkc_skc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_pkc_skc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_pkc_skc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_pkc_skc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_faest_128s)) {
#ifdef OQS_ENABLE_SIG_faest_128s
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_faest_192s)) {
#ifdef OQS_ENABLE_SIG_faest_192s
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_faest_256s)) {
#ifdef OQS_ENABLE_SIG_faest_256s
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_faest_em_128s)) {
#ifdef OQS_ENABLE_SIG_faest_em_128s
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_faest_em_192s)) {
#ifdef OQS_ENABLE_SIG_faest_em_192s
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_faest_em_256s)) {
#ifdef OQS_ENABLE_SIG_faest_em_256s
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_ak_1_short)) {
#ifdef OQS_ENABLE_SIG_perk_ak_1_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_ak_3_short)) {
#ifdef OQS_ENABLE_SIG_perk_ak_3_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_ak_5_short)) {
#ifdef OQS_ENABLE_SIG_perk_ak_5_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_aes_aes_1_short)) {
#ifdef OQS_ENABLE_SIG_perk_aes_aes_1_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_aes_aes_3_short)) {
#ifdef OQS_ENABLE_SIG_perk_aes_aes_3_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_aes_aes_5_short)) {
#ifdef OQS_ENABLE_SIG_perk_aes_aes_5_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_keccak_keccak_1_short)) {
#ifdef OQS_ENABLE_SIG_perk_keccak_keccak_1_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_keccak_keccak_3_short)) {
#ifdef OQS_ENABLE_SIG_perk_keccak_keccak_3_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_keccak_keccak_5_short)) {
#ifdef OQS_ENABLE_SIG_perk_keccak_keccak_5_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_ryde_1s)) {
#ifdef OQS_ENABLE_SIG_ryde_1s
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_ryde_3s)) {
#ifdef OQS_ENABLE_SIG_ryde_3s
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_ryde_5s)) {
#ifdef OQS_ENABLE_SIG_ryde_5s
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mirath_tcith_1a_short)) {
#ifdef OQS_ENABLE_SIG_mirath_tcith_1a_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mirath_tcith_1b_short)) {
#ifdef OQS_ENABLE_SIG_mirath_tcith_1b_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mirath_tcith_3a_short)) {
#ifdef OQS_ENABLE_SIG_mirath_tcith_3a_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mirath_tcith_3b_short)) {
#ifdef OQS_ENABLE_SIG_mirath_tcith_3b_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mirath_tcith_5a_short)) {
#ifdef OQS_ENABLE_SIG_mirath_tcith_5a_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mirath_tcith_5b_short)) {
#ifdef OQS_ENABLE_SIG_mirath_tcith_5b_short
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_252_192)) {
#ifdef OQS_ENABLE_SIG_less_252_192
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_252_68)) {
#ifdef OQS_ENABLE_SIG_less_252_68
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_252_45)) {
#ifdef OQS_ENABLE_SIG_less_252_45
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_400_220)) {
#ifdef OQS_ENABLE_SIG_less_400_220
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_400_102)) {
#ifdef OQS_ENABLE_SIG_less_400_102
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_548_345)) {
#ifdef OQS_ENABLE_SIG_less_548_345
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_548_137)) {
#ifdef OQS_ENABLE_SIG_less_548_137
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_hawk_512_ref)) {
#ifdef OQS_ENABLE_SIG_hawk_512_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_hawk_512_avx2)) {
#ifdef OQS_ENABLE_SIG_hawk_512_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_hawk_1024_ref)) {
#ifdef OQS_ENABLE_SIG_hawk_1024_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_hawk_1024_avx2)) {
#ifdef OQS_ENABLE_SIG_hawk_1024_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_1_ref)) {
#ifdef OQS_ENABLE_SIG_mayo_1
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_1_avx2)) {
#ifdef OQS_ENABLE_SIG_mayo_1_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_2_ref)) {
#ifdef OQS_ENABLE_SIG_mayo_2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_2_avx2)) {
#ifdef OQS_ENABLE_SIG_mayo_2_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_3_ref)) {
#ifdef OQS_ENABLE_SIG_mayo_3
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_3_avx2)) {
#ifdef OQS_ENABLE_SIG_mayo_3_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_5_ref)) {
#ifdef OQS_ENABLE_SIG_mayo_5
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_5_avx2)) {
#ifdef OQS_ENABLE_SIG_mayo_5_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat1_gf16_short_r3_ref)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r3_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat1_gf16_short_r3_avx2)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r3_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat1_gf16_short_r5_ref)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r5_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat1_gf16_short_r5_avx2)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r5_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat3_gf16_short_r3_ref)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r3_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat3_gf16_short_r3_avx2)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r3_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat3_gf16_short_r5_ref)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r5_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat3_gf16_short_r5_avx2)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r5_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat5_gf16_short_r3_ref)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r3_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat5_gf16_short_r3_avx2)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r3_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat5_gf16_short_r5_ref)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r5_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat5_gf16_short_r5_avx2)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r5_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_qruov1q31L3v165m60_refa)) {
#ifdef OQS_ENABLE_SIG_qruov1q31L3v165m60_refa
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_qruov1q31L3v165m60_avx2a)) {
#ifdef OQS_ENABLE_SIG_qruov1q31L3v165m60_avx2a
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_qruov3q31L3v246m87_refa)) {
#ifdef OQS_ENABLE_SIG_qruov3q31L3v246m87_refa
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_qruov3q31L3v246m87_avx2a)) {
#ifdef OQS_ENABLE_SIG_qruov3q31L3v246m87_avx2a
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_qruov5q31L3v324m114_refa)) {
#ifdef OQS_ENABLE_SIG_qruov5q31L3v324m114_refa
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_qruov5q31L3v324m114_avx2a)) {
#ifdef OQS_ENABLE_SIG_qruov5q31L3v324m114_avx2a
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sdith_cat1_short_ref)) {
#ifdef OQS_ENABLE_SIG_sdith_cat1_short_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sdith_cat1_short_avx2)) {
#ifdef OQS_ENABLE_SIG_sdith_cat1_short_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sdith_cat3_short_ref)) {
#ifdef OQS_ENABLE_SIG_sdith_cat3_short_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sdith_cat3_short_avx2)) {
#ifdef OQS_ENABLE_SIG_sdith_cat3_short_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sdith_cat5_short_ref)) {
#ifdef OQS_ENABLE_SIG_sdith_cat5_short_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sdith_cat5_short_avx2)) {
#ifdef OQS_ENABLE_SIG_sdith_cat5_short_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_24_5_16_4_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_24_5_16_4
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_24_5_16_4_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_24_5_16_4_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_24_5_16_4_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_24_5_16_4_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_24_5_16_4_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_24_5_16_4_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_16_4x5
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_16_4x5_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_16_4x5_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_16_4x5_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_19_4x5
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_19_4x5_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_19_4x5_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_19_4x5_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_5_19_4_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_5_19_4
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_5_19_4_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_5_19_4_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_5_19_4_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_5_19_4_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_5_19_4_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_5_19_4_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_16_19_2_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_16_19_2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_16_19_2_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_16_19_2_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_16_19_2_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_16_19_2_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_16_19_2_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_16_19_2_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_17_16_2_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_17_16_2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_17_16_2_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_17_16_2_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_17_16_2_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_17_16_2_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_17_16_2_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_17_16_2_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_37_8_16_4_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_37_8_16_4
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_37_8_16_4_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_37_8_16_4_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_37_8_16_4_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_37_8_16_4_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_37_8_16_4_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_37_8_16_4_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_16_4x5
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_16_4x5_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_16_4x5_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_16_4x5_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_19_4x5
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_19_4x5_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_19_4x5_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_19_4x5_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_40_7_19_4_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_40_7_19_4
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_40_7_19_4_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_40_7_19_4_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_40_7_19_4_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_40_7_19_4_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_40_7_19_4_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_40_7_19_4_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_72_25_16_2_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_72_25_16_2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_72_25_16_2_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_72_25_16_2_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_72_25_16_2_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_72_25_16_2_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_72_25_16_2_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_72_25_16_2_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_50_9_19_4_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_50_9_19_4
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_50_9_19_4_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_50_9_19_4_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_50_9_19_4_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_50_9_19_4_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_50_9_19_4_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_50_9_19_4_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_60_10_16_4_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_60_10_16_4
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_60_10_16_4_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_60_10_16_4_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_60_10_16_4_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_60_10_16_4_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_60_10_16_4_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_60_10_16_4_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_97_33_16_2_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_97_33_16_2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_97_33_16_2_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_97_33_16_2_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_97_33_16_2_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_97_33_16_2_AES
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_97_33_16_2_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_97_33_16_2_AES_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sqisign_lvl1_ref)) {
#ifdef OQS_ENABLE_SIG_sqisign_lvl1_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sqisign_lvl1_broadwell)) {
#ifdef OQS_ENABLE_SIG_sqisign_lvl1_broadwell
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sqisign_lvl3_ref)) {
#ifdef OQS_ENABLE_SIG_sqisign_lvl3_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sqisign_lvl3_broadwell)) {
#ifdef OQS_ENABLE_SIG_sqisign_lvl3_broadwell
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sqisign_lvl5_ref)) {
#ifdef OQS_ENABLE_SIG_sqisign_lvl5_ref
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sqisign_lvl5_broadwell)) {
#ifdef OQS_ENABLE_SIG_sqisign_lvl5_broadwell
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_pkc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_pkc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_pkc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_pkc_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_pkc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_pkc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_pkc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_pkc_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_pkc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_pkc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_pkc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_pkc_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_pkc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_pkc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_pkc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_pkc_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_pkc_skc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_pkc_skc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_pkc_skc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_pkc_skc_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_pkc_skc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_pkc_skc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_pkc_skc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_pkc_skc_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_pkc_skc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_pkc_skc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_pkc_skc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_pkc_skc_avx2
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_pkc_skc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_pkc_skc
		return 1;
#else
		return 0;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_pkc_skc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_pkc_skc_avx2
		return 1;
#else
		return 0;
#endif

///// OQS_COPY_FROM_UPSTREAM_FRAGMENT_ENABLED_CASE_END
	} else {
		return 0;
	}
}

OQS_API OQS_SIG *OQS_SIG_new(const char *method_name) {
	if (method_name == NULL) {
		return NULL;
	}
	if (0) {
		///// OQS_COPY_FROM_UPSTREAM_FRAGMENT_NEW_CASE_START
	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_dilithium_2)) {
#ifdef OQS_ENABLE_SIG_dilithium_2
		return OQS_SIG_dilithium_2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_dilithium_3)) {
#ifdef OQS_ENABLE_SIG_dilithium_3
		return OQS_SIG_dilithium_3_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_dilithium_5)) {
#ifdef OQS_ENABLE_SIG_dilithium_5
		return OQS_SIG_dilithium_5_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_ml_dsa_44)) {
#ifdef OQS_ENABLE_SIG_ml_dsa_44
		return OQS_SIG_ml_dsa_44_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_ml_dsa_65)) {
#ifdef OQS_ENABLE_SIG_ml_dsa_65
		return OQS_SIG_ml_dsa_65_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_ml_dsa_87)) {
#ifdef OQS_ENABLE_SIG_ml_dsa_87
		return OQS_SIG_ml_dsa_87_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_falcon_512)) {
#ifdef OQS_ENABLE_SIG_falcon_512
		return OQS_SIG_falcon_512_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_falcon_1024)) {
#ifdef OQS_ENABLE_SIG_falcon_1024
		return OQS_SIG_falcon_1024_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_falcon_padded_512)) {
#ifdef OQS_ENABLE_SIG_falcon_padded_512
		return OQS_SIG_falcon_padded_512_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_falcon_padded_1024)) {
#ifdef OQS_ENABLE_SIG_falcon_padded_1024
		return OQS_SIG_falcon_padded_1024_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_sha2_128f_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_sha2_128f_simple
		return OQS_SIG_sphincs_sha2_128f_simple_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_sha2_128s_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_sha2_128s_simple
		return OQS_SIG_sphincs_sha2_128s_simple_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_sha2_192f_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_sha2_192f_simple
		return OQS_SIG_sphincs_sha2_192f_simple_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_sha2_192s_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_sha2_192s_simple
		return OQS_SIG_sphincs_sha2_192s_simple_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_sha2_256f_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_sha2_256f_simple
		return OQS_SIG_sphincs_sha2_256f_simple_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_sha2_256s_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_sha2_256s_simple
		return OQS_SIG_sphincs_sha2_256s_simple_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_shake_128f_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_shake_128f_simple
		return OQS_SIG_sphincs_shake_128f_simple_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_shake_128s_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_shake_128s_simple
		return OQS_SIG_sphincs_shake_128s_simple_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_shake_192f_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_shake_192f_simple
		return OQS_SIG_sphincs_shake_192f_simple_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_shake_192s_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_shake_192s_simple
		return OQS_SIG_sphincs_shake_192s_simple_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_shake_256f_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_shake_256f_simple
		return OQS_SIG_sphincs_shake_256f_simple_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sphincs_shake_256s_simple)) {
#ifdef OQS_ENABLE_SIG_sphincs_shake_256s_simple
		return OQS_SIG_sphincs_shake_256s_simple_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_1)) {
#ifdef OQS_ENABLE_SIG_mayo_1
		return OQS_SIG_mayo_1_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_2)) {
#ifdef OQS_ENABLE_SIG_mayo_2
		return OQS_SIG_mayo_2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_3)) {
#ifdef OQS_ENABLE_SIG_mayo_3
		return OQS_SIG_mayo_3_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_5)) {
#ifdef OQS_ENABLE_SIG_mayo_5
		return OQS_SIG_mayo_5_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_128_balanced)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_128_balanced
		return OQS_SIG_cross_rsdp_128_balanced_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_128_fast)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_128_fast
		return OQS_SIG_cross_rsdp_128_fast_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_128_small)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_128_small
		return OQS_SIG_cross_rsdp_128_small_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_192_balanced)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_192_balanced
		return OQS_SIG_cross_rsdp_192_balanced_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_192_fast)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_192_fast
		return OQS_SIG_cross_rsdp_192_fast_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_192_small)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_192_small
		return OQS_SIG_cross_rsdp_192_small_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_256_balanced)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_256_balanced
		return OQS_SIG_cross_rsdp_256_balanced_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_256_fast)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_256_fast
		return OQS_SIG_cross_rsdp_256_fast_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdp_256_small)) {
#ifdef OQS_ENABLE_SIG_cross_rsdp_256_small
		return OQS_SIG_cross_rsdp_256_small_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_128_balanced)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_128_balanced
		return OQS_SIG_cross_rsdpg_128_balanced_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_128_fast)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_128_fast
		return OQS_SIG_cross_rsdpg_128_fast_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_128_small)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_128_small
		return OQS_SIG_cross_rsdpg_128_small_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_192_balanced)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_192_balanced
		return OQS_SIG_cross_rsdpg_192_balanced_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_192_fast)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_192_fast
		return OQS_SIG_cross_rsdpg_192_fast_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_192_small)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_192_small
		return OQS_SIG_cross_rsdpg_192_small_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_256_balanced)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_256_balanced
		return OQS_SIG_cross_rsdpg_256_balanced_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_256_fast)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_256_fast
		return OQS_SIG_cross_rsdpg_256_fast_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_cross_rsdpg_256_small)) {
#ifdef OQS_ENABLE_SIG_cross_rsdpg_256_small
		return OQS_SIG_cross_rsdpg_256_small_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is
		return OQS_SIG_uov_ov_Is_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip
		return OQS_SIG_uov_ov_Ip_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III
		return OQS_SIG_uov_ov_III_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V
		return OQS_SIG_uov_ov_V_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_pkc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_pkc
		return OQS_SIG_uov_ov_Is_pkc_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_pkc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_pkc
		return OQS_SIG_uov_ov_Ip_pkc_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_pkc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_pkc
		return OQS_SIG_uov_ov_III_pkc_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_pkc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_pkc
		return OQS_SIG_uov_ov_V_pkc_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_pkc_skc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_pkc_skc
		return OQS_SIG_uov_ov_Is_pkc_skc_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_pkc_skc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_pkc_skc
		return OQS_SIG_uov_ov_Ip_pkc_skc_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_pkc_skc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_pkc_skc
		return OQS_SIG_uov_ov_III_pkc_skc_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_pkc_skc)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_pkc_skc
		return OQS_SIG_uov_ov_V_pkc_skc_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_faest_128s)) {
#ifdef OQS_ENABLE_SIG_faest_128s
		return OQS_SIG_faest_128s_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_faest_192s)) {
#ifdef OQS_ENABLE_SIG_faest_192s
		return OQS_SIG_faest_192s_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_faest_256s)) {
#ifdef OQS_ENABLE_SIG_faest_256s
		return OQS_SIG_faest_256s_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_faest_em_128s)) {
#ifdef OQS_ENABLE_SIG_faest_em_128s
		return OQS_SIG_faest_em_128s_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_faest_em_192s)) {
#ifdef OQS_ENABLE_SIG_faest_em_192s
		return OQS_SIG_faest_em_192s_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_faest_em_256s)) {
#ifdef OQS_ENABLE_SIG_faest_em_256s
		return OQS_SIG_faest_em_256s_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_ak_1_short)) {
#ifdef OQS_ENABLE_SIG_perk_ak_1_short
		return OQS_SIG_perk_ak_1_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_ak_3_short)) {
#ifdef OQS_ENABLE_SIG_perk_ak_3_short
		return OQS_SIG_perk_ak_3_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_ak_5_short)) {
#ifdef OQS_ENABLE_SIG_perk_ak_5_short
		return OQS_SIG_perk_ak_5_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_aes_aes_1_short)) {
#ifdef OQS_ENABLE_SIG_perk_aes_aes_1_short
		return OQS_SIG_perk_aes_aes_1_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_aes_aes_3_short)) {
#ifdef OQS_ENABLE_SIG_perk_aes_aes_3_short
		return OQS_SIG_perk_aes_aes_3_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_aes_aes_5_short)) {
#ifdef OQS_ENABLE_SIG_perk_aes_aes_5_short
		return OQS_SIG_perk_aes_aes_5_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_keccak_keccak_1_short)) {
#ifdef OQS_ENABLE_SIG_perk_keccak_keccak_1_short
		return OQS_SIG_perk_keccak_keccak_1_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_keccak_keccak_3_short)) {
#ifdef OQS_ENABLE_SIG_perk_keccak_keccak_3_short
		return OQS_SIG_perk_keccak_keccak_3_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_perk_keccak_keccak_5_short)) {
#ifdef OQS_ENABLE_SIG_perk_keccak_keccak_5_short
		return OQS_SIG_perk_keccak_keccak_5_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_ryde_1s)) {
#ifdef OQS_ENABLE_SIG_ryde_1s
		return OQS_SIG_ryde_1s_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_ryde_3s)) {
#ifdef OQS_ENABLE_SIG_ryde_3s
		return OQS_SIG_ryde_3s_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_ryde_5s)) {
#ifdef OQS_ENABLE_SIG_ryde_5s
		return OQS_SIG_ryde_5s_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mirath_tcith_1a_short)) {
#ifdef OQS_ENABLE_SIG_mirath_tcith_1a_short
		return OQS_SIG_mirath_tcith_1a_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mirath_tcith_1b_short)) {
#ifdef OQS_ENABLE_SIG_mirath_tcith_1b_short
		return OQS_SIG_mirath_tcith_1b_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mirath_tcith_3a_short)) {
#ifdef OQS_ENABLE_SIG_mirath_tcith_3a_short
		return OQS_SIG_mirath_tcith_3a_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mirath_tcith_3b_short)) {
#ifdef OQS_ENABLE_SIG_mirath_tcith_3b_short
		return OQS_SIG_mirath_tcith_3b_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mirath_tcith_5a_short)) {
#ifdef OQS_ENABLE_SIG_mirath_tcith_5a_short
		return OQS_SIG_mirath_tcith_5a_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mirath_tcith_5b_short)) {
#ifdef OQS_ENABLE_SIG_mirath_tcith_5b_short
		return OQS_SIG_mirath_tcith_5b_short_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_252_192)) {
#ifdef OQS_ENABLE_SIG_less_252_192
		return OQS_SIG_less_252_192_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_252_68)) {
#ifdef OQS_ENABLE_SIG_less_252_68
		return OQS_SIG_less_252_68_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_252_45)) {
#ifdef OQS_ENABLE_SIG_less_252_45
		return OQS_SIG_less_252_45_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_400_220)) {
#ifdef OQS_ENABLE_SIG_less_400_220
		return OQS_SIG_less_400_220_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_400_102)) {
#ifdef OQS_ENABLE_SIG_less_400_102
		return OQS_SIG_less_400_102_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_548_345)) {
#ifdef OQS_ENABLE_SIG_less_548_345
		return OQS_SIG_less_548_345_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_less_548_137)) {
#ifdef OQS_ENABLE_SIG_less_548_137
		return OQS_SIG_less_548_137_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_hawk_512_ref)) {
#ifdef OQS_ENABLE_SIG_hawk_512_ref
		return OQS_SIG_hawk_512_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_hawk_512_avx2)) {
#ifdef OQS_ENABLE_SIG_hawk_512_avx2
		return OQS_SIG_hawk_512_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_hawk_1024_ref)) {
#ifdef OQS_ENABLE_SIG_hawk_1024_ref
		return OQS_SIG_hawk_1024_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_hawk_1024_avx2)) {
#ifdef OQS_ENABLE_SIG_hawk_1024_avx2
		return OQS_SIG_hawk_1024_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_1_ref)) {
#ifdef OQS_ENABLE_SIG_mayo_1
		return OQS_SIG_mayo_1_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_1_avx2)) {
#ifdef OQS_ENABLE_SIG_mayo_1_avx2
		return OQS_SIG_mayo_1_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_2_ref)) {
#ifdef OQS_ENABLE_SIG_mayo_2
		return OQS_SIG_mayo_2_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_2_avx2)) {
#ifdef OQS_ENABLE_SIG_mayo_2_avx2
		return OQS_SIG_mayo_2_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_3_ref)) {
#ifdef OQS_ENABLE_SIG_mayo_3
		return OQS_SIG_mayo_3_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_3_avx2)) {
#ifdef OQS_ENABLE_SIG_mayo_3_avx2
		return OQS_SIG_mayo_3_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_5_ref)) {
#ifdef OQS_ENABLE_SIG_mayo_5
		return OQS_SIG_mayo_5_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mayo_5_avx2)) {
#ifdef OQS_ENABLE_SIG_mayo_5_avx2
		return OQS_SIG_mayo_5_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat1_gf16_short_r3_ref)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r3_ref
		return OQS_SIG_mqom2_cat1_gf16_short_r3_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat1_gf16_short_r3_avx2)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r3_avx2
		return OQS_SIG_mqom2_cat1_gf16_short_r3_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat1_gf16_short_r5_ref)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r5_ref
		return OQS_SIG_mqom2_cat1_gf16_short_r5_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat1_gf16_short_r5_avx2)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r5_avx2
		return OQS_SIG_mqom2_cat1_gf16_short_r5_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat3_gf16_short_r3_ref)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r3_ref
		return OQS_SIG_mqom2_cat3_gf16_short_r3_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat3_gf16_short_r3_avx2)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r3_avx2
		return OQS_SIG_mqom2_cat3_gf16_short_r3_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat3_gf16_short_r5_ref)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r5_ref
		return OQS_SIG_mqom2_cat3_gf16_short_r5_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat3_gf16_short_r5_avx2)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r5_avx2
		return OQS_SIG_mqom2_cat3_gf16_short_r5_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat5_gf16_short_r3_ref)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r3_ref
		return OQS_SIG_mqom2_cat5_gf16_short_r3_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat5_gf16_short_r3_avx2)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r3_avx2
		return OQS_SIG_mqom2_cat5_gf16_short_r3_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat5_gf16_short_r5_ref)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r5_ref
		return OQS_SIG_mqom2_cat5_gf16_short_r5_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_mqom2_cat5_gf16_short_r5_avx2)) {
#ifdef OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r5_avx2
		return OQS_SIG_mqom2_cat5_gf16_short_r5_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_qruov1q31L3v165m60_refa)) {
#ifdef OQS_ENABLE_SIG_qruov1q31L3v165m60_refa
		return OQS_SIG_qruov1q31L3v165m60_refa_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_qruov1q31L3v165m60_avx2a)) {
#ifdef OQS_ENABLE_SIG_qruov1q31L3v165m60_avx2a
		return OQS_SIG_qruov1q31L3v165m60_avx2a_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_qruov3q31L3v246m87_refa)) {
#ifdef OQS_ENABLE_SIG_qruov3q31L3v246m87_refa
		return OQS_SIG_qruov3q31L3v246m87_refa_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_qruov3q31L3v246m87_avx2a)) {
#ifdef OQS_ENABLE_SIG_qruov3q31L3v246m87_avx2a
		return OQS_SIG_qruov3q31L3v246m87_avx2a_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_qruov5q31L3v324m114_refa)) {
#ifdef OQS_ENABLE_SIG_qruov5q31L3v324m114_refa
		return OQS_SIG_qruov5q31L3v324m114_refa_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_qruov5q31L3v324m114_avx2a)) {
#ifdef OQS_ENABLE_SIG_qruov5q31L3v324m114_avx2a
		return OQS_SIG_qruov5q31L3v324m114_avx2a_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sdith_cat1_short_ref)) {
#ifdef OQS_ENABLE_SIG_sdith_cat1_short_ref
		return OQS_SIG_sdith_cat1_short_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sdith_cat1_short_avx2)) {
#ifdef OQS_ENABLE_SIG_sdith_cat1_short_avx2
		return OQS_SIG_sdith_cat1_short_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sdith_cat3_short_ref)) {
#ifdef OQS_ENABLE_SIG_sdith_cat3_short_ref
		return OQS_SIG_sdith_cat3_short_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sdith_cat3_short_avx2)) {
#ifdef OQS_ENABLE_SIG_sdith_cat3_short_avx2
		return OQS_SIG_sdith_cat3_short_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sdith_cat5_short_ref)) {
#ifdef OQS_ENABLE_SIG_sdith_cat5_short_ref
		return OQS_SIG_sdith_cat5_short_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sdith_cat5_short_avx2)) {
#ifdef OQS_ENABLE_SIG_sdith_cat5_short_avx2
		return OQS_SIG_sdith_cat5_short_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_24_5_16_4_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_24_5_16_4
		return OQS_SIG_snova_SNOVA_24_5_16_4_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_24_5_16_4_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_24_5_16_4_avx2
		return OQS_SIG_snova_SNOVA_24_5_16_4_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_24_5_16_4_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_24_5_16_4_AES
		return OQS_SIG_snova_SNOVA_24_5_16_4_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_24_5_16_4_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_24_5_16_4_AES_avx2
		return OQS_SIG_snova_SNOVA_24_5_16_4_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_16_4x5
		return OQS_SIG_snova_SNOVA_28_4_16_4x5_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_16_4x5_avx2
		return OQS_SIG_snova_SNOVA_28_4_16_4x5_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_16_4x5_AES
		return OQS_SIG_snova_SNOVA_28_4_16_4x5_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_16_4x5_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_16_4x5_AES_avx2
		return OQS_SIG_snova_SNOVA_28_4_16_4x5_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_19_4x5
		return OQS_SIG_snova_SNOVA_28_4_19_4x5_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_19_4x5_avx2
		return OQS_SIG_snova_SNOVA_28_4_19_4x5_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_19_4x5_AES
		return OQS_SIG_snova_SNOVA_28_4_19_4x5_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_4_19_4x5_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_4_19_4x5_AES_avx2
		return OQS_SIG_snova_SNOVA_28_4_19_4x5_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_5_19_4_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_5_19_4
		return OQS_SIG_snova_SNOVA_28_5_19_4_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_5_19_4_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_5_19_4_avx2
		return OQS_SIG_snova_SNOVA_28_5_19_4_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_5_19_4_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_5_19_4_AES
		return OQS_SIG_snova_SNOVA_28_5_19_4_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_28_5_19_4_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_28_5_19_4_AES_avx2
		return OQS_SIG_snova_SNOVA_28_5_19_4_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_16_19_2_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_16_19_2
		return OQS_SIG_snova_SNOVA_48_16_19_2_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_16_19_2_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_16_19_2_avx2
		return OQS_SIG_snova_SNOVA_48_16_19_2_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_16_19_2_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_16_19_2_AES
		return OQS_SIG_snova_SNOVA_48_16_19_2_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_16_19_2_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_16_19_2_AES_avx2
		return OQS_SIG_snova_SNOVA_48_16_19_2_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_17_16_2_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_17_16_2
		return OQS_SIG_snova_SNOVA_48_17_16_2_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_17_16_2_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_17_16_2_avx2
		return OQS_SIG_snova_SNOVA_48_17_16_2_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_17_16_2_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_17_16_2_AES
		return OQS_SIG_snova_SNOVA_48_17_16_2_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_48_17_16_2_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_48_17_16_2_AES_avx2
		return OQS_SIG_snova_SNOVA_48_17_16_2_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_37_8_16_4_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_37_8_16_4
		return OQS_SIG_snova_SNOVA_37_8_16_4_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_37_8_16_4_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_37_8_16_4_avx2
		return OQS_SIG_snova_SNOVA_37_8_16_4_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_37_8_16_4_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_37_8_16_4_AES
		return OQS_SIG_snova_SNOVA_37_8_16_4_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_37_8_16_4_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_37_8_16_4_AES_avx2
		return OQS_SIG_snova_SNOVA_37_8_16_4_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_16_4x5
		return OQS_SIG_snova_SNOVA_38_5_16_4x5_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_16_4x5_avx2
		return OQS_SIG_snova_SNOVA_38_5_16_4x5_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_16_4x5_AES
		return OQS_SIG_snova_SNOVA_38_5_16_4x5_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_16_4x5_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_16_4x5_AES_avx2
		return OQS_SIG_snova_SNOVA_38_5_16_4x5_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_19_4x5
		return OQS_SIG_snova_SNOVA_38_5_19_4x5_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_19_4x5_avx2
		return OQS_SIG_snova_SNOVA_38_5_19_4x5_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_19_4x5_AES
		return OQS_SIG_snova_SNOVA_38_5_19_4x5_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_38_5_19_4x5_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_38_5_19_4x5_AES_avx2
		return OQS_SIG_snova_SNOVA_38_5_19_4x5_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_40_7_19_4_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_40_7_19_4
		return OQS_SIG_snova_SNOVA_40_7_19_4_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_40_7_19_4_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_40_7_19_4_avx2
		return OQS_SIG_snova_SNOVA_40_7_19_4_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_40_7_19_4_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_40_7_19_4_AES
		return OQS_SIG_snova_SNOVA_40_7_19_4_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_40_7_19_4_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_40_7_19_4_AES_avx2
		return OQS_SIG_snova_SNOVA_40_7_19_4_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_72_25_16_2_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_72_25_16_2
		return OQS_SIG_snova_SNOVA_72_25_16_2_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_72_25_16_2_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_72_25_16_2_avx2
		return OQS_SIG_snova_SNOVA_72_25_16_2_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_72_25_16_2_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_72_25_16_2_AES
		return OQS_SIG_snova_SNOVA_72_25_16_2_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_72_25_16_2_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_72_25_16_2_AES_avx2
		return OQS_SIG_snova_SNOVA_72_25_16_2_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_50_9_19_4_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_50_9_19_4
		return OQS_SIG_snova_SNOVA_50_9_19_4_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_50_9_19_4_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_50_9_19_4_avx2
		return OQS_SIG_snova_SNOVA_50_9_19_4_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_50_9_19_4_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_50_9_19_4_AES
		return OQS_SIG_snova_SNOVA_50_9_19_4_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_50_9_19_4_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_50_9_19_4_AES_avx2
		return OQS_SIG_snova_SNOVA_50_9_19_4_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_60_10_16_4_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_60_10_16_4
		return OQS_SIG_snova_SNOVA_60_10_16_4_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_60_10_16_4_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_60_10_16_4_avx2
		return OQS_SIG_snova_SNOVA_60_10_16_4_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_60_10_16_4_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_60_10_16_4_AES
		return OQS_SIG_snova_SNOVA_60_10_16_4_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_60_10_16_4_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_60_10_16_4_AES_avx2
		return OQS_SIG_snova_SNOVA_60_10_16_4_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_97_33_16_2_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_97_33_16_2
		return OQS_SIG_snova_SNOVA_97_33_16_2_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_97_33_16_2_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_97_33_16_2_avx2
		return OQS_SIG_snova_SNOVA_97_33_16_2_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_97_33_16_2_AES_ref)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_97_33_16_2_AES
		return OQS_SIG_snova_SNOVA_97_33_16_2_AES_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_snova_SNOVA_97_33_16_2_AES_avx2)) {
#ifdef OQS_ENABLE_SIG_snova_SNOVA_97_33_16_2_AES_avx2
		return OQS_SIG_snova_SNOVA_97_33_16_2_AES_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sqisign_lvl1_ref)) {
#ifdef OQS_ENABLE_SIG_sqisign_lvl1_ref
		return OQS_SIG_sqisign_lvl1_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sqisign_lvl1_broadwell)) {
#ifdef OQS_ENABLE_SIG_sqisign_lvl1_broadwell
		return OQS_SIG_sqisign_lvl1_broadwell_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sqisign_lvl3_ref)) {
#ifdef OQS_ENABLE_SIG_sqisign_lvl3_ref
		return OQS_SIG_sqisign_lvl3_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sqisign_lvl3_broadwell)) {
#ifdef OQS_ENABLE_SIG_sqisign_lvl3_broadwell
		return OQS_SIG_sqisign_lvl3_broadwell_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sqisign_lvl5_ref)) {
#ifdef OQS_ENABLE_SIG_sqisign_lvl5_ref
		return OQS_SIG_sqisign_lvl5_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_sqisign_lvl5_broadwell)) {
#ifdef OQS_ENABLE_SIG_sqisign_lvl5_broadwell
		return OQS_SIG_sqisign_lvl5_broadwell_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is
		return OQS_SIG_uov_ov_Is_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_avx2
		return OQS_SIG_uov_ov_Is_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip
		return OQS_SIG_uov_ov_Ip_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_avx2
		return OQS_SIG_uov_ov_Ip_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III
		return OQS_SIG_uov_ov_III_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_avx2
		return OQS_SIG_uov_ov_III_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V
		return OQS_SIG_uov_ov_V_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_avx2
		return OQS_SIG_uov_ov_V_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_pkc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_pkc
		return OQS_SIG_uov_ov_Is_pkc_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_pkc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_pkc_avx2
		return OQS_SIG_uov_ov_Is_pkc_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_pkc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_pkc
		return OQS_SIG_uov_ov_Ip_pkc_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_pkc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_pkc_avx2
		return OQS_SIG_uov_ov_Ip_pkc_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_pkc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_pkc
		return OQS_SIG_uov_ov_III_pkc_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_pkc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_pkc_avx2
		return OQS_SIG_uov_ov_III_pkc_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_pkc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_pkc
		return OQS_SIG_uov_ov_V_pkc_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_pkc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_pkc_avx2
		return OQS_SIG_uov_ov_V_pkc_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_pkc_skc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_pkc_skc
		return OQS_SIG_uov_ov_Is_pkc_skc_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Is_pkc_skc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Is_pkc_skc_avx2
		return OQS_SIG_uov_ov_Is_pkc_skc_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_pkc_skc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_pkc_skc
		return OQS_SIG_uov_ov_Ip_pkc_skc_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_Ip_pkc_skc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_Ip_pkc_skc_avx2
		return OQS_SIG_uov_ov_Ip_pkc_skc_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_pkc_skc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_pkc_skc
		return OQS_SIG_uov_ov_III_pkc_skc_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_III_pkc_skc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_III_pkc_skc_avx2
		return OQS_SIG_uov_ov_III_pkc_skc_avx2_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_pkc_skc_ref)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_pkc_skc
		return OQS_SIG_uov_ov_V_pkc_skc_ref_new();
#else
		return NULL;
#endif

	} else if (0 == strcasecmp(method_name, OQS_SIG_alg_uov_ov_V_pkc_skc_avx2)) {
#ifdef OQS_ENABLE_SIG_uov_ov_V_pkc_skc_avx2
		return OQS_SIG_uov_ov_V_pkc_skc_avx2_new();
#else
		return NULL;
#endif

///// OQS_COPY_FROM_UPSTREAM_FRAGMENT_NEW_CASE_END
		// EDIT-WHEN-ADDING-SIG
	} else {
		return NULL;
	}
}

OQS_API OQS_STATUS OQS_SIG_keypair(const OQS_SIG *sig, uint8_t *public_key, uint8_t *secret_key) {
	if (sig == NULL || sig->keypair(public_key, secret_key) != OQS_SUCCESS) {
		return OQS_ERROR;
	} else {
		return OQS_SUCCESS;
	}
}

OQS_API OQS_STATUS OQS_SIG_sign(const OQS_SIG *sig, uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *secret_key) {
	if (sig == NULL || sig->sign(signature, signature_len, message, message_len, secret_key) != OQS_SUCCESS) {
		return OQS_ERROR;
	} else {
		return OQS_SUCCESS;
	}
}

OQS_API OQS_STATUS OQS_SIG_sign_with_ctx_str(const OQS_SIG *sig, uint8_t *signature, size_t *signature_len, const uint8_t *message, size_t message_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *secret_key) {
	if (sig == NULL || sig->sign_with_ctx_str(signature, signature_len, message, message_len, ctx_str, ctx_str_len, secret_key) != OQS_SUCCESS) {
		return OQS_ERROR;
	} else {
		return OQS_SUCCESS;
	}
}

OQS_API OQS_STATUS OQS_SIG_verify(const OQS_SIG *sig, const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *public_key) {
	if (sig == NULL || sig->verify(message, message_len, signature, signature_len, public_key) != OQS_SUCCESS) {
		return OQS_ERROR;
	} else {
		return OQS_SUCCESS;
	}
}

OQS_API OQS_STATUS OQS_SIG_verify_with_ctx_str(const OQS_SIG *sig, const uint8_t *message, size_t message_len, const uint8_t *signature, size_t signature_len, const uint8_t *ctx_str, size_t ctx_str_len, const uint8_t *public_key) {
	if (sig == NULL || sig->verify_with_ctx_str(message, message_len, signature, signature_len, ctx_str, ctx_str_len, public_key) != OQS_SUCCESS) {
		return OQS_ERROR;
	} else {
		return OQS_SUCCESS;
	}
}

OQS_API bool OQS_SIG_supports_ctx_str(const char *alg_name) {
	OQS_SIG *sig = OQS_SIG_new(alg_name);
	if (sig == NULL) {
		return false;
	}
	bool result = sig->sig_with_ctx_support;
	OQS_SIG_free(sig);
	return result;
}

OQS_API void OQS_SIG_free(OQS_SIG *sig) {
	OQS_MEM_insecure_free(sig);
}
