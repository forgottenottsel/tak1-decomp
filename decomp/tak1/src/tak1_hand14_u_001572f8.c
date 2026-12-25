#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 adjust; s16 index; s32 call; } Method;
typedef struct {
    u8 pad000[0x30];
    s32 vtable;      /* 0x030 */
    u8 pad034[0x5c8];
    u8 breaks;       /* 0x5fc */
    u8 is_whole;     /* 0x5fd */
    u8 pad5fe[2];
    f32 full_time;   /* 0x600 */
    f32 time_left;   /* 0x604 */
} Breakable;

extern void av1_fn_002dc8b8(s32 self, f32 dt);
extern void av1_fn_002eff90(s32 self);
extern void av1_fn_0032a160(s32 self, const ps2_u128 *scale);
extern void av1_fn_0032a5e0(s32 self, const ps2_u128 *scale, s32, f32, f32);

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Breaks the object if it can break: hides it, shrinks it to nothing and restarts its timer. */
void func_001572F8(s32 self, f32 dt) {
    Breakable *object = (Breakable *)PS2_PTR(self);

    if (object->breaks) {
        const Method *m = (const Method *)PS2_PTR(object->vtable + 0x60);
        f32 tiny = 0.001f;
        ps2_u128 scale;
        PS2_CALLFN(void, (s32, s32), m->call)(self + m->adjust, 1);
        av1_fn_002eff90(self);
        scale = vector(tiny, tiny, tiny);
        av1_fn_0032a160(self, &scale);
        av1_fn_0032a5e0(self, &scale, 0, tiny, 0.0f);
        object->is_whole = 0;
        object->time_left = object->full_time;
    } else {
        av1_fn_002dc8b8(self, dt);
    }
}
