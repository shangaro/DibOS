#include <dibos/string.h>

/* Deliberately simple byte-at-a-time implementations. Correctness first;
 * a word-at-a-time version is a worthwhile exercise once Phase 3 makes
 * memcpy throughput actually matter. */

void *memset(void *dst, int value, size_t n)
{
    u8 *p = (u8 *)dst;
    while (n--) {
        *p++ = (u8)value;
    }
    return dst;
}

void *memcpy(void *restrict dst, const void *restrict src, size_t n)
{
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    while (n--) {
        *d++ = *s++;
    }
    return dst;
}

void *memmove(void *dst, const void *src, size_t n)
{
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;

    /* Overlapping regions: copying forward would overwrite source bytes that
     * have not been read yet, so copy backward when dst is inside src. */
    if (d < s) {
        while (n--) {
            *d++ = *s++;
        }
    } else {
        d += n;
        s += n;
        while (n--) {
            *--d = *--s;
        }
    }
    return dst;
}

int memcmp(const void *a, const void *b, size_t n)
{
    const u8 *x = (const u8 *)a;
    const u8 *y = (const u8 *)b;
    while (n--) {
        if (*x != *y) {
            return (int)*x - (int)*y;
        }
        x++;
        y++;
    }
    return 0;
}

size_t strlen(const char *s)
{
    const char *p = s;
    while (*p) {
        p++;
    }
    return (size_t)(p - s);
}
