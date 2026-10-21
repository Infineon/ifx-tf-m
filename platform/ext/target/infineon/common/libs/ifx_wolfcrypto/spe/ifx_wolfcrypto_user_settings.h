/*
 * (c) 2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef IFX_WOLFCRYPTO_USER_SETTINGS_H
#define IFX_WOLFCRYPTO_USER_SETTINGS_H

#include <stddef.h>

#include "mbedtls/platform.h"

#define ifx_wolfcrypto_malloc(size) mbedtls_calloc(1U, (size))
#define ifx_wolfcrypto_free(ptr) mbedtls_free(ptr)

#define XMALLOC_OVERRIDE
#define XMALLOC(size, heap, type) \
    ((void)(heap), (void)(type), mbedtls_calloc(1U, (size)))
#define XFREE(ptr, heap, type) do { \
    (void)(heap); \
    (void)(type); \
    mbedtls_free(ptr); \
} while (0)
#define XREALLOC(ptr, size, heap, type) \
    ((void)(ptr), (void)(size), (void)(heap), (void)(type), NULL)

#endif /* IFX_WOLFCRYPTO_USER_SETTINGS_H */
