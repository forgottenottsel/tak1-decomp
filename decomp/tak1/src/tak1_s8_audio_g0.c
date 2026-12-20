#include "ps2_types.h"

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

void av1_s8as_ptr32_write(void *base, s32 off, const void *val);
void *av1_s8as_ptr32_read(const void *base, s32 off);

static inline s32 av1_s8as_rd_s32_ag0(const void *b, s32 o) {
    s32 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline f32 av1_s8as_rd_f32_ag0(const void *b, s32 o) {
    f32 v = 0.0f;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
#endif

/* Tak 1 (SLUS-20519) Sprint 8 Audio Unit (-G0):
 * ee-gcc-2.95.3-136 -O2 -G0 -fno-common -mno-check-zero-division
 */

extern s32 av1_s8as_00331578(void);
extern s32 av1_s8as_003436f0(void *p);
extern f32 av1_s8as_003451c8(void *p);
extern void av1_s8as_0028cfa0(void *p, s32 a1);

/* 0x00331600 (64 B): random mod n */
s32 av1_s8as_00331600(s32 n)
{
    if (n == 0) {
        return 0;
    }
    return av1_s8as_00331578() % n;
}

/* 0x003357a8 (128 B): compute max float across fields */
f32 av1_s8as_003357a8(u8 *self)
{
#if !defined(__mips__)
    if (self == NULL) {
        return 0.0f;
    }
    return av1_s8as_rd_f32_ag0(self, 0x1f0);
#else
    f32 v0 = 0.0f;
    f32 v1 = v0;
    if (*(s32 *)(self + 0x1d4) != 0) {
        v0 = *(f32 *)(self + 0x1f0);
    }
    if (av1_s8as_003436f0(self + 0x524) > 0) {
        v1 = av1_s8as_003451c8(self + 0x370);
    }
    if ((*(s32 *)&v0) < (*(s32 *)&v1)) {
        v0 = v1;
    }
    return v0;
#endif
}

/* 0x00337568 (84 B): lazy-init +0x90 via vtable +0x1a8 */
s32 av1_s8as_00337568(u8 *self)
{
#if !defined(__mips__)
    if (self == NULL) {
        return 0;
    }
    return av1_s8as_rd_s32_ag0(self, 0x90);
#else
    if (*(s32 *)(self + 0x90) == 0 && *(u8 **)(self + 0x8c) != NULL) {
        const u8 *vt = *(const u8 * const *)(self + 0x10);
        s16 off = *(const s16 *)(vt + 0x1a8);
        void (*fn)(void *, s32) = *(void (**)(void *, s32))(vt + 0x1ac);
        fn(self + off, *(s32 *)(*(u8 **)(self + 0x8c) + 4));
    }
    return *(s32 *)(self + 0x90);
#endif
}

/* 0x00337890 (76 B): close file handle if open */
s32 av1_s8as_00337890(u8 *self)
{
#if !defined(__mips__)
    void *p;
    if (self == NULL) {
        return 0;
    }
    p = av1_s8as_ptr32_read(self, 0x474);
    if (av1_s8as_ptr32_read(self, 0x470) == p) {
        av1_s8as_ptr32_write(self, 0x470, NULL);
    }
    if (p != NULL) {
        av1_s8as_0028cfa0(p, 0);
    }
    av1_s8as_ptr32_write(self, 0x474, NULL);
    return 0;
#else
    if (*(void **)(self + 0x470) == *(void **)(self + 0x474)) {
        *(void **)(self + 0x470) = NULL;
    }
    if (*(void **)(self + 0x474) != NULL) {
        av1_s8as_0028cfa0(*(void **)(self + 0x474), 0);
    }
    *(void **)(self + 0x474) = NULL;
    return 0;
#endif
}

/* 0x0033c440 (56 B): set +0xb2a4 and invoke callback at +0xb330 */
void av1_s8as_0033c440(u8 *self, void *a1)
{
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
    av1_s8as_ptr32_write(self + 0x8000, 0x32a4, a1);
#else
    u8 *p = self + 0x8000;
    void (*cb)(void *, void *) = *(void (**)(void *, void *))(p + 0x3330);
    *(void **)(p + 0x32a4) = a1;
    if (cb != NULL) {
        cb(a1, *(void **)(p + 0x3334));
    }
#endif
}

extern s32 av1_s8as_003436a0(void *p);

/* 0x003375c8 (100 B): check pending flags / helper */
s32 av1_s8as_003375c8(u8 *self)
{
#if defined(__mips__)
    if (*(s32 *)(self + 0xa0) != 0 || *(s32 *)(self + 0xa4) != 0 ||
        *(s16 *)(self + 0xaa) != 0 || *(s16 *)(self + 0xb2) != 0 ||
        *(s32 *)(self + 0xb8) != 0 || av1_s8as_003436a0(self + 0x78) != 0) {
        return 1;
    }
    return 0;
#else
    return av1_s8as_003436a0(self + 0x78) != 0;
#endif
}
