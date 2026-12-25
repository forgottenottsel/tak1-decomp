#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct S1154F8_Obj {
    u8 pad0[0x1a0];
    s32 vt; /* u8 * */
};

struct S1154F8_Global {
    u8 pad0[0x21c];
    s32 sub; /* u8 * */
    u8 pad1[0x36b8];
    s32 obj; /* struct S1154F8_Obj * */
};

extern u8 *av1_g_00421f38;
extern u8 *av1_g_0042b988;
extern u8 av1_gp_00420c74;
extern void av1_fn_0033b0f8(u8 *arg0, s32 arg1, f32 fparg0);
extern void av1_fn_0034df28(u8 *a0, f32 v);
extern void av1_fn_0034e128(u8 *a0);

void func_001154F8(u8 *a0) {
    if (av1_gp_00420c74 == 0) {
        av1_fn_0033b0f8(a0 + 0x185f0, 0, 0.2f);
        av1_fn_0034df28(av1_g_0042b988 + 0xc8, 0.0f);
        av1_fn_0034e128(av1_g_0042b988 + 0xc8);
        (*(void (**)(u8 *))(*(u8 **)(a0 + 0x1a0) + 0x3cc))(a0 + *(s16 *)(*(u8 **)(a0 + 0x1a0) + 0x3c8));
        if (*(s32 *)(((u8 *)PS2_PTR(((struct S1154F8_Global *)av1_g_00421f38)->sub)) + 0x20) == 5) {
            struct S1154F8_Obj *obj = (struct S1154F8_Obj *)PS2_PTR(((struct S1154F8_Global *)av1_g_00421f38)->obj);
            (*(void (**)(u8 *))(((u8 *)PS2_PTR(obj->vt)) + 0x3a4))((u8 *)obj + *(s16 *)(((u8 *)PS2_PTR(obj->vt)) + 0x3a0));
        }
    }
}
