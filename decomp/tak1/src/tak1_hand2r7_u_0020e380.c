#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_c2_fn_00380e38(void *dst, s32 val, u32 len);
extern void av1_c2_fn_0021d2b8(void *a0);
extern void av1_fn_00151530(u8 *a0, u32 a1);

struct Vtbl2834A0 {
    u8 pad[0x38];
    s16 delta;
    u16 pad2;
    s32 dtor;
};

struct Obj2834A0 {
    u8 pad0[0x30];
    s32 vtbl; /* struct Vtbl2834A0 * */
};

struct Vec2834A0 {
    s32 data; /* struct Obj2834A0 ** */
    s32 count;
    s32 cap;
    s32 grow;
    u8 zero_init;
};

struct Wrap2834A0 {
    s32 vec; /* struct Vec2834A0 * */
    s32 active;
};

struct S2834A0 {
    s32 vtbl;
    struct Wrap2834A0 wrap;
};

static inline struct Obj2834A0 **vec_at_2834a0(struct Vec2834A0 *vec, s32 idx) {
    if (idx < 0) {
        idx = vec->count - 1;
    } else if (idx >= vec->count) {
        return 0;
    }
    return &((struct Obj2834A0 **)PS2_PTR(vec->data))[idx];
}

static inline void wrap_clear_2834a0(struct Wrap2834A0 *w) {
    if (w->active != 0) {
        u32 n = (u32)((struct Vec2834A0 *)PS2_PTR(w->vec))->count;
        u32 i;
        for (i = 0; i < n; i++) {
            struct Obj2834A0 *obj = *vec_at_2834a0((struct Vec2834A0 *)PS2_PTR(w->vec), (s32)i);
            if (obj != 0) {
                struct Vtbl2834A0 *v = (struct Vtbl2834A0 *)PS2_PTR(obj->vtbl);
                PS2_CALLFN(void, (void *, s32), v->dtor)((u8 *)obj + v->delta, 3);
            }
        }
    }
    {
        struct Vec2834A0 *vec = (struct Vec2834A0 *)PS2_PTR(w->vec);
        if (vec->zero_init != 0) {
            if (vec->data != 0) {
                av1_c2_fn_00380e38((struct Obj2834A0 **)PS2_PTR(vec->data), 0, (u32)vec->cap * 4U);
            }
        }
        vec->count = 0;
    }
    {
        struct Vec2834A0 *vec = (struct Vec2834A0 *)PS2_PTR(w->vec);
        if (vec != 0) {
            if (vec->data != 0) {
                av1_c2_fn_0021d2b8((struct Obj2834A0 **)PS2_PTR(vec->data));
            }
            av1_c2_fn_0021d2b8(vec);
        }
    }
}

struct S20E380 {
    u8 pad[0x274];
    struct Wrap2834A0 wrap;
};

void func_0020E380(struct S20E380 *a0, u32 a1) {
    wrap_clear_2834a0(&a0->wrap);
    av1_fn_00151530((u8 *)a0 + 0x40, 2);
    if (a1 & 1) {
        av1_c2_fn_0021d2b8(a0);
    }
}
