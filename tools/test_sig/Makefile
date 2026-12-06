# SPDX-License-Identifier: MIT

CC ?= gcc
BUILD_DIR ?= ../../build
CFLAGS ?= -O2 -Wall -Wextra
CPPFLAGS += -I$(BUILD_DIR)/include
LDFLAGS += -L$(BUILD_DIR)/lib

# Link the same libcrypto liboqs was configured with (needed on macOS, where
# Homebrew/MacPorts OpenSSL is not on the default linker path). Falls back to
# plain -lcrypto, and links nothing extra when liboqs was built without OpenSSL.
OQS_CMAKE_CACHE := $(BUILD_DIR)/CMakeCache.txt
OQS_USE_OPENSSL := $(shell sed -n 's/^OQS_USE_OPENSSL:[A-Z]*=//p' $(OQS_CMAKE_CACHE) 2>/dev/null)
OPENSSL_CRYPTO_LIB := $(shell sed -n 's/^OPENSSL_CRYPTO_LIBRARY:[A-Z]*=//p' $(OQS_CMAKE_CACHE) 2>/dev/null)
ifeq ($(OQS_USE_OPENSSL),OFF)
CRYPTO_LIBS :=
else ifneq ($(OPENSSL_CRYPTO_LIB),)
CRYPTO_LIBS := $(OPENSSL_CRYPTO_LIB)
else
CRYPTO_LIBS := -lcrypto
endif

LDLIBS += -loqs $(CRYPTO_LIBS) -lm -lpthread

.PHONY: all clean test_sig
all: test_sig

test_sig: test_sig.c
	$(CC) $(CPPFLAGS) $(CFLAGS) test_sig.c $(LDFLAGS) $(LDLIBS) -o test_sig

clean:
	rm -f test_sig
