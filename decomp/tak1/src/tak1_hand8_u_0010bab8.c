#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 p0[0x40]; s32 ix; } Ow;
typedef struct { u8 p0[0x40]; ps2_u128 pa; f32 ma[9]; s32 id; u8 p1[0x10]; u8 on; f32 len; f32 cur; ps2_u128 pb; f32 mb[9]; u8 p2[28]; } Sl;
typedef struct { u8 p0[8]; s32 own; u8 p1[0xd8]; u32 fl; } Ob;
extern s32 av1_fn_00226b30(void *a0, s32 a1);
extern s32 av1_g_0042820c;
static __inline__ void cpm(f32 *d, const f32 *s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4]; d[5] = s[5]; d[6] = s[6]; d[7] = s[7]; d[8] = s[8]; }
static __inline__ void begin(Ob *a, s32 k) {
    s32 p = ((Ow *)PS2_PTR(a->own))->ix * (s32)sizeof(Sl);
    Sl *s;
    p += av1_g_0042820c;
    s = (Sl *)PS2_PTR(p);
    if (av1_fn_00226b30(&s->id, k) != 0) {
        s->cur = 0.0f;
        if (s->on != 0) {
            s->cur = s->len;
            s->pb = s->pa;
                cpm(s->mb, s->ma);
        }
    }
}

void func_0010BAB8(Ob *a, s32 st) {
    switch (st) {
    case 2:
        begin(a, 4);
        break;
    case 1:
        begin(a, 12);
        break;
    }
    a->fl = (a->fl & 0xfffffffcU) | (u32)st;
}
