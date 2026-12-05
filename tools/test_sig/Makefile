# SPDX-License-Identifier: MIT

CC ?= gcc
BUILD_DIR ?= ../../build
CFLAGS ?= -O2 -Wall -Wextra
CPPFLAGS += -I$(BUILD_DIR)/include
LDFLAGS += -L$(BUILD_DIR)/lib
LDLIBS += -loqs -lcrypto -lm -lpthread

.PHONY: all clean test_sig
all: test_sig

test_sig: test_sig.c
	$(CC) $(CPPFLAGS) $(CFLAGS) test_sig.c $(LDFLAGS) $(LDLIBS) -o test_sig

clean:
	rm -f test_sig
