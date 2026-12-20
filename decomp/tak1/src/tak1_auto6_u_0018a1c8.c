#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Ent18A1C8 {
    s32 id;
    s32 n;
    f32 scale;
};

extern u8 av1_g_003e29b0[];

f32 func_0018A1C8(s32 id, s32 v)
{
    struct Ent18A1C8 *e;
    f32 r = 0.0f;

    e = (struct Ent18A1C8 *)av1_g_003e29b0;
    do {
        if (e->id == id) {
            r = (f32)v * 360.0f / (f32)e->n * e->scale;
        }
        e++;
    } while (e < (struct Ent18A1C8 *)av1_g_003e29b0 + 4);
    return r;
}
