#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_003fc0b0[];
extern s32 av1_fn_00122e28(s32 a0, s32 a1, s32 a2);

struct Key1C28C8 {
    s32 id;
    u8 flag;
    u8 pad[3];
};

struct Ent1C28C8 {
    s32 pad;
    s32 obj;
};

struct Vt1C28C8 {
    u8 pad[8];
    s16 adj;
    u16 pad2;
    s32 fn;
};

void func_001C28C8(s32 *self)
{
    s32 i;
    struct Key1C28C8 *k;

    if (self[0] != 0) {
        k = (struct Key1C28C8 *)av1_g_003fc0b0;
        for (i = 0; i < 18; i++, k++) {
            s32 off = i * 8;
            if (((struct Ent1C28C8 *)((u8 *)PS2_PTR(self[0]) + off))->obj != 0 &&
                av1_fn_00122e28(self[1], k->id, k->flag) != 0) {
                u8 *o = (u8 *)PS2_PTR(((struct Ent1C28C8 *)((u8 *)PS2_PTR(self[0]) + off))->obj);
                struct Vt1C28C8 *vt = (struct Vt1C28C8 *)PS2_PTR(*(s32 *)o);
                PS2_CALLFN(void, (void *), vt->fn)(o + vt->adj);
            }
        }
    }
}
