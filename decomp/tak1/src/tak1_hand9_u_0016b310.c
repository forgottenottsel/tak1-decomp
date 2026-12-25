#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002dcd88(s32 model, s32 name, u8 *index);
extern ps2_u128 av1_fn_002dd218(s32 model, s32 index);
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_0018e410(s32 obj, s32 name, ps2_u128 pos);
extern void av1_fn_002bdf98(s32 script, s32 ctx, s32 obj);
extern u8 av1_g_00420af0[];
extern u8 av1_g_00423e90[];
extern s32 av1_g_0042c6b0;

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define U8AT(p, o) (*(u8 *)PS2_PTR((p) + (o)))
#define QAT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Script op: spawns a "mumhead" object at the "head" bone, moving up, and returns it to the script. */
void func_0016B310(s32 script, s32 ctx) {
    u8 bone[16];
    s32 model = S32AT(script, 0xc8);
    ps2_u128 pos;
    s32 obj;

    av1_fn_002dcd88(model, PS2_ADDR(av1_g_00420af0), bone);
    pos = av1_fn_002dd218(model, bone[0]);
    obj = av1_fn_0018e410(av1_fn_0021d158(0x6d0), PS2_ADDR(av1_g_00423e90), pos);
    S32AT(obj, 0x10) |= av1_g_0042c6b0;
    U8AT(obj, 0x567) = 1;
    QAT(obj, 0x80) = vec_make(0.0f, 5.0f, 0.0f);
    av1_fn_002bdf98(script, ctx, obj);
}
