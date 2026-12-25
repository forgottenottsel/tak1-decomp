#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0033f4a0(void *self, s32 flags);
extern void av1_fn_00343ab0(void *a0, s32 a1);
extern void av1_fn_00346140(void *arg0, s32 arg1);

struct Vt_20bf00 {
    u8 pad0[0x8];
    s16 d8;
    s16 pa;
    s32 fc;
};

struct Elem_20bf00 {
    u8 pad0[0x1a0];
    s32 vt; /* struct Vt_20bf00 * */
    u8 pad1a4[0x580 - 0x1a4];
};

struct Self_20bf00 {
    u8 pad0[0x1c0];
    u8 sub_1c0[0x3160 - 0x1c0];
    u8 sub_3160[0x1b0];
    struct Elem_20bf00 arr[12];
    u8 pad_7510[0x10];
    u8 sub_7520[0x1b0];
    u8 sub_76d0[0x1b0];
    u8 sub_7880[0x1b0];
    u8 sub_7a30[0x1b0];
    u8 sub_7be0[0x1b0];
    u8 sub_7d90[0x1b0];
    u8 sub_7f40[0x1b0];
    u8 sub_80f0[0x1b0];
    u8 sub_82a0[0x1b0];
    u8 sub_8450[0x1b0];
    u8 sub_8600[0x1b0];
    u8 sub_87b0[0x1b0];
    u8 sub_8960[0x1b0];
    u8 sub_8b10[0x1b0];
    u8 sub_8cc0[0x1b0];
    u8 sub_8e70[0x1b0];
    u8 sub_9020[0x1b0];
    u8 sub_91d0[0x1b0];
    u8 sub_9380[0x1b0];
    u8 sub_9530[0x1b0];
    u8 sub_96e0[0x1b0];
    u8 sub_9890[0x200];
    u8 sub_9a90[0x200];
    u8 sub_9c90[0x200];
    u8 sub_9e90[0x200];
    u8 sub_a090[0x200];
    u8 sub_a290[0x200];
    u8 sub_a490[0x200];
    u8 sub_a690[0x200];
    u8 sub_a890[0x200];
    u8 sub_aa90[0x200];
    u8 sub_ac90[0x200];
    u8 sub_ae90[0x200];
};

void func_0020BF00(struct Self_20bf00 *self, s32 flags) {
    struct Elem_20bf00 *p;
    void *s3160 = self->sub_3160;

    av1_fn_00343ab0(self->sub_ae90, 2);
    av1_fn_00343ab0(self->sub_ac90, 2);
    av1_fn_00343ab0(self->sub_aa90, 2);
    av1_fn_00343ab0(self->sub_a890, 2);
    av1_fn_00343ab0(self->sub_a690, 2);
    av1_fn_00343ab0(self->sub_a490, 2);
    av1_fn_00343ab0(self->sub_a290, 2);
    av1_fn_00343ab0(self->sub_a090, 2);
    av1_fn_00343ab0(self->sub_9e90, 2);
    av1_fn_00343ab0(self->sub_9c90, 2);
    av1_fn_00343ab0(self->sub_9a90, 2);
    av1_fn_00343ab0(self->sub_9890, 2);

    av1_fn_0033f4a0(self->sub_96e0, 2);
    av1_fn_0033f4a0(self->sub_9530, 2);
    av1_fn_0033f4a0(self->sub_9380, 2);
    av1_fn_0033f4a0(self->sub_91d0, 2);
    av1_fn_0033f4a0(self->sub_9020, 2);
    av1_fn_0033f4a0(self->sub_8e70, 2);
    av1_fn_0033f4a0(self->sub_8cc0, 2);
    av1_fn_0033f4a0(self->sub_8b10, 2);
    av1_fn_0033f4a0(self->sub_8960, 2);
    av1_fn_0033f4a0(self->sub_87b0, 2);
    av1_fn_0033f4a0(self->sub_8600, 2);
    av1_fn_0033f4a0(self->sub_8450, 2);
    av1_fn_0033f4a0(self->sub_82a0, 2);
    av1_fn_0033f4a0(self->sub_80f0, 2);
    av1_fn_0033f4a0(self->sub_7f40, 2);
    av1_fn_0033f4a0(self->sub_7d90, 2);
    av1_fn_0033f4a0(self->sub_7be0, 2);
    av1_fn_0033f4a0(self->sub_7a30, 2);
    av1_fn_0033f4a0(self->sub_7880, 2);
    av1_fn_0033f4a0(self->sub_76d0, 2);
    av1_fn_0033f4a0(self->sub_7520, 2);

    if ((s32)(unsigned long)self->arr != 0) {
        p = self->arr + 12;
        while (self->arr != p) {
            p--;
            PS2_CALLFN(void, (void *, s32), ((struct Vt_20bf00 *)PS2_PTR(p->vt))->fc)((u8 *)p + ((struct Vt_20bf00 *)PS2_PTR(p->vt))->d8, 0);
        }
    }

    av1_fn_0033f4a0(s3160, 2);
    av1_fn_00346140(self->sub_1c0, 2);
    av1_fn_0033f4a0(self, flags);
}
