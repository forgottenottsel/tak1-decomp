#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void av1_fn_00203a00(void *a0, void *a1);
extern void av1_fn_001b9458(void *owner, void *p);
extern void av1_fn_001b9498(void *owner, f32 *a1, f32 *a2);
extern void av1_fn_001dbe18(void *self, f32 x, f32 y);
extern s32 av1_fn_001b9470(void *owner, s32 a1);
extern u8 av1_g_00426520[];
extern void av1_fn_001be1d8(void *a0, void *a1, s32 a2, s32 a3);
extern void av1_fn_001c19a0(void *a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern void av1_fn_001dc030(void *a0);
extern void av1_fn_001dc090(void *a0);

struct BodyVt_1dbcd0 {
    u8 pad0[0x10];
    s16 d10;
    s16 p12;
    s32 f14;
};

struct Body_1dbcd0 {
    u8 pad0[4];
    s32 vt; /* struct BodyVt_1dbcd0 * */
    u8 pad8[0x587 - 8];
    u8 flag;
};

struct Obj_1dbcd0 {
    s32 owner;
    u8 pad04[4];
    u8 area8[0x10];
    s32 p18; /* u8 * */
    s32 p1c; /* u8 * */
    u8 pad20[0x9c - 0x20];
    s32 body; /* struct Body_1dbcd0 * */
    u8 pada0[0xc0 - 0xa0];
    u8 areac0[0x20];
    u8 pade0[0x150 - 0xe0];
    s32 mode;
    u8 swimming;
    u8 pad155[3];
    f32 depth;
    u8 pad15c[0x168 - 0x15c];
    f32 f168;
    u8 pad16c[0x194 - 0x16c];
    s32 f194;
};

void func_001DBCD0(struct Obj_1dbcd0 *self) {
    f32 xy[2];
    f32 y;

    av1_fn_00203a00((u8 *)PS2_PTR(self->body) + 8, (u8 *)PS2_PTR(self->body) + 0x34);
    PS2_CALLFN(void, (void *), ((struct BodyVt_1dbcd0 *)PS2_PTR(((struct Body_1dbcd0 *)PS2_PTR(self->body))->vt))->f14)((u8 *)PS2_PTR(self->body) + ((struct BodyVt_1dbcd0 *)PS2_PTR(((struct Body_1dbcd0 *)PS2_PTR(self->body))->vt))->d10);
    av1_fn_001b9458(PS2_PTR(self->owner), self->area8);
    av1_fn_001b9498(PS2_PTR(self->owner), &xy[0], &xy[1]);
    y = xy[1];
    av1_fn_001dbe18(self, xy[0], y);
    if (((struct Body_1dbcd0 *)PS2_PTR(self->body))->flag != 0) {
        self->p18 = PS2_ADDR((u8 *)self + 0xe0);
        self->p1c = PS2_ADDR((u8 *)self + 0xc0);
        if (av1_fn_001b9470(PS2_PTR(self->owner), 2) != 0) {
            self->swimming = 1;
        } else {
            self->swimming = 0;
        }
        self->f194 = 0;
        self->depth = self->f168;
        self->mode = 3;
        av1_fn_001be1d8(PS2_PTR(self->owner), av1_g_00426520, 2, 0);
        av1_fn_001c19a0(PS2_PTR(self->owner), 0x1f00, 1, 1, 0, 1);
    } else {
        if (av1_fn_001b9470(PS2_PTR(self->owner), 2) != 0) {
            av1_fn_001dc030(self);
        } else {
            av1_fn_001dc090(self);
        }
        av1_fn_001c19a0(PS2_PTR(self->owner), 0x2000, 1, 1, 0, 1);
    }
}
