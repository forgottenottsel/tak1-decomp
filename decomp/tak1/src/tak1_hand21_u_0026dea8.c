#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x40]; ps2_u128 position; } Body;
typedef struct { s32 body; u8 pad04[0x4c]; } Member;

typedef struct {
    u8 pad000[0x20];
    Member members[8]; /* 0x020 */
    s32 count;         /* 0x2a0 */
} Group;

typedef struct {
    ps2_u128 centre;
    f32 radius_squared;   /* 0x10 */
    u8 pad14[4];
    u8 remove_when_empty; /* 0x18 */
    u8 occupied;          /* 0x19 */
} Area;

/* Takes an area out of the list and frees it. */
extern void av1_fn_0026df90(void *group, void *area);
/* Switches an area off. */
extern void av1_fn_0026e1b8(void *group, void *area);

static __inline__ s32 member_count(const Group *group) { return group->count; }
static __inline__ f32 distance_squared(ps2_u128 a, ps2_u128 b) {
    f32 r;
    ps2_u128 one, d;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(d, one, acc, d);
    PS2_VU0J_QMFC2(r, d);
    return r;
}

/* Once no member of the group is inside an area any more, removes the area or switches it off. */
void func_0026DEA8(Group *group, Area *area) {
    s32 i;
    for (i = 0; i < member_count(group); i++) {
        const Body *body = (const Body *)PS2_PTR(group->members[i].body);
        if (distance_squared(body->position, area->centre) < area->radius_squared) return;
    }
    if (area->remove_when_empty) {
        av1_fn_0026df90(group, area);
    } else {
        area->occupied = 0;
        av1_fn_0026e1b8(group, area);
    }
}
