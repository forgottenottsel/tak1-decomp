#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern u8 av1_g_0042cf10[]; /* reader over the packed spawn strings */
extern void av1_fn_0030b988(void *, s32);
extern s32 av1_fn_0030baa0(void *, s32, s32);
extern s32 av1_fn_001525f8(s32);
extern void av1_fn_00152578(u32 *, s32);
extern void av1_fn_001532d8(s32, s32);
extern s32 av1_fn_00326fe8(s32, s32);
extern void av1_fn_003270b0(s32);
extern void av1_fn_00327090(s32);

#define S32AT(o, n) (*(s32 *)PS2_PTR((o) + (n)))
#define U8AT(o, n) (*(u8 *)PS2_PTR((o) + (n)))
#define VTBL(o) S32AT(o, 0x30)
#define VFN(ret, args, o, n) PS2_CALLFN(ret, args, S32AT(VTBL(o), (n) + 4))
#define VTHIS(o, n) ((o) + *(s16 *)PS2_PTR(VTBL(o) + (n)))
#define MODEL(o) S32AT(S32AT(o, 0xa4), 0xfc)

/* Create an object from packed spawn data: read its type name, build, initialise and register it. 0 on failure. */
s32 func_00153508(s32 world, s32 data) {
    s32 name;
    s32 obj;
    s32 made;
    av1_fn_0030b988(av1_g_0042cf10, data);
    name = av1_fn_0030baa0(av1_g_0042cf10, 0, 0);
    obj = av1_fn_001525f8(name);
    made = 0;
    if (obj != 0) {
        u32 type_bits[4];
        s32 model;
        U8AT(obj, 0x28a) = 1;
        if (!VFN(s32, (s32), obj, 0x168)(VTHIS(obj, 0x168))) {
            VFN(void, (s32, s32), obj, 0x38)(VTHIS(obj, 0x38), 3);
            av1_fn_0030b988(av1_g_0042cf10, 0);
            return 0;
        }
        av1_fn_00152578(type_bits, name);
        S32AT(obj, 0x10) |= type_bits[0];
        av1_fn_001532d8(world, obj);
        av1_fn_00326fe8(obj, 0);
        model = MODEL(obj);
        if (model != 0) {
            U8AT(model, 4) |= 2;
            av1_fn_003270b0(obj);
            U8AT(MODEL(obj), 4) &= ~2;
            if (MODEL(obj) != 0) av1_fn_00327090(obj);
        }
        VFN(void, (s32), obj, 0x170)(VTHIS(obj, 0x170));
        av1_fn_0030b988(av1_g_0042cf10, 0);
        made = obj;
    }
    return made;
}
