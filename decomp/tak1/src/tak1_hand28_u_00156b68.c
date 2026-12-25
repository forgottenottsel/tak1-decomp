/* Built with -fno-regmove, as its neighbours 0x156ce8 and 0x159f20: with register merging gcc drops the vmove before the lane
 * writes. No promoted function between 0x1517a8 and 0x1842d0 breaks with the flag, so none in this file does. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[4]; s32 kind; } Mode;
typedef struct { u8 pad0[0x21c]; s32 mode; } Level;
typedef struct { u8 pad0[0x80]; ps2_u128 speed; u8 pad90[0xd0]; u32 flags; } Thing;
typedef struct { u8 pad0[0x40]; ps2_u128 pos; u8 pad50[0x448]; s32 owner; u8 pad49c[0x148]; s32 kind; } Actor;

extern s32 av1_gp_00421f38;
extern u8 av1_g_004442a8[];
extern s32 av1_fn_0018e340(s32 memory, s32 kind, ps2_u128 pos, s32 owner);
extern s32 av1_fn_00182390(s32 parent, ps2_u128 pos, s32 owner, f32 delay);
extern void av1_fn_00190108(const void *position, const void *velocity, s32 owner, s32 sort, f32 speed);
extern s32 av1_fn_0021d158(s32 size);
extern void av1_fn_002c3920(void *dispatcher, s32 message, void *data, void *sender, s32 target);
extern void av1_fn_0032f820(s32 object);

static __inline__ ps2_u128 vec_zero(void) { ps2_u128 v; PS2_VU0J_VF0_VF0(sub, xyzw, v); return v; }
static __inline__ void vec_set_y(ps2_u128 *v, f32 y) {
    ps2_u128 r = *v;
    PS2_VU0J_SETI_K(y, r, y);
    *v = r;
}

/* Releases what the broken object holds. */
void func_00156B68(Actor *self) {
    switch (self->kind) {
    case 0xad: {
        Thing *thing = PS2_PTR(av1_fn_0018e340(av1_fn_0021d158(0x6d0), 13, self->pos, self->owner));
        thing->flags = (thing->flags & 0xffffff) | 0x20000000;
        break;
    }
    case 0x10:
        av1_fn_0032f820(av1_fn_00182390(0, self->pos, self->owner, 0.0f));
        if (((Mode *)PS2_PTR(((Level *)PS2_PTR(av1_gp_00421f38))->mode))->kind == 1) av1_fn_002c3920(av1_g_004442a8, 0x800e2, 0, self, 0);
        break;
    case 0x9d: {
        ps2_u128 speed = vec_zero();
        vec_set_y(&speed, 4.0f);
        av1_fn_00190108(&self->pos, &speed, self->owner, -1, 10.0f);
        break;
    }
    case 0x9f: {
        ps2_u128 speed = vec_zero();
        vec_set_y(&speed, 8.0f);
        ((Thing *)PS2_PTR(av1_fn_0018e340(av1_fn_0021d158(0x6d0), 42, self->pos, self->owner)))->speed = speed;
        break;
    }
    }
}
