#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* g++ 2.x virtual call: vtable pointer at +0x1a0 of the object, entry = {s16 delta at +0, fn at +4}. */
static __inline__ void vcall0_(s32 o) {
    s32 vt = *(s32 *)PS2_PTR(o + 0x1a0);
    PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(vt + 0x1a4))(o + *(s16 *)PS2_PTR(vt + 0x1a0));
}

typedef struct Obj_338828 {
    u8 pad0[0x280];
    s32 a[18];
    s32 b[18];
    s32 c[18];
    s32 d[18];
    u8 pad1[0x30];
    s32 e[18];
    u8 pad2[0x4c];
    s8 done;
} Obj_338828;

void func_00338828(void *a0) {
    Obj_338828 *o = (Obj_338828 *)a0;
    s32 i;
    s32 *b = o->b;
    s32 *d = o->d;
    i = 0;
    while (1) {
        if (b[-18] != 0 && b[0] != 0 && d[-18] != 0 && d[0] != 0) {
            s32 e;
            vcall0_(b[-18]);
            vcall0_(b[0]);
            vcall0_(d[-18]);
            vcall0_(d[0]);
            e = d[30];
            if (e != 0) {
                s32 vt = *(s32 *)PS2_PTR(e + 0x2c);
                PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 0xcc))(e + *(s16 *)PS2_PTR(vt + 0xc8), 0);
            }
        }
        i++;
        b++;
        d++;
        if (i >= 18) break;
    }
    o->done = 1;
}
