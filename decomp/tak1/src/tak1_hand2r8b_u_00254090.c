#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct OPENTAK_PACKED {
    u16 count;
    u16 flags;
    u32 offs[1];
} RelocTbl_254090;

typedef struct OPENTAK_PACKED {
    u16 f0;
    u16 f2;
    u32 f4;
} Packed8_254090;

extern void av1_fn_0028df88(void *t);
extern void *av1_fn_0028e020(void *t, u32 idx);
extern void av1_fn_00254278(void *a0, s32 a1);
extern u8 av1_g_004374b0[];
typedef struct { u8 pad[0x38]; s32 p38; } G_254090;
extern void *av1_fn_00253cc0(void);

s32 func_00254090(void *a0_p, void *a1_p, void **out0, u32 *out1) {
    RelocTbl_254090 *a0 = (RelocTbl_254090 *)a0_p;
    Packed8_254090 *a1 = (Packed8_254090 *)a1_p;
    u16 i;
    av1_fn_0028df88(a0);
    for (i = 0U; (u32)i < (u32)a0->count; i++) {
        av1_fn_00254278(av1_fn_0028e020(a0, (u32)i), 1);
    }
    { G_254090 *g = (G_254090 *)(void *)av1_g_004374b0; g->p38 = PS2_ADDR(a0); }
    {
        u8 *r = (u8 *)av1_fn_00253cc0();
        if (r != 0) {
            *(void **)(r + 0x4c) = a0;
        }
    }
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}
