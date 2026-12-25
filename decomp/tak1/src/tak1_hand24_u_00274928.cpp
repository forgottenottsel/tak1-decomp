#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_new.h"

extern "C" {
extern void av1_fn_00275050(void *self, u32 index, s32 kind, s32 flags, const ps2_u128 *from, const ps2_u128 *to, f32 start, f32 length);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);
}

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

struct Track {
    u8 data[0x24];
    Track() {}
};

struct Mark {
    s32 value;
    Mark() {}
};

#define TRACK_COUNT 5

struct Rig {
    ps2_u128 home;
    f32 near_value;    /* 0x10 */
    f32 far_value;     /* 0x14 */
    f32 slow;          /* 0x18 */
    f32 fast;          /* 0x1c */
    f32 scale;         /* 0x20 */
    u8 pad24[0xc];
    ps2_u128 position; /* 0x30 */
    ps2_u128 extent;   /* 0x40 */
    Track tracks[TRACK_COUNT]; /* 0x50 */
    Mark marks[TRACK_COUNT];   /* 0x104 */
    u8 pad118[0x138];
    s32 queue[TRACK_COUNT];    /* 0x250 */
    Rig();
};

inline Rig::Rig() {
    ps2_u128 from;
    ps2_u128 to;
    s32 count;
    s32 i;

    home = vec_make(148.0f, 176.0f, 180.0f);
    scale = 1.0f;
    near_value = 0.1f;
    far_value = 500.0f;
    slow = 0.2f;
    fast = 0.4f;
    position = home;
    extent = vec_make(0.25f, 0.25f, 0.25f);
    av1_fn_00380e38(tracks, 0, sizeof(tracks));
    from = vec_make(783.89795f, 490.066f, 782.696f);
    to = vec_make(0.48600003f, 0.43200004f, 0.43400002f);
    av1_fn_00275050(this, 0, 1, 1, &from, &to, 1.0f, 1.0f);
    from = vec_make(-103.772f, 128.638f, -59.1549f);
    to = vec_make(0.28054905f, 0.24211767f, 0.2959216f);
    av1_fn_00275050(this, 1, 1, 1, &from, &to, 4.0f, 6.0f);
    count = 0;
    for (i = 0; i < TRACK_COUNT; i++) {
        if (count < TRACK_COUNT) queue[count++] = 0;
    }
}

extern "C" Rig *func_00274928(Rig *self);
extern "C" Rig *func_00274928(Rig *self) { return new (self) Rig; }
