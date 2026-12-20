#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0034fcf8(void *a0, s32 a1);
extern void av1_fn_0021d348(s32 a0);

typedef struct {
    u8 pad[0xc];
    void *obj;
} Ent_34cb28;

typedef struct {
    u8 pad[8];
    s32 count;
    u8 pad2[8];
    Ent_34cb28 *ents;
} Tbl_34cb28;

typedef struct {
    u8 pad[8];
    Tbl_34cb28 *tbl;
} Self_34cb28;

void func_0034CB28(Self_34cb28 *self) {
    s32 i;
    if (self->tbl != 0) {
        for (i = 0; i < self->tbl->count; i++) {
            void *o = self->tbl->ents[i].obj;
            if (o != 0) {
                av1_fn_0034fcf8(o, 3);
                self->tbl->ents[i].obj = 0;
            }
        }
        if (self->tbl != 0) {
            av1_fn_0021d348(PS2_ADDR(self->tbl));
        }
        self->tbl = 0;
    }
}
