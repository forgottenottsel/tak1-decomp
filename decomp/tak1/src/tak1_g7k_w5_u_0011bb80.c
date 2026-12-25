#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 *av1_g_00421628;
extern u8 *av1_g_0042a8fc;
extern void av1_fn_00340200(u8 *self, s32 a1, s32 a2, s32 a3, s32 a4);

typedef struct {
    u8 pad0[0x28];
    s16 adj28;
    s16 pad2a;
    s32 fn2c;
} MgrVtab;

typedef struct {
    u8 pad0[0x38];
    s16 adj38;
    s16 pad3a;
    s32 fn3c;
    s16 adj40;
    s16 pad42;
    s32 fn44;
} SubVtab;

static inline u8 *get_mgr(void) {
    MgrVtab *vtab = *(MgrVtab **)av1_g_0042a8fc;
    return PS2_CALLFN(u8 *, (u8 *, s32), vtab->fn2c)(av1_g_0042a8fc + vtab->adj28, 0);
}

void func_0011BB80(u8 *a0) {
    u8 flag = a0[0x1b271] ^ 1;
    a0[0x1b271] = flag;
    if (flag != 0) {
        u8 *m = get_mgr();
        m[0x6e] = 1;
        m = get_mgr();
        {
            SubVtab *sub = *(SubVtab **)(m + 0x70);
            PS2_CALLFN(void, (u8 *, s32, s32, s32), sub->fn3c)(m + sub->adj38, 500, 200, 0);
        }
        av1_fn_00340200(a0 + 0x16b90, 0x2d, 0, 1, 1);
        av1_fn_00340200(a0 + 0x16d40, 0x2b, 0, 1, 1);
    } else {
        u8 *m = get_mgr();
        {
            SubVtab *sub = *(SubVtab **)(m + 0x70);
            PS2_CALLFN(void, (u8 *, s32), sub->fn44)(m + sub->adj40, 1);
        }
        m = get_mgr();
        m[0x6e] = 0;
        av1_fn_00340200(a0 + 0x16b90, 0x2e, 0, 1, 1);
        av1_fn_00340200(a0 + 0x16d40, 0x2c, 0, 1, 1);
    }
    av1_g_00421628[0xf9] = a0[0x1b271];
}
