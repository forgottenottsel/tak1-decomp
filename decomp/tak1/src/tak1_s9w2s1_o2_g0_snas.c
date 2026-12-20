#include "ps2_types.h"

extern f32 av1_s9w2s1_fn_0027b9c0(u8 *a0, f32 f12, f32 f13);
extern f32 av1_s9w2s1_fn_0027eea0(void *a0, f32 f12, f32 f13, f32 f14);
extern f32 av1_s9w2s1_fn_0027f1c0(void *a0, f32 f12, f32 f13, f32 f14);
extern f32 av1_s9w2s1_fn_0027f2e8(void *a0, f32 f12, f32 f13, f32 f14);
extern f32 av1_s9w2s1_fn_002821f0(u8 *a0, f32 f12, f32 f13);
extern s32 av1_s9w2s1_fn_002be8c8(void *a0, s32 a1);
extern u8 av1_s9w2s1_fn_00104860(u8 *a0, f32 u, f32 v);
extern void av1_s9w2s1_fn_001d87c8(void *a0);
extern void av1_s9w2s1_fn_002c1858(u8 *a0, f32 f0);
extern void av1_s9w2s1_fn_002dd140(u8 *self, s32 idx, f32 val);

void av1_s9w2s1_001d9670(void *arg0) {
    u8 *p;
    u8 *s9c;
    u8 *s380;
    f32 cur;
    f32 target;

    p = (u8 *)arg0;
    s9c = *(u8 **)(p + 0x9C);
    s380 = *(u8 **)(s9c + 0x380);
    if (s380 == NULL) {
        return;
    }

    if (*(u8 *)(p + 0x124) == 0) {
        *(f32 *)(s380 + 0x554) = *(f32 *)(p + 0x110);
    } else {
        if ((av1_s9w2s1_fn_002be8c8(*(u8 **)(*(u8 **)(p + 0) + 0xA4), 0) & 0xFF00) == 0x2C00) {
            av1_s9w2s1_fn_002dd140(*(u8 **)(*(u8 **)(p + 0x9C) + 0), 0, *(f32 *)(p + 0x11C));
            cur = *(f32 *)(p + 0x11C);
            target = *(f32 *)(p + 0x120);
            if (cur != target) {
                *(f32 *)(p + 0x11C) = cur + ((target - cur) * 0.15f);
            }
        }
        *(f32 *)(p + 0x110) = *(f32 *)(*(u8 **)(*(u8 **)(p + 0x9C) + 0x380) + 0x554);
        if ((av1_s9w2s1_fn_002be8c8(*(u8 **)(*(u8 **)(p + 0) + 0xA4), 0) & 0xFF00) == 0x2C00) {
            av1_s9w2s1_fn_002c1858(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x9C) + 0) + 0xA4) + 0x108, *(f32 *)(p + 0x110) * (1.0f / 6.0f));
            av1_s9w2s1_fn_002c1858(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x9C) + 0) + 0xA4) + 0x11C, *(f32 *)(p + 0x110) * (1.0f / 6.0f));
        }
    }

    if (*(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(p + 0x9C) + 0x380) + 0xA4) + 0x8C) < 1.0f) {
        av1_s9w2s1_fn_001d87c8(p);
    }
}
f32 av1_s9w2s1_00279b00(u8 *arg0, f32 fparg0, f32 fparg1) {
    s32 i;
    s32 idx;
    s32 count;
    f32 sum;
    u8 *vec;
    u8 **elem_ptr;
    u8 *obj;
    u8 *vtable;
    s16 adj;
    f32 (*fn)(void *, f32, f32, f32);

    i = 0;
    sum = 0.0f;
    count = *(s32 *)(*(u8 **)(*(u8 **)(arg0 + 0x40) + 0xE0) + 4);
    if (count > 0) {
        do {
            vec = *(u8 **)(*(u8 **)(arg0 + 0x40) + 0xE0);
            idx = i;
            if (idx >= 0) {
                if (idx >= *(s32 *)(vec + 4)) {
                    elem_ptr = NULL;
                    goto got_elem;
                }
            } else {
                idx = *(s32 *)(vec + 4) - 1;
            }
            elem_ptr = *(u8 ***)(vec + 0) + idx;
got_elem:
            obj = *elem_ptr;
            i += 1;
            vtable = *(u8 **)(obj + 0x28);
            adj = *(s16 *)(vtable + 0x18);
            fn = *(f32 (**)(void *, f32, f32, f32))(vtable + 0x1C);
            sum += fn(obj + adj, *(f32 *)(arg0 + 0x140), fparg0 + *(f32 *)(arg0 + 0x124), fparg1 + *(f32 *)(arg0 + 0x128));
        } while (i < count);
    }

    sum += av1_s9w2s1_fn_0027f2e8(*(u8 **)(arg0 + 0x40), *(f32 *)(arg0 + 0x140), fparg0 + *(f32 *)(arg0 + 0x124), fparg1 + *(f32 *)(arg0 + 0x128));
    sum += av1_s9w2s1_fn_0027f1c0(*(u8 **)(arg0 + 0x40), *(f32 *)(arg0 + 0x140), fparg0 + *(f32 *)(arg0 + 0x124), fparg1 + *(f32 *)(arg0 + 0x128));
    sum += av1_s9w2s1_fn_0027eea0(*(u8 **)(arg0 + 0x40), *(f32 *)(arg0 + 0x140), fparg0 + *(f32 *)(arg0 + 0x124), fparg1 + *(f32 *)(arg0 + 0x128));
    if (*(u8 *)(arg0 + 0x1A0) != 0) {
        sum += av1_s9w2s1_fn_0027b9c0(arg0, fparg0, fparg1);
    }
    sum *= (f32)av1_s9w2s1_fn_00104860(arg0 + 0x1A4, fparg0, fparg1) * (1.0f / 255.0f);
    sum += *(f32 *)(*(u8 **)(arg0 + 0x40) + 0x138);
    return sum + av1_s9w2s1_fn_002821f0(arg0, fparg0 + *(f32 *)(arg0 + 0x124), fparg1 + *(f32 *)(arg0 + 0x128));
}
