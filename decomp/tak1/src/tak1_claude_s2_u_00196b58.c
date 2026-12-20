#include "ps2_types.h"

struct VtA_196b58 {
    u8 pad0[0x10];
    s16 d10;
    s16 p12;
    s32 (*f14)(void *);
};

struct VtB_196b58 {
    u8 pad0[8];
    s16 d8;
    s16 pa;
    void (*fc)(void *, s32);
};

union Vt_196b58 {
    struct VtA_196b58 a;
    struct VtB_196b58 b;
};

struct Child_196b58 {
    u8 pad0[0x40];
    union Vt_196b58 *vt;
};

s32 func_00196B58(u8 *self, s32 idx) {
    s32 off = idx << 2;
    u8 *base = self + 0x650;
    struct Child_196b58 **p = (struct Child_196b58 **)(base + off);

    (*p)->vt->a.f14((u8 *)*p + (*p)->vt->a.d10);
    if (*p != 0) {
        (*p)->vt->b.fc((u8 *)*p + (*p)->vt->b.d8, 3);
    }
    *p = 0;
    return 0;
}
