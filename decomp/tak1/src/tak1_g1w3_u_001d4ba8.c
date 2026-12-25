#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00151640(void *a0, s32 a1);
extern void av1_fn_001d4cb8(void *a0, s32 a1);
extern s32 av1_fn_002aa0b8(void *handle);

struct Vtbl_1d4ba8 {
    u8 pad0[8];
    s16 delta;
    u16 padA;
    s32 fn;
};

struct SubObj_1d4ba8 {
    u32 pad0;
    s32 vtbl; /* struct Vtbl_1d4ba8 * */
};

struct Sub3e50_1d4ba8 {
    u8 pad0[0x40];
    u8 field_40[0x1fc];
    s32 flag_23c;
};

struct Inner_1d4ba8 {
    u8 pad0[0x424];
    s32 sub; /* struct SubObj_1d4ba8 * */
    u8 pad428[0x3a28];
    struct Sub3e50_1d4ba8 s3e50;
};

struct Obj_1d4ba8 {
    s32 inner; /* struct Inner_1d4ba8 * */
    u8 pad4[0x98];
    s32 p9c; /* u8 * */
    u8 padA0[0xb8];
    u8 arg158[0x14];
    s32 flags16c;
    u32 pad170;
    s32 handle174;
};

static inline void helper_3e50(struct Sub3e50_1d4ba8 *s, s32 v) {
    av1_fn_00151640(s->field_40, 0x3f);
    s->flag_23c = v;
}

void func_001D4BA8(struct Obj_1d4ba8 *a0) {
    struct SubObj_1d4ba8 *sub;
    struct Vtbl_1d4ba8 *v;
    helper_3e50(&((struct Inner_1d4ba8 *)PS2_PTR(a0->inner))->s3e50, 1);
    *(s32 *)(((u8 *)PS2_PTR(a0->p9c)) + 0xfe0) = 0;
    sub = (struct SubObj_1d4ba8 *)PS2_PTR(((struct Inner_1d4ba8 *)PS2_PTR(a0->inner))->sub);
    v = (struct Vtbl_1d4ba8 *)PS2_PTR(sub->vtbl);
    PS2_CALLFN(void, (void *this_ptr, void *arg), v->fn)((u8 *)sub + v->delta, a0->arg158);
    av1_fn_001d4cb8(a0, 0);
    if ((*(u8 *)&a0->flags16c) & 1) {
        a0->flags16c &= ~1;
    }
    if (a0->handle174 != 0) {
        av1_fn_002aa0b8(PS2_PTR(a0->handle174));
        a0->handle174 = 0;
    }
}
