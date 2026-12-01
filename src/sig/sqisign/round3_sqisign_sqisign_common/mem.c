// SPDX-License-Identifier: Apache-2.0
#include <oqs/common.h>

#include <mem.h>
#include <string.h>
#include <stdlib.h>

void
sqisign_secure_free(void *mem, size_t size)
{
    if (mem) {
        typedef void *(*memset_t)(void *, int, size_t);
        static volatile memset_t memset_func = memset;
        memset_func(mem, 0, size);
        OQS_MEM_insecure_free(mem);
    }
}
void
sqisign_secure_clear(void *mem, size_t size)
{
    typedef void *(*memset_t)(void *, int, size_t);
    static volatile memset_t memset_func = memset;
    memset_func(mem, 0, size);
}
