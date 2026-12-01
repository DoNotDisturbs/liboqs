// SPDX-License-Identifier: MIT
//
// liboqs adapter for FAEST-EM-256f: maps the FAEST API (faest_em_256f.h) to the
// detached NIST-style signature API expected by liboqs.

#include <stddef.h>
#include <stdint.h>

#include "faest_em_256f.h"

int faest_em_256f_oqs_keypair(uint8_t *pk, uint8_t *sk) {
	return faest_em_256f_keygen(pk, sk);
}

int faest_em_256f_oqs_signature(uint8_t *sig, size_t *siglen, const uint8_t *m, size_t mlen, const uint8_t *sk) {
	*siglen = FAEST_EM_256F_SIGNATURE_SIZE;
	return faest_em_256f_sign(sk, m, mlen, sig, siglen);
}

int faest_em_256f_oqs_verify(const uint8_t *sig, size_t siglen, const uint8_t *m, size_t mlen, const uint8_t *pk) {
	if (siglen != FAEST_EM_256F_SIGNATURE_SIZE) {
		return -1;
	}
	return faest_em_256f_verify(pk, m, mlen, sig, siglen);
}
