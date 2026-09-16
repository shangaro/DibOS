#ifndef DIBOS_STRING_H
#define DIBOS_STRING_H

#include <dibos/types.h>

/* GCC emits calls to memcpy, memset, memmove and memcmp from ordinary C --
 * struct assignments, array initialisers, large comparisons -- even under
 * -ffreestanding and even when you never wrote the call. In a hosted build
 * libc supplies them. Here, we must. See wiki/concepts/freestanding-c.md.
 */
void  *memset(void *dst, int value, size_t n);
void  *memcpy(void *restrict dst, const void *restrict src, size_t n);
void  *memmove(void *dst, const void *src, size_t n);
int    memcmp(const void *a, const void *b, size_t n);
size_t strlen(const char *s);

#endif /* DIBOS_STRING_H */
