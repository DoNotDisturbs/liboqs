# SPDX-License-Identifier: MIT
#
# UOV / OV Round-2 integration for explicit REF + AVX2 benchmarking.
#
# This directory contains generated, parameter-specific source trees for:
#   Is, Ip, III, V
# x:
#   classic, pkc, pkc_skc
# x:
#   ref, avx2, neon
#
# The benchmark-facing methods use REF and AVX2 explicitly.  NEON sources are
# preserved in the tree for historical compatibility but are not required on x86.
#
# IMPORTANT:
# This file replaces an accidentally copied MAYO CMakeLists.txt.

set(_UOV_OBJS "")

set(UOV_REF_SRCS
    blas_matrix.c
    blas_matrix_ref.c
    gf16_tabs.c
    gf256_tabs.c
    ov.c
    ov_keypair.c
    ov_keypair_computation.c
    ov_publicmap.c
    parallel_matrix_op.c
    sign.c
    utils_hash.c
    utils_prng.c
    utils_randombytes.c
)

set(UOV_AVX2_SRCS
    blas_matrix.c
    blas_matrix_avx2.c
    gf16_tabs.c
    gf256_tabs.c
    ov.c
    ov_keypair.c
    ov_keypair_computation.c
    ov_publicmap.c
    parallel_matrix_op.c
    sign.c
    utils_hash.c
    utils_prng.c
    utils_randombytes.c
)

function(uov_add_backend target dir backend)
    if("${backend}" STREQUAL "ref")
        set(_srcs ${UOV_REF_SRCS})
    elseif("${backend}" STREQUAL "avx2")
        set(_srcs ${UOV_AVX2_SRCS})
    else()
        message(FATAL_ERROR "Unsupported UOV backend: ${backend}")
    endif()

    set(_abs "")
    foreach(_s IN LISTS _srcs)
        list(APPEND _abs "${CMAKE_CURRENT_LIST_DIR}/${dir}/${_s}")
    endforeach()

    add_library(${target} OBJECT ${_abs})

    target_include_directories(${target} PRIVATE
        "${CMAKE_CURRENT_LIST_DIR}/${dir}"
        "${PROJECT_SOURCE_DIR}/src/common/pqclean_shims"
    )

    # Use liboqs RNG/AES/SHAKE plumbing where provided by the imported UOV
    # sources instead of OpenSSL-local randombytes helpers.
    target_compile_definitions(${target} PRIVATE
        _UTILS_OQS_
    )

    if("${backend}" STREQUAL "avx2")
        target_compile_definitions(${target} PRIVATE
            _BLAS_AVX2_
            _MUL_WITH_MULTAB_
        )
        target_compile_options(${target} PRIVATE
            -mavx2
            -msse2
        )
    endif()

    set(_UOV_OBJS ${_UOV_OBJS} $<TARGET_OBJECTS:${target}> PARENT_SCOPE)
endfunction()

# Each generated directory already corresponds to one fixed parameter set and
# one fixed key-encoding variant.  The required _OV* and _OV_* compile-time
# selection macros are still passed explicitly so params.h cannot silently fall
# back to its Ip/classic defaults.

set(UOV_VARIANTS
    "ov_Is|_OV16_160_64|_OV_CLASSIC"
    "ov_Is_pkc|_OV16_160_64|_OV_PKC"
    "ov_Is_pkc_skc|_OV16_160_64|_OV_PKC_SKC"

    "ov_Ip|_OV256_112_44|_OV_CLASSIC"
    "ov_Ip_pkc|_OV256_112_44|_OV_PKC"
    "ov_Ip_pkc_skc|_OV256_112_44|_OV_PKC_SKC"

    "ov_III|_OV256_184_72|_OV_CLASSIC"
    "ov_III_pkc|_OV256_184_72|_OV_PKC"
    "ov_III_pkc_skc|_OV256_184_72|_OV_PKC_SKC"

    "ov_V|_OV256_244_96|_OV_CLASSIC"
    "ov_V_pkc|_OV256_244_96|_OV_PKC"
    "ov_V_pkc_skc|_OV256_244_96|_OV_PKC_SKC"
)

set(_UOV_WRAPPERS "")

foreach(_entry IN LISTS UOV_VARIANTS)
    string(REPLACE "|" ";" _parts "${_entry}")
    list(GET _parts 0 _name)
    list(GET _parts 1 _param_macro)
    list(GET _parts 2 _variant_macro)

    # Wrapper name is sig_uov_<name>.c where <name> already starts with ov_.
    set(_wrapper "${CMAKE_CURRENT_LIST_DIR}/sig_uov_${_name}.c")

    # Base/historical method enable flag.
    set(_base_enable "OQS_ENABLE_SIG_uov_${_name}")
    if(${_base_enable})
        list(APPEND _UOV_WRAPPERS "${_wrapper}")

        # REF is required for both the historical method's fallback path and
        # the explicit -ref benchmark method.
        set(_ref_dir "pqov_${_name}_ref")
        set(_ref_target "uov_${_name}_ref")
        uov_add_backend(${_ref_target} ${_ref_dir} ref)
        target_compile_definitions(${_ref_target} PRIVATE
            ${_param_macro}
            ${_variant_macro}
        )

        # Explicit AVX2 backend when enabled.
        set(_avx_enable "OQS_ENABLE_SIG_uov_${_name}_avx2")
        if(${_avx_enable})
            set(_avx_dir "pqov_${_name}_avx2")
            set(_avx_target "uov_${_name}_avx2")
            uov_add_backend(${_avx_target} ${_avx_dir} avx2)
            target_compile_definitions(${_avx_target} PRIVATE
                ${_param_macro}
                ${_variant_macro}
            )
        endif()
    endif()
endforeach()

if(_UOV_WRAPPERS)
    add_library(uov_wrappers OBJECT ${_UOV_WRAPPERS})
    target_include_directories(uov_wrappers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
    )
    set(_UOV_OBJS ${_UOV_OBJS} $<TARGET_OBJECTS:uov_wrappers>)
endif()

set(UOV_OBJS ${_UOV_OBJS} PARENT_SCOPE)
