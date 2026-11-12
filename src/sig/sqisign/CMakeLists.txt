# SPDX-License-Identifier: MIT
#
# SQIsign Round-2 REF + Broadwell integration for liboqs.
#
# This deliberately does NOT add_subdirectory(round2_ref) and
# add_subdirectory(round2_broadwell), because the two upstream trees define
# identical CMake target names. Instead, we compile their native source sets
# into uniquely named object libraries.
#
# Expected native trees:
#   round2_ref/
#   round2_broadwell/
#
# Wrappers:
#   sig_sqisign_lvl1_ref.c
#   sig_sqisign_lvl3_ref.c
#   sig_sqisign_lvl5_ref.c
#   sig_sqisign_lvl1_broadwell.c
#   sig_sqisign_lvl3_broadwell.c
#   sig_sqisign_lvl5_broadwell.c

find_library(SQISIGN_GMP_LIBRARY NAMES gmp REQUIRED)

set(_SQISIGN_OBJS "")

set(_SQISIGN_GENERIC_QUATERNION_SRCS
    src/quaternion/ref/generic/intbig.c
    src/quaternion/ref/generic/algebra.c
    src/quaternion/ref/generic/ideal.c
    src/quaternion/ref/generic/dim4.c
    src/quaternion/ref/generic/dim2.c
    src/quaternion/ref/generic/integers.c
    src/quaternion/ref/generic/lattice.c
    src/quaternion/ref/generic/lat_ball.c
    src/quaternion/ref/generic/finit.c
    src/quaternion/ref/generic/printer.c
    src/quaternion/ref/generic/lll/rationals.c
    src/quaternion/ref/generic/lll/l2.c
    src/quaternion/ref/generic/lll/lll_verification.c
    src/quaternion/ref/generic/lll/lll_applications.c
    src/quaternion/ref/generic/normeq.c
    src/quaternion/ref/generic/hnf/ibz_division.c
    src/quaternion/ref/generic/hnf/hnf_internal.c
    src/quaternion/ref/generic/hnf/hnf.c
    src/quaternion/ref/generic/test/random_input_generation.c
)

set(_SQISIGN_GENERIC_MP_SRCS
    src/mp/ref/generic/mp.c
)

set(_SQISIGN_GENERIC_COMMON_REF_SRCS
    src/common/generic/randombytes_system.c
    src/common/generic/fips202.c
    src/common/generic/mem.c
    src/common/generic/tools.c
)

set(_SQISIGN_GENERIC_COMMON_BROADWELL_SRCS
    src/common/generic/randombytes_system.c
    src/common/generic/fips202.c
    src/common/generic/mem.c
    src/common/generic/tools.c
    src/common/broadwell/aes_ni.c
    src/common/broadwell/ctr_drbg.c
    src/common/broadwell/randombytes_ctrdrbg_aesni.c
    src/common/broadwell/vaes256_key_expansion.S
)

function(_sqisign_abs OUT ROOT)
    set(_tmp "")
    foreach(_f IN LISTS ARGN)
        list(APPEND _tmp "${ROOT}/${_f}")
    endforeach()
    set(${OUT} "${_tmp}" PARENT_SCOPE)
endfunction()

function(_sqisign_common_includes OUT ROOT)
    set(_incs
        "${ROOT}/include"
        "${ROOT}/src/common/generic/include"
        "${ROOT}/src/common/ref/include"
        "${ROOT}/src/common/broadwell/include"
        "${ROOT}/src/quaternion/ref/generic/include"
        "${ROOT}/src/quaternion/ref/generic/internal_quaternion_headers"
        "${ROOT}/src/mp/ref/generic/include"
        "${ROOT}/src/gf/ref/include"
        "${ROOT}/src/gf/broadwell/include"
        "${ROOT}/src/ec/ref/include"
        "${ROOT}/src/hd/ref/include"
        "${ROOT}/src/id2iso/ref/include"
        "${ROOT}/src/signature/ref/include"
        "${ROOT}/src/verification/ref/include"
    )
    set(${OUT} "${_incs}" PARENT_SCOPE)
endfunction()

