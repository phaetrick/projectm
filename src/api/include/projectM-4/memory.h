/**
 * @file memory.h
 * @copyright 2003-2025 projectM Team
 * @brief Memory allocation/deallocation helpers.
 * @since 4.0.0
 *
 * projectM -- Milkdrop-esque visualisation SDK
 * Copyright (C)2003-2024 projectM Team
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 * See 'LICENSE.txt' included within this release
 *
 */

#pragma once

#include "projectM-4/types.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Allocates memory for a string and returns the pointer.
 *
 * To free the allocated memory, call projectm_free_string(). Do not use free()!
 *
 * @return A pointer to a zero-initialized memory area.
 * @since 4.0.0
 */
PROJECTM_EXPORT char* projectm_alloc_string(unsigned int length);

/**
 * @brief Frees the memory of an allocated string.
 *
 * <p>Frees the memory allocated by a call to projectm_alloc_string() or any
 * (const) char* pointers returned by a projectM API call.</p>
 *
 * <p>Do not use free() to delete the pointer!</p>
 *
 * @param str A pointer returned by projectm_alloc_string().
 * @since 4.0.0
 */
PROJECTM_EXPORT void projectm_free_string(const char* str);

/** Allocation callbacks used by projectM's C API and pooled internal buffers. */
typedef void* (*projectm_malloc_fn)(size_t size);
typedef void* (*projectm_realloc_fn)(void* ptr, size_t size);
typedef void (*projectm_free_fn)(void* ptr);

/**
 * @brief Installs custom memory allocation functions.
 *
 * The callbacks must be thread-safe and remain valid until replaced. They are
 * also forwarded to projectM-eval. Passing NULL for all callbacks restores the
 * system allocator.
 */
PROJECTM_EXPORT void projectm_set_memory_functions(projectm_malloc_fn malloc_fn,
                                                   projectm_realloc_fn realloc_fn,
                                                   projectm_free_fn free_fn);

PROJECTM_EXPORT void* projectm_malloc(size_t size);
PROJECTM_EXPORT void* projectm_calloc(size_t count, size_t size);
PROJECTM_EXPORT void* projectm_realloc(void* ptr, size_t size);
PROJECTM_EXPORT void projectm_free(void* ptr);

#ifdef __cplusplus
} // extern "C"
#endif
