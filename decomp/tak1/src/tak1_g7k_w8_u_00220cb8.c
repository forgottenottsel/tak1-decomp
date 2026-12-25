#include "ps2_types.h"

typedef struct {
    u32 vals[0x228 / 4];
} Row220CB8;

extern void *av1_gp_00427ea0;
extern s32 av1_gp_00427eb0;

f32 func_00220CB8(s32 a0) {
    s32 i;
    u32 sum;
    Row220CB8 *row;

    if (av1_gp_00427ea0 == 0) {
        return 0.0f;
    }

    row = &((Row220CB8 *)av1_gp_00427ea0)[a0];
    sum = 0;
    for (i = 0; i < 0xf; i++) {
        if (i != av1_gp_00427eb0) {
            sum = sum + row->vals[i];
        }
    }
    return (f32)sum * 2.4220301e-07f;
}
