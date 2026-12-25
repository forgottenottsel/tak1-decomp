#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00385298(const s8 *s1, const s8 *s2);
extern s32 av1_fn_00385390(const s8 *a0, const s8 *a1, u32 a2);

typedef struct Vtbl2C6370 {
    s16 pad0[4];
    s16 delta;
    s16 padA;
    s32 get_name;
} Vtbl2C6370;

typedef struct Obj2C6370 {
    s32 count;
    s32 vtbl; /* Vtbl2C6370 * */
} Obj2C6370;

s32 func_002C6370(void *a0, const s8 *a1, s32 a2)
{
    Obj2C6370 *self = (Obj2C6370 *)a0;
    s32 i;

    if (a1 == 0 || a1[0] == '\0') {
        return -1;
    }

    if (a2 >= 0) {
        for (i = 0; i < self->count; i++) {
            const s8 *s = PS2_CALLFN(const s8 *, (void *, s32), ((Vtbl2C6370 *)PS2_PTR(self->vtbl))->get_name)((u8 *)self + ((Vtbl2C6370 *)PS2_PTR(self->vtbl))->delta, i);
            if (s != 0 && av1_fn_00385390(a1, s, (u32)a2) == 0) {
                break;
            }
        }
    } else {
        for (i = 0; i < self->count; i++) {
            const s8 *s = PS2_CALLFN(const s8 *, (void *, s32), ((Vtbl2C6370 *)PS2_PTR(self->vtbl))->get_name)((u8 *)self + ((Vtbl2C6370 *)PS2_PTR(self->vtbl))->delta, i);
            if (s != 0 && av1_fn_00385298(a1, s) == 0) {
                break;
            }
        }
    }

    if (i < self->count) {
        return i;
    }
    return -1;
}
