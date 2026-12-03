// SPDX-License-Identifier: MIT

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <oqs/oqs.h>

#define GUARD_LEN 32

static bool check_guards(const uint8_t *buf, size_t len, const uint8_t guard[GUARD_LEN], const char *label) {
	if (memcmp(buf - GUARD_LEN, guard, GUARD_LEN) != 0) {
		fprintf(stderr, "ERROR: Buffer underrun detected in %s\n", label);
		return false;
	}
	if (memcmp(buf + len, guard, GUARD_LEN) != 0) {
		fprintf(stderr, "ERROR: Buffer overrun detected in %s\n", label);
		return false;
	}
	return true;
}

static uint8_t *alloc_guarded(size_t len, const uint8_t guard[GUARD_LEN]) {
	uint8_t *raw = OQS_MEM_malloc(len + 2 * GUARD_LEN);
	if (raw == NULL) {
		return NULL;
	}
	memcpy(raw, guard, GUARD_LEN);
	memcpy(raw + GUARD_LEN + len, guard, GUARD_LEN);
	return raw + GUARD_LEN;
}

static void free_guarded_insecure(uint8_t *buf) {
	if (buf != NULL) {
		OQS_MEM_insecure_free(buf - GUARD_LEN);
	}
}

static void free_guarded_secure(uint8_t *buf, size_t len) {
	if (buf != NULL) {
		OQS_MEM_secure_free(buf - GUARD_LEN, len + 2 * GUARD_LEN);
	}
}

static int test_algorithm(const char *alg, bool verbose) {
	int exit_code = EXIT_FAILURE;
	OQS_SIG *sig = NULL;
	uint8_t *public_key = NULL;
	uint8_t *secret_key = NULL;
	uint8_t *signature = NULL;
	uint8_t *large_message = NULL;
	size_t secret_key_len = 0;
	uint8_t guard[GUARD_LEN];

	OQS_randombytes(guard, sizeof(guard));

	sig = OQS_SIG_new(alg);
	if (sig == NULL) {
		fprintf(stderr, "ERROR: Signature algorithm '%s' not enabled or unknown\n", alg);
		goto cleanup;
	}

	secret_key_len = sig->length_secret_key;

	if (verbose) {
		printf("Using algorithm: %s\n", sig->method_name);
		printf("Version: %s\n", sig->alg_version);
		printf("Public key length: %zu bytes\n", sig->length_public_key);
		printf("Secret key length: %zu bytes\n", sig->length_secret_key);
		printf("Maximum signature length: %zu bytes\n", sig->length_signature);
	}

	public_key = alloc_guarded(sig->length_public_key, guard);
	secret_key = alloc_guarded(sig->length_secret_key, guard);
	signature = alloc_guarded(sig->length_signature, guard);
	if (public_key == NULL || secret_key == NULL || signature == NULL) {
		fprintf(stderr, "ERROR: Memory allocation failed for %s\n", alg);
		goto cleanup;
	}

	OQS_STATUS rc = OQS_SIG_keypair(sig, public_key, secret_key);
	if (rc != OQS_SUCCESS) {
		fprintf(stderr, "ERROR: Key generation failed for %s\n", alg);
		goto cleanup;
	}
	if (!check_guards(public_key, sig->length_public_key, guard, "public_key") ||
	        !check_guards(secret_key, sig->length_secret_key, guard, "secret_key")) {
		goto cleanup;
	}
	if (verbose) {
		printf("Keys generated successfully!\n");
	}

	bool is_extmu = (strstr(alg, "-extmu") != NULL);
	const char *small_message = "Hello Quantum World!";
	uint8_t extmu_msg[64];
	const uint8_t *msg1 = NULL;
	size_t msg1_len = 0;

	if (is_extmu) {
		OQS_randombytes(extmu_msg, sizeof(extmu_msg));
		msg1 = extmu_msg;
		msg1_len = sizeof(extmu_msg);
	} else {
		msg1 = (const uint8_t *)small_message;
		msg1_len = strlen(small_message);
	}

	size_t signature_len_small = 0;
	rc = OQS_SIG_sign(sig, signature, &signature_len_small, msg1, msg1_len, secret_key);
	if (rc != OQS_SUCCESS) {
		fprintf(stderr, "ERROR: Signing small message failed for %s\n", alg);
		goto cleanup;
	}
	if (signature_len_small == 0 || signature_len_small > sig->length_signature) {
		fprintf(stderr, "ERROR: Invalid signature length %zu (max %zu) for %s\n",
		        signature_len_small, sig->length_signature, alg);
		goto cleanup;
	}
	if (!check_guards(signature, sig->length_signature, guard, "signature")) {
		goto cleanup;
	}
	if (verbose) {
		printf("Signature length (small message, %zu bytes): %zu bytes\n", msg1_len, signature_len_small);
	}

	rc = OQS_SIG_verify(sig, msg1, msg1_len, signature, signature_len_small, public_key);
	if (rc != OQS_SUCCESS) {
		fprintf(stderr, "ERROR: Signature verification failed for small message (%s)\n", alg);
		goto cleanup;
	}
	if (verbose) {
		printf("Small message signature verified successfully!\n");
	}

	// Negative test: flip a bit in the signature and verify it is rejected
	signature[0] ^= 0x01;
	rc = OQS_SIG_verify(sig, msg1, msg1_len, signature, signature_len_small, public_key);
	signature[0] ^= 0x01;
	if (rc == OQS_SUCCESS) {
		fprintf(stderr, "ERROR: Modified signature unexpectedly verified for %s\n", alg);
		goto cleanup;
	}

	if (!is_extmu) {
		const size_t repeats = 256;
		size_t small_len = strlen(small_message);
		size_t large_message_len = small_len * repeats;
		large_message = OQS_MEM_malloc(large_message_len);
		if (large_message == NULL) {
			fprintf(stderr, "ERROR: Memory allocation failed for large message (%s)\n", alg);
			goto cleanup;
		}
		for (size_t i = 0; i < repeats; ++i) {
			memcpy(large_message + i * small_len, small_message, small_len);
		}

		size_t signature_len_large = 0;
		rc = OQS_SIG_sign(sig, signature, &signature_len_large, large_message, large_message_len, secret_key);
		if (rc != OQS_SUCCESS) {
			fprintf(stderr, "ERROR: Signing large message failed for %s\n", alg);
			goto cleanup;
		}
		if (signature_len_large == 0 || signature_len_large > sig->length_signature) {
			fprintf(stderr, "ERROR: Invalid large-message signature length %zu (max %zu) for %s\n",
			        signature_len_large, sig->length_signature, alg);
			goto cleanup;
		}
		if (!check_guards(signature, sig->length_signature, guard, "signature (large)")) {
			goto cleanup;
		}

		rc = OQS_SIG_verify(sig, large_message, large_message_len, signature, signature_len_large, public_key);
		if (rc != OQS_SUCCESS) {
			fprintf(stderr, "ERROR: Signature verification failed for large message (%s)\n", alg);
			goto cleanup;
		}
		if (verbose) {
			printf("Signature length (large message, %zu bytes): %zu bytes\n", large_message_len, signature_len_large);
			printf("Large message signature verified successfully!\n");
			if (signature_len_large == signature_len_small) {
				printf("Signature length is consistent across message sizes (%zu bytes).\n", signature_len_small);
			} else {
				printf("Note: Variable signature length (%zu vs %zu bytes, max %zu bytes).\n",
				       signature_len_small, signature_len_large, sig->length_signature);
			}
		}
	}

	if (!verbose) {
		printf("[PASS] %-36s pk=%-8zu sk=%-8zu sig=%-8zu (max=%zu)\n",
		       sig->method_name, sig->length_public_key, sig->length_secret_key,
		       signature_len_small, sig->length_signature);
	}

	exit_code = EXIT_SUCCESS;

cleanup:
	free_guarded_secure(secret_key, secret_key_len);
	free_guarded_insecure(public_key);
	free_guarded_insecure(signature);
	OQS_MEM_insecure_free(large_message);
	OQS_SIG_free(sig);
	return exit_code;
}

