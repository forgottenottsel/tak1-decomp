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
} __attribute__((packed)) T_274020;

static __inline__ s32 ins_274020(s32 v, s32 idx, T_274020 *item) {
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
    *(T_274020 *)PS2_PTR(p) = *item;
    (*(s32 *)PS2_PTR(v + 4)) = (*(s32 *)PS2_PTR(v + 4)) + 1;
    return 1;
}

static __inline__ s32 push_274020(s32 v, T_274020 *item) {
    return ins_274020(v, (*(s32 *)PS2_PTR(v + 4)), item);
}


extern s32 av1_fn_002741c8(void *self, s32 key);
extern s32 av1_fn_00273798(s32 a0, void *a1, s32 a2, f32 f);
extern void av1_fn_00273840(s32 a0, s32 a1);

static __inline__ s32 pushv_274020(s32 v, s32 x) {
    return push_274020(v, (T_274020 *)&x);
}

s32 func_00274020(u8 *self, s32 a1, f32 f) {
    s32 r = av1_fn_002741c8(self, a1);
    if (r < 0) {
        s32 o = av1_fn_00273798(av1_fn_0021d158(0x50), self, a1, f);
        u8 ok;
        if (o == 0) return -1;
        ok = pushv_274020(*(s32 *)(self + 0x1c), o);
        if (ok == 0) {
            if (o != 0) av1_fn_00273840(o, 3);
            return -1;
        }
        return *(s32 *)PS2_PTR(*(s32 *)(self + 0x1c) + 4) - 1;
    }
    return r;
}
