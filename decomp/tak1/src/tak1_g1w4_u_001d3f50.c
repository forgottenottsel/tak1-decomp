#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9c0;
extern void av1_fn_001f4060(void *self, void *a1);
extern void av1_fn_001f40b0(void *self, void *a1);
extern u8 av1_g_004262f0[];
extern u8 av1_g_00426310[];
extern void av1_fn_001be1d8(void *a0, const void *a1, s32 a2, s32 a3);
extern void *av1_fn_001b94d0(void *p);
extern s64 av1_fn_00122e28(void *a0, s32 a1, s32 a2);
extern void av1_fn_001b9458(void *p, void *v);
extern s32 av1_fn_001c19a0(void *self, u16 ch, s32 a2, s32 a3, s32 t0, s32 useFilter);

struct Vt10_1d3f50 {
    u8 pad0[0x10];
    s16 d10;
    s16 p12;
    s32 f14;
};

struct Vt08_1d3f50 {
    u8 pad0[0x8];
    s16 d8;
    s16 pa;
    s32 fc;
};

struct Obj424_1d3f50 {
    u8 pad0[4];
    s32 vt; /* struct Vt10_1d3f50 * */
};

struct Obj414_1d3f50 {
    u8 pad0[4];
    s32 vt; /* struct Vt08_1d3f50 * */
};

struct Owner_1d3f50 {
    u8 pad0[0x414];
    s32 p414; /* struct Obj414_1d3f50 * */
    u8 pad418[0x424 - 0x418];
    s32 p424; /* struct Obj424_1d3f50 * */
};

struct Sub_1d3f50 {
    u8 pad0[0xe8];
    u8 fe8[0x210 - 0xe8];
    u8 f210[0x2b0 - 0x210];
    u8 f2b0[0x308 - 0x2b0];
    f32 f308;
    u8 pad30c[0xfec - 0x30c];
    u8 ffec;
};

struct Self_1d3f50 {
    s32 owner; /* struct Owner_1d3f50 * */
    u8 pad4[4];
    u8 f8[0x10];
    s32 f18;
    u8 pad1c[0x9c - 0x1c];
    s32 sub; /* struct Sub_1d3f50 * */
    u8 pada0[0xd8 - 0xa0];
    u8 fd8[0x20];
    u8 ff8[0x48];
    f32 f140;
    u8 pad144[0xc];
    f32 f150;
    f32 f154;
    f32 f158;
    u8 pad15c[8];
    f32 f164;
    s32 f168;
    s32 f16c;
};

void func_001D3F50(struct Self_1d3f50 *self) {
    u8 tmp;

    self->f140 = av1_g_0043f9c0;
    self->f16c &= ~0x10;
    self->f16c &= ~0x1;
    av1_fn_001f4060(((struct Sub_1d3f50 *)PS2_PTR(self->sub))->fe8, ((struct Sub_1d3f50 *)PS2_PTR(self->sub))->f210);
    av1_fn_001f40b0(((struct Sub_1d3f50 *)PS2_PTR(self->sub))->fe8, ((struct Sub_1d3f50 *)PS2_PTR(self->sub))->f2b0);
    PS2_CALLFN(void, (void *, void *), ((struct Vt10_1d3f50 *)PS2_PTR(((struct Obj424_1d3f50 *)PS2_PTR(((struct Owner_1d3f50 *)PS2_PTR(self->owner))->p424))->vt))->f14)((u8 *)PS2_PTR(((struct Owner_1d3f50 *)PS2_PTR(self->owner))->p424) + ((struct Vt10_1d3f50 *)PS2_PTR(((struct Obj424_1d3f50 *)PS2_PTR(((struct Owner_1d3f50 *)PS2_PTR(self->owner))->p424))->vt))->d10, &self->f150);
    self->f154 = self->f150;
    self->f158 = self->f150;
    self->f16c &= ~0x8;
    if (((struct Sub_1d3f50 *)PS2_PTR(self->sub))->ffec != 0) {
        self->f16c |= 0x4;
        self->f18 = PS2_ADDR(self->ff8);
        av1_fn_001be1d8((struct Owner_1d3f50 *)PS2_PTR(self->owner), av1_g_004262f0, 0, 0);
        self->f164 = 0.0f;
    } else {
        self->f16c &= ~0x4;
        self->f18 = PS2_ADDR(self->fd8);
        if (av1_fn_00122e28(av1_fn_001b94d0((struct Owner_1d3f50 *)PS2_PTR(self->owner)), 0, 0) != 0) {
            self->f164 = 0.0f;
            av1_fn_001be1d8((struct Owner_1d3f50 *)PS2_PTR(self->owner), av1_g_004262f0, 1, 0);
        } else {
            self->f164 = ((struct Sub_1d3f50 *)PS2_PTR(self->sub))->f308;
            av1_fn_001be1d8((struct Owner_1d3f50 *)PS2_PTR(self->owner), av1_g_004262f0, 1, 0);
        }
    }
    self->f168 = 0;
    av1_fn_001b9458((struct Owner_1d3f50 *)PS2_PTR(self->owner), self->f8);
    av1_fn_001be1d8((struct Owner_1d3f50 *)PS2_PTR(self->owner), av1_g_00426310, 1, 0);
    av1_fn_001c19a0((struct Owner_1d3f50 *)PS2_PTR(self->owner), 0x100, 1, 1, 0, 1);
    tmp = 1;
    PS2_CALLFN(void, (void *, void *), ((struct Vt08_1d3f50 *)PS2_PTR(((struct Obj414_1d3f50 *)PS2_PTR(((struct Owner_1d3f50 *)PS2_PTR(self->owner))->p414))->vt))->fc)((u8 *)PS2_PTR(((struct Owner_1d3f50 *)PS2_PTR(self->owner))->p414) + ((struct Vt08_1d3f50 *)PS2_PTR(((struct Obj414_1d3f50 *)PS2_PTR(((struct Owner_1d3f50 *)PS2_PTR(self->owner))->p414))->vt))->d8, &tmp);
}
