#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0034fcf8(void *a0, s32 a1);
extern void av1_fn_0021d348(s32 a0);

typedef struct {
    u8 pad[0xc];
    s32 obj;
} Ent_34cb28;

typedef struct {
    u8 pad[8];
    s32 count;
    u8 pad2[8];
    s32 ents; /* Ent_34cb28 * */
} Tbl_34cb28;

typedef struct {
    u8 pad[8];
    s32 tbl; /* Tbl_34cb28 * */
} Self_34cb28;

void func_0034CB28(Self_34cb28 *self) {
    s32 i;
    if (self->tbl != 0) {
        for (i = 0; i < ((Tbl_34cb28 *)PS2_PTR(self->tbl))->count; i++) {
            void *o = PS2_PTR(((Ent_34cb28 *)PS2_PTR(((Tbl_34cb28 *)PS2_PTR(self->tbl))->ents))[i].obj);
            if (o != 0) {
                av1_fn_0034fcf8(o, 3);
                ((Ent_34cb28 *)PS2_PTR(((Tbl_34cb28 *)PS2_PTR(self->tbl))->ents))[i].obj = 0;
            }
        }
        if (self->tbl != 0) {
            av1_fn_0021d348(PS2_ADDR(self->tbl));
        }
        self->tbl = 0;
    }
}
