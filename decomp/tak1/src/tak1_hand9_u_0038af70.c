/* Derived from newlib stdlib mallocr.c (_calloc_r), which is Doug Lea's malloc 2.6 (public domain) with newlib's
 * changes, reconstructed from the retail binary. Altered source version: not the original newlib source.
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_003857f0(void *reent, u32 bytes);       /* malloc */
extern void *av1_fn_00380e38(void *dst, s32 value, u32 n); /* memset */

#define CHUNK_SIZE(mem) (((u32 *)(mem))[-1] & ~3U)

/* Small blocks are always 4 * (odd number) bytes: 5, 7 or 9 words, or 3. */
#define CLEAR(mem, n)                    \
    do {                                 \
        u32 size = (n);                  \
        if (size <= 9 * sizeof(u32)) {   \
            u32 *p = (u32 *)(mem);       \
            if (size >= 5 * sizeof(u32)) { \
                *p++ = 0;                \
                *p++ = 0;                \
                if (size >= 7 * sizeof(u32)) { \
                    *p++ = 0;            \
                    *p++ = 0;            \
                    if (size >= 9 * sizeof(u32)) { \
                        *p++ = 0;        \
                        *p++ = 0;        \
                    }                    \
                }                        \
            }                            \
            *p++ = 0;                    \
            *p++ = 0;                    \
            *p = 0;                      \
        } else {                         \
            av1_fn_00380e38(mem, 0, size); \
        }                                \
    } while (0)

/* Allocates count items of the given size, all zero. */
void *func_0038AF70(void *reent, u32 count, u32 item_size) {
    void *mem = av1_fn_003857f0(reent, count * item_size);

    if (mem == 0) {
        return 0;
    } else {
        u32 chunk_size = CHUNK_SIZE(mem);
        CLEAR(mem, chunk_size - sizeof(u32));
        return mem;
    }
}