function(_sqisign_add_generic BACKEND ROOT)
    if(BACKEND STREQUAL "ref")
        set(_common_rel ${_SQISIGN_GENERIC_COMMON_REF_SRCS})
        set(_build_defs SQISIGN_BUILD_TYPE_REF SQISIGN_GF_IMPL_REF RANDOMBYTES_SYSTEM gen=refgen ENABLE_SIGN)
    else()
        set(_common_rel ${_SQISIGN_GENERIC_COMMON_BROADWELL_SRCS})
        set(_build_defs SQISIGN_BUILD_TYPE_BROADWELL SQISIGN_GF_IMPL_BROADWELL RANDOMBYTES_AES_NI gen=broadwellgen ENABLE_SIGN)
    endif()

    _sqisign_abs(_common "${ROOT}" ${_common_rel})
    _sqisign_abs(_quat   "${ROOT}" ${_SQISIGN_GENERIC_QUATERNION_SRCS})
    _sqisign_abs(_mp     "${ROOT}" ${_SQISIGN_GENERIC_MP_SRCS})
    _sqisign_common_includes(_incs "${ROOT}")

    add_library(sqisign_r2_${BACKEND}_generic OBJECT
        ${_common}
        ${_quat}
        ${_mp}
    )

    target_include_directories(sqisign_r2_${BACKEND}_generic PRIVATE ${_incs})
    target_compile_definitions(sqisign_r2_${BACKEND}_generic PRIVATE ${_build_defs})
    target_compile_options(sqisign_r2_${BACKEND}_generic PRIVATE -O3 -fno-strict-aliasing)

    if(BACKEND STREQUAL "broadwell")
        target_compile_options(sqisign_r2_${BACKEND}_generic PRIVATE
            -maes -mavx2 -mbmi2 -madx)
    endif()

    set(_SQISIGN_OBJS
        ${_SQISIGN_OBJS}
        $<TARGET_OBJECTS:sqisign_r2_${BACKEND}_generic>
        PARENT_SCOPE)
endfunction()

