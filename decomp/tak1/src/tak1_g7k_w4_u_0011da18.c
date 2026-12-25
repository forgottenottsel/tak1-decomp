#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9bc[];
extern u8 *av1_g_00421550;
extern u8 *av1_gp_00421548;
extern u8 *av1_gp_00421598;
extern f32 av1_gp_004215c8;
extern u8 *av1_gp_00421508;

struct VTable {
    u8 pad00[0x38];
    s16 off38;
    s16 pad3a;
    s32 fn3c;
    u8 pad40[0x170];
    s16 off1b0;
    s16 pad1b2;
    s32 fn1b4;
    s16 off1b8;
    s16 pad1ba;
    s32 fn1bc;
};

static inline void call_3c(u8 *obj) {
    struct VTable *vt = *(struct VTable **)(obj + 0x1a0);
    void (*fn)(u8 *) = PS2_CALLFN(void, (u8 *), vt->fn3c);
    fn(obj + vt->off38);
}

static inline void call_1b4(u8 *obj) {
    struct VTable *vt = *(struct VTable **)(obj + 0x1a0);
    void (*fn)(u8 *) = PS2_CALLFN(void, (u8 *), vt->fn1b4);
    fn(obj + vt->off1b0);
}

static inline void call_1bc(u8 *obj) {
    struct VTable *vt = *(struct VTable **)(obj + 0x1a0);
    void (*fn)(u8 *) = PS2_CALLFN(void, (u8 *), vt->fn1bc);
    fn(obj + vt->off1b8);
}

void func_0011DA18(void) {
    f32 dt = av1_g_0043f9bc[0];
    s32 i;
    u8 **p1 = &av1_gp_00421598;
    u8 **p0 = &av1_gp_00421548;

    for (i = 0; i < 4; i++) {
        if (p0[i] != (u8 *)0) {
            call_3c(p0[i]);
        }
        if (p1[i] != (u8 *)0) {
            call_3c(p1[i]);
            if (*(f32 *)((u8 *)&av1_gp_004215c8 + i * 4) > 0.0f) {
                *(f32 *)((u8 *)&av1_gp_004215c8 + i * 4) -= dt;
                if (*(f32 *)((u8 *)&av1_gp_004215c8 + i * 4) <= 0.0f) {
                    call_1bc(p1[i]);
                    if (i == 2) {
                        call_1b4(av1_gp_00421508);
                        call_3c(av1_gp_00421508);
                        call_1bc(av1_g_00421550);
                    }
                }
            }
        }
    }
}
