#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad[0x28];
    s16 adj;
    u16 pad2a;
    s32 fn;
} Vt_1bee20;

typedef struct {
    u8 pad[0xc];
    s32 vt; /* Vt_1bee20 * */
} Obj_1bee20;

extern u8 *av1_g_0042820c;
extern s32 av1_fn_00226b80(u8 *a0, s32 a1);
extern s32 av1_fn_001aff00(s32 a0);
extern void av1_fn_002bdf98(s32 a0, void *a1, s32 a2);

void func_001BEE20(u8 *self, void *a1) {
    Obj_1bee20 *o = *(Obj_1bee20 **)(av1_g_0042820c + 0x84);
    s32 v;
    if (PS2_CALLFN(s32, (void *self), ((Vt_1bee20 *)PS2_PTR(o->vt))->fn)((u8 *)o + ((Vt_1bee20 *)PS2_PTR(o->vt))->adj) == 10) {
        v = av1_fn_001aff00(av1_fn_00226b80(av1_g_0042820c + 0x74, 10));
    } else {
        v = 0;
    }
    av1_fn_002bdf98(*(s32 *)(self + 0xa4), a1, v);
}
