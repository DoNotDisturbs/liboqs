# SPDX-License-Identifier: MIT

# MQOM v2.1.1 Round-2 GF16 short-r3/r5 integration.
# No upstream MQOM source file is patched or rewritten.
#
# Upstream pin:
#   mqom/mqom-v2
#   01af24ad01203ad08e84f71f59cfa47cbb574050


set(MQOM_SRC ${CMAKE_CURRENT_LIST_DIR}/mqom2_common)

if(NOT EXISTS "${MQOM_SRC}/crypto_sign.c")
    message(FATAL_ERROR
        "MQOM v2.1.1 sources not found in ${MQOM_SRC}. "
        "Use commit 01af24ad01203ad08e84f71f59cfa47cbb574050.")
endif()

set(MQOM_COMMON_SOURCES

        ${MQOM_SRC}/rijndael/rijndael_ref.c
        ${MQOM_SRC}/rijndael/rijndael_table.c
        ${MQOM_SRC}/rijndael/rijndael_aes_ni.c
        ${MQOM_SRC}/rijndael/rijndael_ct64.c
        ${MQOM_SRC}/rijndael/rijndael_external.c

        ${MQOM_SRC}/ggm_tree/ggm_tree.c
        ${MQOM_SRC}/ggm_tree/ggm_tree_incr_x1_base.c
        ${MQOM_SRC}/ggm_tree/ggm_tree_incr_x2.c
        ${MQOM_SRC}/ggm_tree/ggm_tree_incr_x4.c
        ${MQOM_SRC}/ggm_tree/ggm_tree_incr_x1_adv.c
        ${MQOM_SRC}/ggm_tree/ggm_tree_incr_batch.c

        ${MQOM_SRC}/blc/blc_default.c
        ${MQOM_SRC}/blc/blc_memopt.c
        ${MQOM_SRC}/blc/blc_memopt_x1.c
        ${MQOM_SRC}/blc/blc_memopt_x2.c
        ${MQOM_SRC}/blc/blc_memopt_x4.c

        ${MQOM_SRC}/piop/piop_default.c
        ${MQOM_SRC}/piop/piop_memopt.c
        ${MQOM_SRC}/piop/piop_bitslice.c

        ${MQOM_SRC}/xof.c
        ${MQOM_SRC}/prg.c
        ${MQOM_SRC}/expand_mq.c
        ${MQOM_SRC}/keygen.c
        ${MQOM_SRC}/sign.c
        ${MQOM_SRC}/sign_memopt.c
        ${MQOM_SRC}/crypto_sign.c

)

set(MQOM_COMMON_INCLUDE_DIRS
    ${MQOM_SRC}
    ${MQOM_SRC}/parameters
    ${MQOM_SRC}/rijndael
    ${MQOM_SRC}/ggm_tree
    ${MQOM_SRC}/blc
    ${MQOM_SRC}/piop
    ${MQOM_SRC}/fields
    ${MQOM_SRC}/fields_bitsliced
    ${PROJECT_SOURCE_DIR}/src/common/pqclean_shims
)

set(_MQOM_OBJS "")

function(add_mqom_round2_backend target wrapper security rounds impl)
    set(prefix "${target}_")

    add_library(${target} OBJECT
        ${MQOM_COMMON_SOURCES}
        ${wrapper}
    )

    target_include_directories(${target} PRIVATE ${MQOM_COMMON_INCLUDE_DIRS})

    target_compile_definitions(${target} PRIVATE
        MQOM2_FOR_LIBOQS
        MQOM2_PARAM_SECURITY=${security}
        MQOM2_PARAM_BASE_FIELD=4
        MQOM2_PARAM_TRADEOFF=1
        MQOM2_PARAM_NBROUNDS=${rounds}

        APPLY_NAMESPACE=${prefix}
        APPLY_PUBLIC_API_NAMESPACE=${prefix}

        USE_PRG_CACHE
        USE_PIOP_CACHE
        USE_XOF_X4
    )

    if("${impl}" STREQUAL "ref")
        target_compile_definitions(${target} PRIVATE
            FIELDS_REF
            RIJNDAEL_BITSLICE
        )
    elseif("${impl}" STREQUAL "avx2")
        target_compile_options(${target} PRIVATE
            -mavx2
            -maes
        )
    else()
        message(FATAL_ERROR "Unknown MQOM backend: ${impl}")
    endif()

    set(_MQOM_OBJS ${_MQOM_OBJS} $<TARGET_OBJECTS:${target}> PARENT_SCOPE)
endfunction()


if(OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r3_ref)
    add_mqom_round2_backend(
        mqom2_cat1_gf16_short_r3_ref
        sig_mqom2_cat1_gf16_short_r3_ref.c
        128
        3
        ref
    )
endif()

if(OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r3_avx2)
    add_mqom_round2_backend(
        mqom2_cat1_gf16_short_r3_avx2
        sig_mqom2_cat1_gf16_short_r3_avx2.c
        128
        3
        avx2
    )
endif()

if(OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r5_ref)
    add_mqom_round2_backend(
        mqom2_cat1_gf16_short_r5_ref
        sig_mqom2_cat1_gf16_short_r5_ref.c
        128
        5
        ref
    )
endif()

if(OQS_ENABLE_SIG_mqom2_cat1_gf16_short_r5_avx2)
    add_mqom_round2_backend(
        mqom2_cat1_gf16_short_r5_avx2
        sig_mqom2_cat1_gf16_short_r5_avx2.c
        128
        5
        avx2
    )
endif()

if(OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r3_ref)
    add_mqom_round2_backend(
        mqom2_cat3_gf16_short_r3_ref
        sig_mqom2_cat3_gf16_short_r3_ref.c
        192
        3
        ref
    )
endif()

if(OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r3_avx2)
    add_mqom_round2_backend(
        mqom2_cat3_gf16_short_r3_avx2
        sig_mqom2_cat3_gf16_short_r3_avx2.c
        192
        3
        avx2
    )
endif()

if(OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r5_ref)
    add_mqom_round2_backend(
        mqom2_cat3_gf16_short_r5_ref
        sig_mqom2_cat3_gf16_short_r5_ref.c
        192
        5
        ref
    )
endif()

if(OQS_ENABLE_SIG_mqom2_cat3_gf16_short_r5_avx2)
    add_mqom_round2_backend(
        mqom2_cat3_gf16_short_r5_avx2
        sig_mqom2_cat3_gf16_short_r5_avx2.c
        192
        5
        avx2
    )
endif()

if(OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r3_ref)
    add_mqom_round2_backend(
        mqom2_cat5_gf16_short_r3_ref
        sig_mqom2_cat5_gf16_short_r3_ref.c
        256
        3
        ref
    )
endif()

if(OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r3_avx2)
    add_mqom_round2_backend(
        mqom2_cat5_gf16_short_r3_avx2
        sig_mqom2_cat5_gf16_short_r3_avx2.c
        256
        3
        avx2
    )
endif()

if(OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r5_ref)
    add_mqom_round2_backend(
        mqom2_cat5_gf16_short_r5_ref
        sig_mqom2_cat5_gf16_short_r5_ref.c
        256
        5
        ref
    )
endif()

if(OQS_ENABLE_SIG_mqom2_cat5_gf16_short_r5_avx2)
    add_mqom_round2_backend(
        mqom2_cat5_gf16_short_r5_avx2
        sig_mqom2_cat5_gf16_short_r5_avx2.c
        256
        5
        avx2
    )
endif()

set(MQOM_OBJS ${_MQOM_OBJS} PARENT_SCOPE)
