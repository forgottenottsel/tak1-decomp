#include "ps2_types.h"

extern s32 av1_fn_002be098(u8 *a0);
extern u32 av1_fn_002126d0(f32 f12);
extern void *av1_fn_002bf6f8(u8 *a0, u8 *a1, u8 *a2, u16 a3, u8 a4);
extern void av1_fn_002bf828(u8 *node_p);
extern void av1_fn_002bf8b0(u8 *node_p);
extern void av1_fn_002bfc70(u8 *a0);
extern void av1_fn_002c1ad0(s32 a0, u8 *a1, u8 a2, s32 a3);
extern void av1_fn_002dd3f0(s32 a0, s32 a1);
extern void av1_fn_002e64f8(u8 *self, u8 *n);

void func_002BF9A0(u8 *n, f32 a) {
    u32 v = av1_fn_002126d0(a * 32.0f);
    u32 c = (v < 0x100) ? v : 0xff;
    if (n != 0 && n[0xdc] != c) {
        u64 f;
        n[0xdc] = c;
        f = *(u64 *)(n + 0xd8);
        if ((f & (1ULL << 40)) == 0) {
            *(u64 *)(n + 0xd8) = f | (1ULL << 40);
            if (*(u8 **)(n + 0xc8) != 0) {
                av1_fn_002bf8b0(*(u8 **)(n + 0xc8));
            }
        }
        *(*(u8 **)(n + 0xd0) + 0x14) = 1;
    }
}
void func_002C2228(s32 a0, u8 *o, u16 id, u8 idx, s32 flags) {
    u8 *n;
    av1_fn_002c1ad0(a0, o, idx, flags);
    n = *(u8 **)(*(u8 **)(o + 0x10) + idx * 8 + 4);
    if (n != 0) {
        s32 bit = (flags >> 4) & 1;
        do {
            if (*(u8 **)(n + 0xd4) != 0) {
                av1_fn_002bf6f8(*(u8 **)(n + 0xd4), n, n + 0x40, id, bit);
                av1_fn_002bf828(n);
            } else {
                av1_fn_002bfc70(n);
            }
            n = *(u8 **)(n + 0xc4);
        } while (n != 0);
    }
}
s32 func_002C6BA0(s32 a0, s8 *s, s8 **name, s8 **rest) {
    s32 i;
    (void)a0;
    if (s[0] != 0x7e) {
        return 0;
    }
    *name = s + 1;
    *rest = 0;
    for (i = 1; s[i] != 0; i++) {
        if (s[i] == 0x3a) {
            s[i] = 0;
            *rest = s + (i + 1);
            break;
        }
    }
    return *rest != 0;
}
void func_002E6600(u8 *self) {
    u8 *cur = *(u8 **)(self + 0x3c);
    while (cur != 0) {
        if (*(s32 *)cur != 0) {
            cur = *(u8 **)(cur + 0x10);
        } else {
            u8 *n = cur;
            cur = *(u8 **)(cur + 0x10);
            av1_fn_002e64f8(self, n);
        }
    }
}
s8 *func_002F4E68(s32 a0, s8 *s) {
    s32 i; (void)a0; for (i = 0; s[i] != 0; i++) { if (s[i] == 0x3a) { s[i] = 0; return s + i + 1; } } return 0;
}
void func_002FF708(u8 *a0) {
    s32 r = av1_fn_002be098(a0); if (r != 1) { if (r >= 2) { if (r == 2) goto done; } r = 0; } done: av1_fn_002dd3f0(*(s32 *)(a0 + 0xc8), r);
}
