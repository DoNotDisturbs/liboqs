# SPDX-License-Identifier: MIT

if(NOT OQS_USE_OPENSSL)
    message(FATAL_ERROR "QR-UOV Round-2 AES builds require OQS_USE_OPENSSL=ON.")
endif()

set(QRUOV_UPSTREAM ${CMAKE_CURRENT_LIST_DIR}/qruov_round2_upstream)
set(QRUOV_REF_DIR ${QRUOV_UPSTREAM}/src/ref)
set(QRUOV_AVX2_DIR ${QRUOV_UPSTREAM}/src/avx2)

if(NOT EXISTS "${QRUOV_REF_DIR}/qruov.c")
    message(FATAL_ERROR "Missing QR-UOV Round-2 REF sources.")
endif()
if(NOT EXISTS "${QRUOV_AVX2_DIR}/matrix.c")
    message(FATAL_ERROR "Missing QR-UOV Round-2 AVX2 sources.")
endif()

set(QRUOV_NAMESPACE_SYMBOLS
    Fql_zero
    Fq_inv_table
    VECTOR_M_ADD
    VECTOR_M_SUB
    VECTOR_V_SUB
    VECTOR_V_dot_VECTOR_V
    VECTOR_M_dot_VECTOR_M
    VECTOR_V_MUL_SYMMETRIC_MATRIX_VxV
    MATRIX_TRANSPOSE_VxM
    VECTOR_V_MUL_MATRIX_VxM
    MATRIX_MxV_MUL_SYMMETRIC_MATRIX_VxV
    MATRIX_MUL_MxV_VxM
    MATRIX_ADD_MxM
    MATRIX_MUL_ADD_MxV_VxM
    MATRIX_SUB_MxV
    MGF_init
    MGF_update
    MGF_yield
    MGF_final
    MGF_CTX_copy
    EVP_DigestFinalXOF_BEGIN
    EVP_DigestFinalXOF_SQUEEZE
    EVP_DigestFinalXOF_END
    QRUOV_KeyGen
    QRUOV_Sign
    QRUOV_Verify
    store_QRUOV_P3
    restore_QRUOV_P3
    crypto_sign_keypair
    crypto_sign
    crypto_sign_open
    randombytes
    PRG_init_aes_ctr
    PRG_yield_aes_ctr
    PRG_final_aes_ctr
    PRG_copy_aes_ctr
    PRG_init_shake
    PRG_yield_shake
    PRG_final_shake
    PRG_copy_shake
    PRG_init_mgf
    PRG_yield_mgf
    PRG_final_mgf
    PRG_copy_mgf
    RejSampPRG_aes_ctr
    RejSampPRG_shake
    Expand_mu
    Hash
    ExpandVectorV
    ExpandMatrixVxM
    ExpandSymmetricMatrixVxV
    Expand_sk
    Expand_pk
    Expand_y
    Expand_sol
    echelon_form_init
    row_swap
    LU_decompose
    Fq_mxm_identity
    L_inverse
    consistent
    sample_a_solution
    pack_0
)

set(_QRUOV_OBJS "")

function(qruov_apply_namespace target prefix)
    foreach(sym IN LISTS QRUOV_NAMESPACE_SYMBOLS)
        target_compile_definitions(${target} PRIVATE "${sym}=${prefix}${sym}")
    endforeach()
endfunction()

function(add_qruov_backend target generated_dir source_dir wrapper use_avx2)
    add_library(${target} OBJECT
        ${source_dir}/Fql.c
        ${source_dir}/matrix.c
        ${source_dir}/mgf.c
        ${source_dir}/qruov.c
        ${source_dir}/sign.c
        ${wrapper}
    )

    target_include_directories(${target} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/${generated_dir}
        ${source_dir}
        ${QRUOV_REF_DIR}
        ${PROJECT_SOURCE_DIR}/src/common
        ${PROJECT_SOURCE_DIR}/src/common/pqclean_shims
    )

    target_compile_options(${target} PRIVATE
        -O3
        -fomit-frame-pointer
        -fwrapv
        -Wno-deprecated-declarations
        -Wno-unused-result
    )

    if(use_avx2)
        target_compile_options(${target} PRIVATE -mavx2)
    endif()

    qruov_apply_namespace(${target} "OQS_${target}_")

    set(_QRUOV_OBJS ${_QRUOV_OBJS} $<TARGET_OBJECTS:${target}> PARENT_SCOPE)
endfunction()

if(OQS_ENABLE_SIG_qruov1q31L3v165m60_refa)
    add_qruov_backend(
        qruov1q31L3v165m60_refa
        qruov1q31L3v165m60_refa
        ${QRUOV_REF_DIR}
        sig_qruov1q31L3v165m60_refa.c
        FALSE
    )
endif()

if(OQS_ENABLE_SIG_qruov1q31L3v165m60_avx2a)
    add_qruov_backend(
        qruov1q31L3v165m60_avx2a
        qruov1q31L3v165m60_avx2a
        ${QRUOV_AVX2_DIR}
        sig_qruov1q31L3v165m60_avx2a.c
        TRUE
    )
endif()

if(OQS_ENABLE_SIG_qruov3q31L3v246m87_refa)
    add_qruov_backend(
        qruov3q31L3v246m87_refa
        qruov3q31L3v246m87_refa
        ${QRUOV_REF_DIR}
        sig_qruov3q31L3v246m87_refa.c
        FALSE
    )
endif()

if(OQS_ENABLE_SIG_qruov3q31L3v246m87_avx2a)
    add_qruov_backend(
        qruov3q31L3v246m87_avx2a
        qruov3q31L3v246m87_avx2a
        ${QRUOV_AVX2_DIR}
        sig_qruov3q31L3v246m87_avx2a.c
        TRUE
    )
endif()

if(OQS_ENABLE_SIG_qruov5q31L3v324m114_refa)
    add_qruov_backend(
        qruov5q31L3v324m114_refa
        qruov5q31L3v324m114_refa
        ${QRUOV_REF_DIR}
        sig_qruov5q31L3v324m114_refa.c
        FALSE
    )
endif()

if(OQS_ENABLE_SIG_qruov5q31L3v324m114_avx2a)
    add_qruov_backend(
        qruov5q31L3v324m114_avx2a
        qruov5q31L3v324m114_avx2a
        ${QRUOV_AVX2_DIR}
        sig_qruov5q31L3v324m114_avx2a.c
        TRUE
    )
endif()

set(QRUOV_OBJS ${_QRUOV_OBJS} PARENT_SCOPE)
