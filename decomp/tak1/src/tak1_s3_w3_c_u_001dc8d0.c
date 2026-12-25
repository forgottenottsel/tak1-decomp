#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} VtblEntry;

typedef struct {
    u8 pad0[4];
    s32 vtbl; /* u8 * */
    u8 pad8[1];
    u8 f9;
    u8 pada[2];
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1c[0x58];
    s32 f74; /* u8 * */
    u8 pad78[0xc];
    s32 f84; /* u8 * */
    s32 f88; /* u8 * */
    u8 pad8c[0x68];
    s32 ff4; /* u8 * */
} Obj1DC8D0;

extern s32 av1_fn_002c6370(void *a0, const char *a1, s32 a2);
extern void *av1_g_0042ae8c;
extern u8 av1_g_00426578[];
extern u8 av1_g_00426588[];

void func_001DC8D0(Obj1DC8D0 *a0) {
    VtblEntry *vt;

    a0->fc = 0;
    vt = (VtblEntry *)(((u8 *)PS2_PTR(a0->vtbl)) + 0xe8);
    PS2_CALLFN(void, (void *), vt->fn)((u8 *)a0 + vt->delta);
    a0->f9 = 0;
    a0->ff4 = PS2_ADDR((u8 *)a0 + 0xf8);
    a0->f74 = PS2_ADDR((u8 *)a0 + 0x108);
    a0->f84 = PS2_ADDR((u8 *)a0 + 0x118);
    a0->f88 = PS2_ADDR((u8 *)a0 + 0x128);
    a0->f18 = 0;
    a0->f10 = av1_fn_002c6370(av1_g_0042ae8c, (const char *)av1_g_00426578, -1);
    a0->f14 = av1_fn_002c6370(av1_g_0042ae8c, (const char *)av1_g_00426588, -1);
}