function(_sqisign_add_level BACKEND ROOT LVL)
    if(LVL EQUAL 1)
        set(_precomp "src/precomp/ref/lvl1")
        set(_gf_ref_specific "src/gf/ref/lvl1/fp_p5248_64.c")
        set(_gf_bw_specific
            "src/gf/broadwell/lvl1/gf5248.c"
            "src/gf/broadwell/lvl1/fp_asm.S")
    elseif(LVL EQUAL 3)
        set(_precomp "src/precomp/ref/lvl3")
        set(_gf_ref_specific "src/gf/ref/lvl3/fp_p65376_64.c")
        set(_gf_bw_specific
            "src/gf/broadwell/lvl3/gf65376.c"
            "src/gf/broadwell/lvl3/fp_asm.S")
    elseif(LVL EQUAL 5)
        set(_precomp "src/precomp/ref/lvl5")
        set(_gf_ref_specific "src/gf/ref/lvl5/fp_p27500_64.c")
        set(_gf_bw_specific
            "src/gf/broadwell/lvl5/gf27500.c"
            "src/gf/broadwell/lvl5/fp_asm.S")
    else()
        message(FATAL_ERROR "Unsupported SQIsign level ${LVL}")
    endif()

    set(_precomp_srcs
        "${_precomp}/ec_params.c"
        "${_precomp}/e0_basis.c"
        "${_precomp}/hd_splitting_transforms.c"
        "${_precomp}/torsion_constants.c"
        "${_precomp}/quaternion_data.c"
        "${_precomp}/endomorphism_action.c"
    )

    set(_ec_srcs
        src/ec/ref/lvlx/ec.c
        src/ec/ref/lvlx/ec_jac.c
        src/ec/ref/lvlx/xisog.c
        src/ec/ref/lvlx/xeval.c
        src/ec/ref/lvlx/isog_chains.c
        src/ec/ref/lvlx/basis.c
        src/ec/ref/lvlx/biextension.c
    )

    set(_hd_srcs
        src/hd/ref/lvlx/hd.c
        src/hd/ref/lvlx/theta_structure.c
        src/hd/ref/lvlx/theta_isogenies.c
    )

    set(_verify_srcs
        src/verification/ref/lvlx/common.c
        src/verification/ref/lvlx/encode_verification.c
        src/verification/ref/lvlx/verify.c
    )

    set(_id2iso_srcs
        src/id2iso/ref/lvlx/id2iso.c
        src/id2iso/ref/lvlx/dim2id2iso.c
    )

    set(_signature_srcs
        src/signature/ref/lvlx/encode_signature.c
        src/signature/ref/lvlx/keygen.c
        src/signature/ref/lvlx/sign.c
    )

    if(BACKEND STREQUAL "ref")
        set(_gf_srcs
            ${_gf_ref_specific}
            src/gf/ref/lvlx/fp.c
            src/gf/ref/lvlx/fp2.c)
        set(_defs
            SQISIGN_BUILD_TYPE_REF
            SQISIGN_GF_IMPL_REF
            SQISIGN_VARIANT=lvl${LVL}
            gen=refgen
            ENABLE_SIGN
            RANDOMBYTES_SYSTEM)
    else()
        set(_gf_srcs
            ${_gf_bw_specific}
            src/gf/broadwell/lvl${LVL}/fp.c
            src/gf/broadwell/lvlx/fp2.c)
        set(_defs
            SQISIGN_BUILD_TYPE_BROADWELL
            SQISIGN_GF_IMPL_BROADWELL
            SQISIGN_VARIANT=lvl${LVL}
            gen=broadwellgen
            ENABLE_SIGN
            RANDOMBYTES_AES_NI)
    endif()

    set(_rel
        ${_precomp_srcs}
        ${_gf_srcs}
        ${_ec_srcs}
        ${_hd_srcs}
        ${_verify_srcs}
        ${_id2iso_srcs}
        ${_signature_srcs}
        src/sqisign.c
        src/nistapi/lvl${LVL}/api.c
    )
    _sqisign_abs(_srcs "${ROOT}" ${_rel})
    _sqisign_common_includes(_incs "${ROOT}")

    list(APPEND _incs
        "${ROOT}/${_precomp}/include"
        "${ROOT}/src/gf/ref/lvl${LVL}/include"
        "${ROOT}/src/gf/broadwell/lvl${LVL}/include"
        "${ROOT}/src/nistapi/lvl${LVL}"
    )

    add_library(sqisign_r2_${BACKEND}_lvl${LVL} OBJECT ${_srcs})
    target_include_directories(sqisign_r2_${BACKEND}_lvl${LVL} PRIVATE ${_incs})
    target_compile_definitions(sqisign_r2_${BACKEND}_lvl${LVL} PRIVATE ${_defs})
    target_compile_options(sqisign_r2_${BACKEND}_lvl${LVL} PRIVATE -O3 -fno-strict-aliasing)

    if(BACKEND STREQUAL "broadwell")
        target_compile_options(sqisign_r2_${BACKEND}_lvl${LVL} PRIVATE
            -maes -mavx2 -mbmi2 -madx)
    endif()

    set(_SQISIGN_OBJS
        ${_SQISIGN_OBJS}
        $<TARGET_OBJECTS:sqisign_r2_${BACKEND}_lvl${LVL}>
        PARENT_SCOPE)
endfunction()

set(_SQISIGN_REF_ROOT "${CMAKE_CURRENT_LIST_DIR}/round2_ref")
set(_SQISIGN_BW_ROOT  "${CMAKE_CURRENT_LIST_DIR}/round2_broadwell")

_sqisign_add_generic(ref       "${_SQISIGN_REF_ROOT}")
_sqisign_add_generic(broadwell "${_SQISIGN_BW_ROOT}")

foreach(_lvl 1 3 5)
    _sqisign_add_level(ref       "${_SQISIGN_REF_ROOT}" ${_lvl})
    _sqisign_add_level(broadwell "${_SQISIGN_BW_ROOT}"  ${_lvl})
endforeach()

# liboqs wrapper layer.
add_library(sqisign_r2_wrappers OBJECT
    sig_sqisign_lvl1_ref.c
    sig_sqisign_lvl1_broadwell.c
    sig_sqisign_lvl3_ref.c
    sig_sqisign_lvl3_broadwell.c
    sig_sqisign_lvl5_ref.c
    sig_sqisign_lvl5_broadwell.c
)
target_include_directories(sqisign_r2_wrappers PRIVATE
    "${PROJECT_SOURCE_DIR}/src"
    "${PROJECT_BINARY_DIR}/include")
set(_SQISIGN_OBJS
    ${_SQISIGN_OBJS}
    $<TARGET_OBJECTS:sqisign_r2_wrappers>)

set(SQISIGN_OBJS ${_SQISIGN_OBJS} PARENT_SCOPE)
set(SQISIGN_LIBS ${SQISIGN_GMP_LIBRARY} m PARENT_SCOPE)
