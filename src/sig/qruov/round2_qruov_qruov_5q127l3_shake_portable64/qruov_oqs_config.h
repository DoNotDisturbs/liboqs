// SPDX-License-Identifier: MIT
//
// liboqs integration of the QR-UOV Round-2 implementations.
// Force-included (-include qruov_oqs_config.h) into every QR-UOV translation unit.
// liboqs builds every parameter set / PRG variant (AES or SHAKE) separately for each
// implementation (ref, portable64, avx2, avx512), so every global symbol is prefixed
// with QRUOV_OQS_NS_PREFIX (qruov_<impl>_<scheme>_, set by the META compile options).

#ifndef QRUOV_OQS_CONFIG_H
#define QRUOV_OQS_CONFIG_H

#if !defined(QRUOV_OQS_NS_PREFIX) || !defined(QRUOV_OQS_API_PREFIX)
#error "QRUOV_OQS_NS_PREFIX and QRUOV_OQS_API_PREFIX must be defined"
#endif
#define QRUOV_OQS_PASTE_(a, b) a##b
#define QRUOV_OQS_PASTE(a, b) QRUOV_OQS_PASTE_(a, b)
#define QRUOV_OQS_NS(s) QRUOV_OQS_PASTE(QRUOV_OQS_NS_PREFIX, s)

/* namespacing (generated from the global symbols of the QR-UOV objects) */
#define Fq_inv_table QRUOV_OQS_NS(Fq_inv_table)
/* Fql_zero / Fql_acc_zero are global objects, except in the Fql.h shared by the
   portable64, avx2 and avx512 implementations for L = 3, which defines them as macros */
#if !(QRUOV_L == 3 && !defined(QRUOV_OQS_IMPL_REF))
#define Fql_acc_zero QRUOV_OQS_NS(Fql_acc_zero)
#define Fql_zero QRUOV_OQS_NS(Fql_zero)
#endif
#define MATRIX_ADD_MxM QRUOV_OQS_NS(MATRIX_ADD_MxM)
#define MATRIX_MUL_ADD_MxV_VxM QRUOV_OQS_NS(MATRIX_MUL_ADD_MxV_VxM)
#define MATRIX_MUL_MxV_VxM QRUOV_OQS_NS(MATRIX_MUL_MxV_VxM)
#define MATRIX_MUL_MxV_VxV QRUOV_OQS_NS(MATRIX_MUL_MxV_VxV)
#define MATRIX_MxV_MUL_SYMMETRIC_MATRIX_VxV QRUOV_OQS_NS(MATRIX_MxV_MUL_SYMMETRIC_MATRIX_VxV)
#define MATRIX_SUB_MxV QRUOV_OQS_NS(MATRIX_SUB_MxV)
#define MATRIX_TRANSPOSE_VxM QRUOV_OQS_NS(MATRIX_TRANSPOSE_VxM)
#define MGF_CTX_copy QRUOV_OQS_NS(MGF_CTX_copy)
#define MGF_final QRUOV_OQS_NS(MGF_final)
#define MGF_init QRUOV_OQS_NS(MGF_init)
#define MGF_update QRUOV_OQS_NS(MGF_update)
#define MGF_yield QRUOV_OQS_NS(MGF_yield)
#define QRUOV_KeyGen QRUOV_OQS_NS(QRUOV_KeyGen)
#define QRUOV_Sign QRUOV_OQS_NS(QRUOV_Sign)
#define QRUOV_Verify QRUOV_OQS_NS(QRUOV_Verify)
#define SIG_GEN QRUOV_OQS_NS(SIG_GEN)
#define VECTOR_M_ADD QRUOV_OQS_NS(VECTOR_M_ADD)
#define VECTOR_M_SUB QRUOV_OQS_NS(VECTOR_M_SUB)
#define VECTOR_M_dot_VECTOR_M QRUOV_OQS_NS(VECTOR_M_dot_VECTOR_M)
#define VECTOR_V_MUL_MATRIX_VxM QRUOV_OQS_NS(VECTOR_V_MUL_MATRIX_VxM)
#define VECTOR_V_MUL_MATRIX_VxV QRUOV_OQS_NS(VECTOR_V_MUL_MATRIX_VxV)
#define VECTOR_V_MUL_SYMMETRIC_MATRIX_VxV QRUOV_OQS_NS(VECTOR_V_MUL_SYMMETRIC_MATRIX_VxV)
#define VECTOR_V_SUB QRUOV_OQS_NS(VECTOR_V_SUB)
#define VECTOR_V_dot_VECTOR_V QRUOV_OQS_NS(VECTOR_V_dot_VECTOR_V)
#define VERIFY_i QRUOV_OQS_NS(VERIFY_i)
#define restore_QRUOV_P3 QRUOV_OQS_NS(restore_QRUOV_P3)
#define store_QRUOV_P3 QRUOV_OQS_NS(store_QRUOV_P3)
#endif /* QRUOV_OQS_CONFIG_H */
