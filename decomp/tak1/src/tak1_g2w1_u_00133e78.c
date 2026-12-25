#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0033f728(void);
extern void av1_fn_0033f760(void);
extern void av1_fn_00336230(void *a0, s32 a1, f32 f12);
extern void av1_fn_00336208(void *a0, s32 a1, f32 f12);
extern u8 *av1_gp_00421f38;
extern u8 *av1_g_00421f38;
extern void av1_fn_00335fb8(void *a0, u32 a1, s32 a2, s32 a3);

struct Vt_133e78 {
    u8 pad0[0x30];
    s16 d30;
    s16 p32;
    s32 f34;
    u8 pad38[0x100 - 0x38];
    s16 d100;
    s16 p102;
    s32 f104;
    u8 pad108[0x1c8 - 0x108];
    s16 d1c8;
    s16 p1ca;
    s32 f1cc;
    u8 pad1d0[0x330 - 0x1d0];
    s16 d330;
    s16 p332;
    s32 f334;
};

struct ItemA_133e78 {
    u8 pad0[0x1a0];
    s32 vt; /* struct Vt_133e78 * */
    u8 pad1a4[0x200 - 0x1a4];
};

struct ItemB_133e78 {
    u8 pad0[0x1a0];
    s32 vt; /* struct Vt_133e78 * */
    u8 pad1a4[0x1b0 - 0x1a4];
};

struct Self_133e78 {
    u8 pad0[0x1c0];
    struct ItemA_133e78 a[9];
    u8 menu[0x7430 - 0x13c0];
    struct ItemB_133e78 b[20];
    u8 pad95f0[0xa027 - 0x95f0];
    u8 mode;
};

#define FIELD_133e78(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define PTR_133e78(p, off) (*(u8 **)((u8 *)(p) + (off)))

void func_00133E78(struct Self_133e78 *self) {
    s32 i;
    s32 k;
    struct ItemA_133e78 *pa;
    struct ItemB_133e78 *pb;

    av1_fn_0033f728();
    av1_fn_0033f760();
    k = 0;
    do {
        av1_fn_00336230(self->menu, k, 1.0f);
        av1_fn_00336208(self->menu, k, 1.0f);
        k++;
    } while (k < 5);
    switch (self->mode) {
    case 0:
        av1_fn_00335fb8(self->menu, 3, FIELD_133e78(PTR_133e78(av1_gp_00421f38, 0x38d8), 0x1bc), 5);
        break;
    case 1:
        av1_fn_00335fb8(self->menu, 3, FIELD_133e78(PTR_133e78(av1_g_00421f38, 0x38d8), 0x1bc), 8);
        break;
    case 2:
        av1_fn_00335fb8(self->menu, 3, FIELD_133e78(PTR_133e78(av1_gp_00421f38, 0x38d8), 0x1bc), 0x1b);
        break;
    }
    for (i = 0; i < 9; i++) {
        pa = &self->a[i];
        PS2_CALLFN(void, (void *), ((struct Vt_133e78 *)PS2_PTR(pa->vt))->f34)((u8 *)pa + ((struct Vt_133e78 *)PS2_PTR(pa->vt))->d30);
        PS2_CALLFN(void, (void *), ((struct Vt_133e78 *)PS2_PTR(pa->vt))->f334)((u8 *)pa + ((struct Vt_133e78 *)PS2_PTR(pa->vt))->d330);
    }
    for (i = 0; i < 20; i++) {
        pb = &self->b[i];
        PS2_CALLFN(void, (void *), ((struct Vt_133e78 *)PS2_PTR(pb->vt))->f34)((u8 *)pb + ((struct Vt_133e78 *)PS2_PTR(pb->vt))->d30);
        PS2_CALLFN(void, (void *, f32, f32, f32, f32), ((struct Vt_133e78 *)PS2_PTR(pb->vt))->f104)((u8 *)pb + ((struct Vt_133e78 *)PS2_PTR(pb->vt))->d100, 0.0f, 0.0f, 0.0f, 0.0f);
        PS2_CALLFN(void, (void *), ((struct Vt_133e78 *)PS2_PTR(pb->vt))->f1cc)((u8 *)pb + ((struct Vt_133e78 *)PS2_PTR(pb->vt))->d1c8);
    }
}