static void list_algorithms(void) {
	size_t count = OQS_SIG_alg_count();
	printf("%-36s %-8s %10s %10s %10s\n", "Algorithm", "Enabled", "PK (B)", "SK (B)", "Sig (B)");
	for (size_t i = 0; i < count; ++i) {
		const char *alg = OQS_SIG_alg_identifier(i);
		if (OQS_SIG_alg_is_enabled(alg)) {
			OQS_SIG *sig = OQS_SIG_new(alg);
			if (sig != NULL) {
				printf("%-36s %-8s %10zu %10zu %10zu\n",
				       alg, "yes", sig->length_public_key, sig->length_secret_key, sig->length_signature);
				OQS_SIG_free(sig);
			}
		} else {
			printf("%-36s %-8s %10s %10s %10s\n", alg, "no", "-", "-", "-");
		}
	}
}

int main(int argc, char *argv[]) {
	int exit_code = EXIT_FAILURE;

	OQS_init();

#ifdef ALGORITHM
	exit_code = test_algorithm(ALGORITHM, true);
#else
	if (argc < 2) {
		printf("Usage: %s <algorithm> | --all | --list\n", argv[0]);
		goto done;
	}

	if (strcmp(argv[1], "--list") == 0) {
		list_algorithms();
		exit_code = EXIT_SUCCESS;
		goto done;
	}

	if (strcmp(argv[1], "--all") == 0) {
		size_t count = OQS_SIG_alg_count();
		size_t passed = 0;
		size_t failed = 0;
		size_t skipped = 0;
		for (size_t i = 0; i < count; ++i) {
			const char *alg = OQS_SIG_alg_identifier(i);
			if (!OQS_SIG_alg_is_enabled(alg)) {
				skipped++;
				continue;
			}
			if (test_algorithm(alg, false) == EXIT_SUCCESS) {
				passed++;
			} else {
				fprintf(stderr, "[FAIL] %s\n", alg);
				failed++;
			}
		}
		printf("\nSummary: %zu passed, %zu failed, %zu disabled\n", passed, failed, skipped);
		exit_code = (failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
		goto done;
	}

	exit_code = test_algorithm(argv[1], true);
#endif

done:
	OQS_destroy();
	return exit_code;
}
