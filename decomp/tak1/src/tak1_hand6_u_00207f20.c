#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002aa0b8(s32 handle);
extern s32 av1_g_0042820c;
extern void av1_fn_001afee8(void *p0, f32 f0);
extern void av1_fn_001b0088(void *a0, s32 a1);
extern void av1_fn_002083b8(void *a0);
extern void *av1_fn_00226b80(s32 a0, s32 a1);
extern void av1_fn_00288480(void *obj);

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

static __inline__ s32 kind_(s32 o) {
    s32 r = 0;
    s32 m = S32AT(o, 0x84);
    if (m != 0) r = PS2_CALLFN(s32, (s32), S32AT(S32AT(m, 0xc), 0x2c))(m + *(s16 *)PS2_PTR(S32AT(m, 0xc) + 0x28));
    return r;
}

typedef struct { s32 root; s32 pad4[6]; f32 rate; s32 pad20[12]; s32 h0, h1; } Self;
typedef struct { u8 pad[0x28]; s32 cur; u8 pad2c[0x41c - 0x2c]; s32 anim; } Root;

void func_00207F20(u8 *self) {
    Self *c = (Self *)(void *)self;
    s32 msg;
    s32 o;
    s32 l;
    void *n;

    av1_fn_002083b8(self);
    av1_fn_00288480(self + 0x70);
    if (c->h0 != 0) {
        av1_fn_002aa0b8(c->h0);
        c->h0 = 0;
    }
    if (c->h1 != 0) {
        av1_fn_002aa0b8(c->h1);
        c->h1 = 0;
    }
    o = S32AT(c->root, 0x3e3c);
    if (kind_(o) == 10) av1_fn_00226b80(o + 0x74, 10);
    n = av1_fn_00226b80(av1_g_0042820c + 0x74, 10);
    av1_fn_001afee8(n, c->rate);
    av1_fn_001b0088(n, 1);
    msg = 0;
    l = ((Root *)PS2_PTR(c->root))->anim;
    PS2_CALLFN(void, (s32, void *), S32AT(S32AT(l, 4), 0xc))(l + *(s16 *)PS2_PTR(S32AT(l, 4) + 8), &msg);
    ((Root *)PS2_PTR(c->root))->cur = 0;
}
