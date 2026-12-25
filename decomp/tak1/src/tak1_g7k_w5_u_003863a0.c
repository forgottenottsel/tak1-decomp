#include "ps2_types.h"

extern void func_00383618(s32 a0);
extern void func_00383678(s32 a0);
extern u8 *func_003857f0(s32 a0, u32 a1);
extern void func_00385f38(s32 a0, u8 *a1);
extern s32 func_00392300(u8 *a0, u64 a1);

void *func_003863A0(s32 a0, u32 alignment, u32 bytes) {
    u32 nb;
    u8 *m;
    u8 *p;
    u8 *brk;
    u32 size;
    s64 excess;

    if (alignment <= 16) {
        return func_003857f0(a0, bytes);
    }

    if (alignment < 16) {
        alignment = 16;
    }

    if (bytes + 19 >= 31) {
        nb = (bytes + 19) & ~15u;
    } else {
        nb = 16;
    }

    m = func_003857f0(a0, nb + alignment + 16);
    if (m == 0) {
        return 0;
    }

    p = m - 8;
    func_00383618(a0);
    if (func_00392300(m, (u64)alignment) != 0) {
        u8 *aligned_p;
        u32 leadsize;
        u32 newsize;

#if defined(__GNUC__) && (__GNUC__ < 3) && !defined(__clang__)
        brk = (u8 *)(((u32)m + alignment - 1) & (u32)(-(s32)alignment));
#else
        brk = (u8 *)(((uintptr_t)m + alignment - 1) & ~(uintptr_t)(alignment - 1));
#endif
        aligned_p = brk - 8;
        if ((s32)(aligned_p - p) < 16) {
            aligned_p += alignment;
        }
        leadsize = (u32)(aligned_p - p);
        newsize = (*(u32 *)(p + 4) & ~3u) - leadsize;
        *(u32 *)(aligned_p + 4) = newsize | 1u;
        *(u32 *)(aligned_p + newsize + 4) |= 1u;
        *(u32 *)(p + 4) = (*(u32 *)(p + 4) & 1u) | leadsize;
        func_00385f38(a0, m);
        p = aligned_p;
    }

    size = *(u32 *)(p + 4) & ~3u;
    if (size < nb) {
        excess = -(s64)(nb - size);
    } else {
        excess = (s64)(size - nb);
    }

    if (excess >= 16) {
        *(u32 *)(p + nb + 4) = (u32)(excess | 1);
        *(u32 *)(p + 4) = (*(u32 *)(p + 4) & 1u) | nb;
        func_00385f38(a0, p + nb + 8);
    }

    func_00383678(a0);
    return p + 8;
}
