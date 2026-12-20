#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00441410[];
extern s32 av1_fn_002178f0(u8 *a0);

typedef struct { u8 pad[176]; } Item176_2b2ed0;

void *func_002B2ED0(void) {
    u8 *s0 = (u8 *)PS2_PTR(PS2_ADDR(av1_g_00441410));
    u8 *obj = (u8 *)PS2_PTR(av1_fn_002178f0(s0));
    u8 *a0;
    u16 gen;
    if (obj == NULL) {
        return NULL;
    }
    a0 = s0 - 8;
    *(s16 *)(obj + 0x18) = (s16)((Item176_2b2ed0 *)obj - (Item176_2b2ed0 *)PS2_PTR(*(s32 *)(a0 + 4)));
    gen = *(u16 *)(a0 + 0x30);
    *(u16 *)(a0 + 0x30) = (u16)(gen + 1U);
    *(u16 *)(obj + 0x1a) = gen;
    if (*(s32 *)(obj + 0x18) == 0) {
        gen = *(u16 *)(a0 + 0x30);
        *(u16 *)(a0 + 0x30) = (u16)(gen + 1U);
        *(u16 *)(obj + 0x1a) = gen;
    }
    return obj;
}
