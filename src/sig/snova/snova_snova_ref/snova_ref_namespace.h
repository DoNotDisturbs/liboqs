// SPDX-License-Identifier: MIT
//
// liboqs integration: namespacing for the SNOVA reference implementation
// (src/snova_ref.c), whose file-scope globals are not wrapped in SNOVA_NAMESPACE.
// Force-included (-include snova_ref_namespace.h) when building the "ref"
// implementation, so that the reference code of all parameter sets can be linked
// into one library. SNOVA_NAMESPACE is defined in snova.h.

#ifndef SNOVA_REF_NAMESPACE_H
#define SNOVA_REF_NAMESPACE_H

#define fixed_abq SNOVA_NAMESPACE(fixed_abq)
#define gf_S SNOVA_NAMESPACE(gf_S)
#define gf_addtab SNOVA_NAMESPACE(gf_addtab)
#define gf_invtab SNOVA_NAMESPACE(gf_invtab)
#define gf_multtab SNOVA_NAMESPACE(gf_multtab)
#define expand_public SNOVA_NAMESPACE(expand_public)

#endif
