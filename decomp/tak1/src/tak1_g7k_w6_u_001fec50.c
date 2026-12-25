#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 *av1_fn_00203560(u8 *a0, s32 a1, s32 a2);
extern s32 av1_fn_001be138(s32 a0, u8 *a1, const char *a2, s32 a3);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

extern u8 av1_g_003fdcd0[];
extern u8 av1_g_00402418[];
extern u8 av1_g_00402500[];
extern u8 av1_g_00402518[];
extern u8 av1_g_00402530[];
extern u8 av1_g_004270a0[];
extern u8 av1_g_004270a8[];
extern u8 av1_g_004270b0[];
extern u8 av1_g_004270b8[];
extern u8 av1_g_004270c0[];
extern u8 av1_g_004270c8[];
extern u8 av1_g_004270d0[];
extern u8 av1_g_004270d8[];
extern u8 av1_g_004270e0[];

typedef struct {
    u8 b[8];
} Mfp8;

typedef struct {
    s32 vt;
    s32 obj; /* u8 * */
    Mfp8 mfp;
} Del;

u8 *func_001FEC50(u8 *self, s32 a1, s32 a2) {
    Mfp8 t0, t1, t2, t3, t4, t5, t6, t7, t8;
    u8 *d1;
    u8 *d2;

    d1 = self + 0x108;
    d2 = self + 0x118;
    av1_fn_00203560(self, a1, a2);

    t0 = *(const Mfp8 *)av1_g_004270a0;
    *(void **)(self + 0x4) = av1_g_00402418;
    ((Del *)(self + 0xa8))->vt = PS2_ADDR(av1_g_00402530);
    ((Del *)(self + 0xa8))->obj = PS2_ADDR(self);
    ((Del *)(self + 0xa8))->mfp = t0;

    t1 = *(const Mfp8 *)av1_g_004270a8;
    ((Del *)(self + 0xb8))->vt = PS2_ADDR(av1_g_00402518);
    ((Del *)(self + 0xb8))->obj = PS2_ADDR(self);
    ((Del *)(self + 0xb8))->mfp = t1;

    t2 = *(const Mfp8 *)av1_g_004270b0;
    ((Del *)(self + 0xc8))->vt = PS2_ADDR(av1_g_00402518);
    ((Del *)(self + 0xc8))->obj = PS2_ADDR(self);
    ((Del *)(self + 0xc8))->mfp = t2;

    t3 = *(const Mfp8 *)av1_g_004270b8;
    ((Del *)(self + 0xd8))->vt = PS2_ADDR(av1_g_00402518);
    ((Del *)(self + 0xd8))->obj = PS2_ADDR(self);
    ((Del *)(self + 0xd8))->mfp = t3;

    t4 = *(const Mfp8 *)av1_g_004270c0;
    ((Del *)(self + 0xe8))->vt = PS2_ADDR(av1_g_00402518);
    ((Del *)(self + 0xe8))->obj = PS2_ADDR(self);
    ((Del *)(self + 0xe8))->mfp = t4;

    t5 = *(const Mfp8 *)av1_g_004270c8;
    ((Del *)(self + 0xf8))->vt = PS2_ADDR(av1_g_00402518);
    ((Del *)(self + 0xf8))->obj = PS2_ADDR(self);
    ((Del *)(self + 0xf8))->mfp = t5;

    ((Del *)d1)->vt = PS2_ADDR(av1_g_00402500);
    av1_fn_00380e38(&t6, 0, 8);
    ((Del *)d1)->obj = 0;
    ((Del *)d1)->mfp = t6;

    ((Del *)d2)->vt = PS2_ADDR(av1_g_00402500);
    av1_fn_00380e38(&t7, 0, 8);
    ((Del *)d2)->obj = 0;
    ((Del *)d2)->mfp = t7;

    t8 = *(const Mfp8 *)av1_g_004270d0;
    ((Del *)d1)->obj = PS2_ADDR(self);
    ((Del *)d1)->mfp = t8;
    av1_fn_001be138(*(s32 *)self, d1, (const char *)av1_g_003fdcd0, 0);

    t8 = *(const Mfp8 *)av1_g_004270d8;
    ((Del *)d2)->obj = PS2_ADDR(self);
    ((Del *)d2)->mfp = t8;
    av1_fn_001be138(*(s32 *)self, d2, (const char *)av1_g_004270e0, 0);

    return self;
}
