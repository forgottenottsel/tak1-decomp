#include "ps2_types.h"

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

void av1_s8as_ptr32_write(void *base, s32 off, const void *val);
void *av1_s8as_ptr32_read(const void *base, s32 off);

static inline u32 av1_s8as_rd_u32_s295(const void *b, s32 o) {
    u32 v = 0U;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline void av1_s8as_wr_u32_s295(void *b, s32 o, u32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
#endif

/* Tak 1 (SLUS-20519) Sprint 8 SDK/Engine Wrapper Unit (ee-gcc-2.95.3-136 -O2 -G8):
 * ee-gcc-2.95.3-136 -O2 -G8 -fno-common -mno-check-zero-division -snas
 */

extern u8 av1_s8as_00459860[64];
extern u8 av1_s8as_004598a0[96];
extern u8 av1_s8as_00459900[64];
extern u8 av1_s8as_0041e178[64];

extern void av1_s8as_0021d2b8(void *p);
extern void av1_s8as_00257de8(void *p);
extern void av1_s8as_003778e8(u8 *obj);
extern void av1_s8as_0037b488(void *p);
extern void av1_s8as_0037a808(void *p);
extern void av1_s8as_0037b258(void *p);
extern void av1_s8as_0037c260(void *p, void *a1);
extern void av1_s8as_0037c040(void *p);
extern void av1_s8as_00396cb8(void *p);
extern f32 av1_s8as_00397cc0(f32 x);

/* 0x00377db8 (68 B): free linked list via +0x28 */
void av1_s8as_00377db8(void *a0, u8 *head)
{
    (void)a0;
    while (head != NULL) {
        u8 *cur = head;
#if !defined(__mips__)
        head = (u8 *)av1_s8as_ptr32_read(head, 0x28);
#else
        head = *(u8 **)(head + 0x28);
#endif
        av1_s8as_0021d2b8(cur);
    }
}

/* 0x00377e28 (52 B): find node with +0x10 == key */
u8 *av1_s8as_00377e28(u8 *self, u32 key)
{
#if !defined(__mips__)
    u8 *p;
    if (self == NULL) {
        return NULL;
    }
    p = (u8 *)av1_s8as_ptr32_read(self, 0x10);
    while (p != NULL) {
        if (av1_s8as_rd_u32_s295(p, 0x10) == key) {
            return p;
        }
        p = (u8 *)av1_s8as_ptr32_read(p, 0x28);
    }
    return NULL;
#else
    u8 *p = *(u8 **)(self + 0x10);
    while (p != NULL) {
        if (*(u32 *)(p + 0x10) == key) {
            return p;
        }
        p = *(u8 **)(p + 0x28);
    }
    return NULL;
#endif
}

/* 0x00378160 (68 B): free linked list via +0x00 */
void av1_s8as_00378160(void *a0, u8 *head)
{
    (void)a0;
    while (head != NULL) {
        u8 *cur = head;
#if !defined(__mips__)
        head = (u8 *)av1_s8as_ptr32_read(head, 0x00);
#else
        head = *(u8 **)head;
#endif
        av1_s8as_0021d2b8(cur);
    }
}

/* 0x0037a768 (72 B): destroy 3 global subsystems */
void av1_s8as_0037a768(s32 cond, s32 flag)
{
    if (flag == 0xffff && cond != 0) {
        av1_s8as_0037b488(av1_s8as_00459860);
        av1_s8as_0037a808(av1_s8as_004598a0);
        av1_s8as_0037b258(av1_s8as_00459900);
    }
}

/* 0x0037a7b0 (56 B): register 3 global subsystems */
void av1_s8as_0037a7b0(void)
{
    av1_s8as_003778e8(av1_s8as_00459860);
    av1_s8as_003778e8(av1_s8as_004598a0);
    av1_s8as_003778e8(av1_s8as_00459900);
}

/* 0x0037bd38 (112 B): dtor / cleanup with vtable reset */
void av1_s8as_0037bd38(u8 *self, void *a1)
{
#if !defined(__mips__)
    u32 cap;
    u32 used;
    if (self == NULL) {
        return;
    }
    av1_s8as_ptr32_write(self, 0x24, av1_s8as_0041e178);
    used = av1_s8as_rd_u32_s295(self, 0x38);
    cap = av1_s8as_rd_u32_s295(self, 0x3c);
    if (used < cap) {
        av1_s8as_00257de8((void *)(uintptr_t)used);
    } else {
        av1_s8as_00257de8(NULL);
    }
    av1_s8as_wr_u32_s295(self, 0x2c, 0U);
    av1_s8as_0037c260(self, a1);
#else
    u32 used;
    u32 cap;
    *(const void **)(self + 0x24) = av1_s8as_0041e178;
    used = *(u32 *)(self + 0x38);
    cap = *(u32 *)(self + 0x3c);
    if (used < cap) {
        av1_s8as_00257de8((void *)used);
    } else {
        av1_s8as_00257de8((void *)cap);
    }
    *(u32 *)(self + 0x2c) = 0U;
    av1_s8as_0037c260(self, a1);
#endif
}

/* 0x00397c28 (72 B): struct copy + call pair */
f32 av1_s8as_00397c28(const u32 *p, f32 x)
{
#if !defined(__mips__)
    u32 tmp[3];
    if (p != NULL) {
        tmp[0] = p[0];
        tmp[1] = p[1];
        tmp[2] = p[2];
    } else {
        tmp[0] = tmp[1] = tmp[2] = 0U;
    }
    av1_s8as_00396cb8(tmp);
    return av1_s8as_00397cc0(x);
#else
    typedef struct { u32 w[3]; } st12_t;
    st12_t tmp = *(const st12_t *)p;
    av1_s8as_00396cb8(&tmp);
    return av1_s8as_00397cc0(x);
#endif
}

/* 0x00377808 (92 B): loop calling 0x0037c040 on pointer array */
void av1_s8as_00377808(void **arr, u32 count)
{
    u32 i;
    for (i = 0U; i < count; i++) {
        av1_s8as_0037c040(arr[i]);
    }
}

/* 0x003779a8 (112 B): normalize vec3 preserving w */
void av1_s8as_003779a8(f32 *v)
{
    {
        f32 x = v[0];
        f32 y = v[1];
        f32 z = v[2];
        f32 len_sq = x * x + y * y + z * z;
        f32 len;
        f32 scale = 0.0f;
#if defined(__mips__)
        __asm__("sqrt.s %0, %1" : "=f"(len) : "f"(len_sq));
#else
        len = len_sq;
#endif
        if (len != 0.0f) {
            scale = 1.0f / len;
        }
        v[0] *= scale;
        v[1] *= scale;
        v[2] *= scale;
        v[3] *= scale;
    }
}
