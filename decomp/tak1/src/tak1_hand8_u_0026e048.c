#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0043f9a0[];
extern void av1_fn_0026e690(s32 set, void *nearest, s32 part, f32 dt);

typedef struct Timer_26e048 {
    s32 pad00[7];
    f32 dt;         /* 0x1c */
} Timer_26e048;

typedef struct Entry_26e048 {
    s32 object;     /* 0x00 */
    s32 pad04;
    f32 radius;     /* 0x08 */
    s32 pad0c[2];
    f32 dist2;      /* 0x14 */
    s32 pad18[14];
} Entry_26e048;

typedef struct Set_26e048 {
    s32 pad00[8];
    Entry_26e048 entry[8];   /* 0x020 */
    s32 count;               /* 0x2a0 */
} Set_26e048;

typedef struct Group_26e048 {
    ps2_u128 pos;   /* 0x00 */
    s32 pad10;
    f32 radius;     /* 0x14 */
    s32 pad18;
    s32 parts;      /* 0x1c, 0x220 bytes each */
    s32 count;      /* 0x20 */
} Group_26e048;

/* |v|^2 as a float. */
static __inline__ f32 vec_len2(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    s32 bits;
    f32 sq;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(d, one, acc, d);
    PS2_VU0J_QMFC2(bits, d);
    PS2_FPU_MTC1(sq, bits);
    return sq;
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    return d;
}

/* Updates every part of a group against the nearest entry of a set that is in range. */
void func_0026E048(Set_26e048 *set, Group_26e048 *group) {
    Entry_26e048 *nearest = 0;
    s32 i;
    s32 k;
    f32 dt;
    for (i = 0; i < set->count; i++) {
        Entry_26e048 *e = &set->entry[i];
        f32 reach;
        e->dist2 = vec_len2(vec_sub(group->pos, *(ps2_u128 *)PS2_PTR(e->object + 64)));
        reach = e->radius + group->radius;
        if (e->dist2 < reach * reach) {
            if (nearest == 0 || e->dist2 < nearest->dist2) nearest = e;
        }
    }
    dt = ((Timer_26e048 *)(void *)av1_g_0043f9a0)->dt;
    for (k = 0; k < group->count; k++) av1_fn_0026e690(PS2_ADDR(set), nearest, group->parts + k * 544, dt);
}
