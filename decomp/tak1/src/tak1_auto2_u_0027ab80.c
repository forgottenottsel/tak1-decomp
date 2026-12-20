#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d158(s32 a0);
extern s32 av1_fn_0021d208(s32 a0);
extern void av1_fn_0021d2b8(s32 a0);
extern void av1_fn_00380c84(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380d34(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380e38(s32 a0, s32 a1, s32 a2);

typedef struct {
    s32 v;
} __attribute__((packed)) T_27ab80;

static __inline__ s32 ins_27ab80(s32 v, s32 idx, T_27ab80 *item) {
    s32 p;
    s32 m;
    if ((*(s32 *)PS2_PTR(v + 4)) == (*(s32 *)PS2_PTR(v + 8))) {
        s32 old = idx * 4;
        s32 sz = (idx + (*(s32 *)PS2_PTR(v + 12))) * 4;
        s32 nd = av1_fn_0021d208(sz);
        if (nd == 0) return 0;
        if ((*(s32 *)PS2_PTR(v + 0)) != 0) {
            av1_fn_00380c84(nd, (*(s32 *)PS2_PTR(v + 0)), old);
            if ((*(s32 *)PS2_PTR(v + 0)) != 0) av1_fn_0021d2b8((*(s32 *)PS2_PTR(v + 0)));
        }
        (*(s32 *)PS2_PTR(v + 0)) = nd;
        (*(s32 *)PS2_PTR(v + 8)) = (*(s32 *)PS2_PTR(v + 8)) + (*(s32 *)PS2_PTR(v + 12));
        if ((*(u8 *)PS2_PTR(v + 16)) != 0) av1_fn_00380e38(nd + old, 0, sz - old);
    }
    p = (*(s32 *)PS2_PTR(v + 0)) + idx * 4;
    m = (*(s32 *)PS2_PTR(v + 4)) - idx;
    if (m != 0) av1_fn_00380d34(p + 4, p, m * 4);
    *(T_27ab80 *)PS2_PTR(p) = *item;
    (*(s32 *)PS2_PTR(v + 4)) = (*(s32 *)PS2_PTR(v + 4)) + 1;
    return 1;
}

static __inline__ s32 push_27ab80(s32 v, T_27ab80 *item) {
    return ins_27ab80(v, (*(s32 *)PS2_PTR(v + 4)), item);
}


extern s32 av1_fn_0027bc78(s32 a0);
extern s32 av1_fn_0027c5d0(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0027be48(s32 a0, s32 a1);

static __inline__ s32 pushv_27ab80(s32 v, s32 x) {
    return push_27ab80(v, (T_27ab80 *)&x);
}

s32 func_0027AB80(u8 *self, s32 a1, s32 a2) {
    s32 o = av1_fn_0027bc78(av1_fn_0021d158(0x2f0));
    u8 ok;
    if (av1_fn_0027c5d0(o, a1, a2) == 0) {
        return 0;
    } else if ((ok = pushv_27ab80(*(s32 *)self, o)) == 0) {
        if (o != 0) av1_fn_0027be48(o, 3);
        return 0;
    }
    return o;
}
