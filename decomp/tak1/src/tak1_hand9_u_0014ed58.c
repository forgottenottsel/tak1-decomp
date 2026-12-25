#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0014d430(s32, f32);

typedef struct { ps2_u128 center; s32 pad10; f32 radius; } Blast;
typedef struct { s32 pad00; s32 next; u8 pad08[8]; ps2_u128 pos; u8 pad20[0xb8]; f32 recovery; u8 padDC[0x18]; u8 immune; } Unit;

static __inline__ f32 length_sq(ps2_u128 v) {
    ps2_u128 one, sq;
    f32 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_V3(mul, xyzw, sq, v, v);
    PS2_VU0J_ONE(one);
    PS2_VU0J_ADDAY_T(acc, sq);
    PS2_VU0J_MADDZK_T(sq, one, acc, sq);
    PS2_VU0J_QMFC2(r, sq);
    return r;
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    return d;
}

static __inline__ s32 greater(f32 a, f32 b) {
    s32 yes = 1;
    if (!(a > b)) yes = 0;
    return yes;
}

static __inline__ s32 is_recovering(Unit *unit) { return greater(unit->recovery, 0.0f); }

static __inline__ f32 distance_sq(ps2_u128 a, ps2_u128 b) { return length_sq(vec_sub(b, a)); }

static __inline__ s32 is_hit(Unit *unit, Blast *blast, f32 radius_sq) {
    s32 hit = unit->immune == 0;
    if (is_recovering(unit) & 0xff) hit = 0;
    else if (greater(distance_sq(unit->pos, blast->center), radius_sq)) hit = 0;
    return hit;
}

/* On a blast message, damages every vulnerable unit of the list inside the blast radius. */
void func_0014ED58(s32 self, s32 message, Blast *blast) {
    if (message == 0x30016) {
        f32 radius_sq = blast->radius * blast->radius;
        Unit *unit;
        for (unit = (Unit *)PS2_PTR(*(s32 *)PS2_PTR(self + 0x1c)); unit != 0; unit = (Unit *)PS2_PTR(unit->next)) {
            if (is_hit(unit, blast, radius_sq)) av1_fn_0014d430(PS2_ADDR(unit), 0.25f);
        }
    }
}
