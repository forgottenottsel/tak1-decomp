#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0042ca70[8];
extern u8 av1_g_00434b70[];
extern u8 av1_g_00434b90[];

typedef struct Vt1212F0 {
    u8 pad[8];
    s16 off;
    u16 pad2;
    s32 dtor;
} Vt1212F0;

typedef struct Obj1212F0 {
    u8 pad[0x1a0];
    s32 vt; /* Vt1212F0 * */
} Obj1212F0;

void func_001212F0(void) {
    Obj1212F0 **p;
    s32 i;
    p = (Obj1212F0 **)av1_g_0042ca70;
    for (i = 2; i >= 0; i--, p++) {
        Obj1212F0 *o = *p;
        if (o != 0) {
            PS2_CALLFN(void, (void *, s32), ((Vt1212F0 *)PS2_PTR(o->vt))->dtor)((u8 *)o + ((Vt1212F0 *)PS2_PTR(o->vt))->off, 3);
        }
        *p = 0;
    }
    p = (Obj1212F0 **)av1_g_00434b70;
    for (i = 7; i >= 0; i--, p++) {
        Obj1212F0 *o = *p;
        if (o != 0) {
            PS2_CALLFN(void, (void *, s32), ((Vt1212F0 *)PS2_PTR(o->vt))->dtor)((u8 *)o + ((Vt1212F0 *)PS2_PTR(o->vt))->off, 3);
        }
        *p = 0;
    }
    p = (Obj1212F0 **)av1_g_00434b90;
    for (i = 9; i >= 0; i--, p++) {
        Obj1212F0 *o = *p;
        if (o != 0) {
            PS2_CALLFN(void, (void *, s32), ((Vt1212F0 *)PS2_PTR(o->vt))->dtor)((u8 *)o + ((Vt1212F0 *)PS2_PTR(o->vt))->off, 3);
        }
        *p = 0;
    }
}
