# SPDX-License-Identifier: MIT
#
# HAWK Round-2 REF + AVX2 integration
#
# Source provenance used by the wrappers:
#   https://github.com/hawk-sign/dev
#   commit 1b9fef52559273fe7b40fe3e22968eaedd3a4c2a
#


set(_HAWK_OBJS "")

set(HAWK_CORE_SOURCES
    hawk_kgen.c
    hawk_sign.c
    hawk_vrfy.c
    ng_fxp.c
    ng_hawk.c
    ng_mp31.c
    ng_ntru.c
    ng_poly.c
    ng_zint31.c
    sha3.c
)

# HAWK exports many non-static symbols from the implementation files.
# Since REF and AVX2 are linked into the same liboqs library, each backend
# must receive its own symbol prefix. We use compile definitions instead of
# editing upstream files or maintaining namespace headers.
set(HAWK_NAMESPACE_SYMBOLS
    Hawk_keygen
    Hawk_recover_G
    Hawk_recover_qq
    Hawk_regen_fg
    gauss_sample_poly
    gauss_sample_poly_reduced
    hawk_decode_private_key
    hawk_decode_public_key
    hawk_decode_signature
    hawk_keygen
    hawk_sign_finish
    hawk_sign_finish_alt
    hawk_sign_start
    hawk_verify_finish
    inner_fxr_div
    fxr_div_x4
    mp_NTT
    mp_div
    mp_div_x8
    mp_iNTT
    mp_mkgm
    mp_mkgm7
    mp_mkgmigm
    mp_mkigm
    poly_big_to_fixed
    poly_big_to_small
    poly_is_invertible
    poly_is_invertible_ext
    poly_max_bitlength
    poly_mp_norm
    poly_mp_set
    poly_mp_set_small
    poly_sqnorm
    poly_sub_kf_scaled_depth1
    poly_sub_scaled
    poly_sub_scaled_ntt
    recover_G
    sha3_close
    sha3_init
    sha3_update
    shake_extract
    shake_flip
    shake_init
    shake_inject
    shake_x4_extract_words
    shake_x4_flip
    solve_NTRU
    stats_init
    vect_FFT
    vect_add
    vect_adj_fft
    vect_div_autoadj_fft
    vect_iFFT
    vect_inv_mul2e_fft
    vect_invnorm_fft
    vect_mul2e
    vect_mul_autoadj_fft
    vect_mul_fft
    vect_mul_realconst
    vect_set
    zint_add_mul_small
    zint_add_mul_small_x8
    zint_add_scaled_mul_small
    zint_bezout
    zint_mod_small_unsigned
    zint_mod_small_unsigned_x8
    zint_mul_small
    zint_negate
    zint_norm_zero
    zint_rebuild_CRT
    zint_sub_scaled
)

function(hawk_apply_namespace target prefix)
    foreach(sym IN LISTS HAWK_NAMESPACE_SYMBOLS)
        target_compile_definitions(${target} PRIVATE "${sym}=${prefix}${sym}")
    endforeach()
endfunction()

function(add_hawk_backend target source_dir wrapper prefix use_avx2)
    set(_sources "")
    foreach(src IN LISTS HAWK_CORE_SOURCES)
        list(APPEND _sources "${source_dir}/${src}")
    endforeach()

    add_library(${target} OBJECT
        ${_sources}
        ${wrapper}
    )

    target_include_directories(${target} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/${source_dir}
        ${CMAKE_CURRENT_LIST_DIR}
        ${PROJECT_SOURCE_DIR}/src/common/pqclean_shims
    )

    hawk_apply_namespace(${target} "${prefix}")

    if(use_avx2)
        target_compile_options(${target} PRIVATE -mavx2)
    endif()

    set(_HAWK_OBJS
        ${_HAWK_OBJS}
        $<TARGET_OBJECTS:${target}>
        PARENT_SCOPE
    )
endfunction()

# ---------------------------------------------------------------------------
# Hawk-512 REF
# ---------------------------------------------------------------------------
if(OQS_ENABLE_SIG_hawk_512_ref)
    add_hawk_backend(
        hawk_512_ref
        hawk_512_ref
        sig_hawk_512_ref.c
        OQS_HAWK_512_REF_
        FALSE
    )
endif()

# ---------------------------------------------------------------------------
# Hawk-512 AVX2
# ---------------------------------------------------------------------------
if(OQS_ENABLE_SIG_hawk_512_avx2)
    add_hawk_backend(
        hawk_512_avx2
        hawk_512_avx2
        sig_hawk_512_avx2.c
        OQS_HAWK_512_AVX2_
        TRUE
    )
endif()

# ---------------------------------------------------------------------------
# Hawk-1024 REF
# ---------------------------------------------------------------------------
if(OQS_ENABLE_SIG_hawk_1024_ref)
    add_hawk_backend(
        hawk_1024_ref
        hawk_1024_ref
        sig_hawk_1024_ref.c
        OQS_HAWK_1024_REF_
        FALSE
    )
endif()

# ---------------------------------------------------------------------------
# Hawk-1024 AVX2
# ---------------------------------------------------------------------------
if(OQS_ENABLE_SIG_hawk_1024_avx2)
    add_hawk_backend(
        hawk_1024_avx2
        hawk_1024_avx2
        sig_hawk_1024_avx2.c
        OQS_HAWK_1024_AVX2_
        TRUE
    )
endif()

set(HAWK_OBJS ${_HAWK_OBJS} PARENT_SCOPE)