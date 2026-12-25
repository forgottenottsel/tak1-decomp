#include "ps2_types.h"

#if defined(__GNUC__) && (__GNUC__ < 3) && !defined(__clang__)
typedef u32 ot_uptr;
#else
typedef uintptr_t ot_uptr;
#endif

typedef struct {
    u8 pad[2];
    u16 flags;
    u32 val;
} OPENTAK_PACKED Hdr_0028B078;

s32 func_0028B078(u32 *a0, Hdr_0028B078 *a1, u32 **a2, u32 *a3) {
    u32 i;
    *a2 = a0;
    *a3 = a1->val;
    if (a0[0] == 0xfeedbeefU) {
        a0[8] = (u32)(ot_uptr)a0 + a0[8];
        if (a0[9] == 0) {
            a0[9] = 0;
        } else {
            a0[9] = (u32)(ot_uptr)a0 + a0[9];
        }
        if (a0[10] == 0) {
            a0[10] = 0;
        } else {
            a0[10] = (u32)(ot_uptr)a0 + a0[10];
        }
        if (a0[6] == 0) {
            a0[11] = 0;
            a0[12] = 0;
        } else {
            a0[11] = (u32)(ot_uptr)a0 + a0[11];
            a0[12] = (u32)(ot_uptr)a0 + a0[12];
            for (i = 0; i < a0[6]; i++) {
                ((u32 *)(ot_uptr)a0[11])[i] = a0[12] + ((u32 *)(ot_uptr)a0[11])[i];
            }
        }
        for (i = 0; i < a0[5]; i++) {
            s32 *e = (s32 *)(ot_uptr)(i * 0x14 + a0[10]);
            if (e[4] == 3) {
                if (e[3] != -1) {
                    e[3] = ((s32 *)(ot_uptr)a0[11])[e[3]];
                } else {
                    e[3] = 0;
                }
            }
        }
        if (a0[13] == 0) {
            a0[13] = 0;
        } else {
            a0[13] = (u32)(ot_uptr)a0 + a0[13];
            a0[14] = (u32)(ot_uptr)a0 + a0[14];
            for (i = 0; i < a0[7]; i++) {
                ((u32 *)(ot_uptr)a0[13])[i] = a0[14] + ((u32 *)(ot_uptr)a0[13])[i];
            }
        }
    }
    a1->flags &= (u16)~1U;
    return 1;
}
