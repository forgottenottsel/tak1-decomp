#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad00[0x34]; Vec3 position, velocity; u8 pad4c[0x68]; s32 owner; s32 bone; } Attachment;
typedef struct { u8 pad00[0xc]; s32 skeleton; } Model;
typedef struct { u8 pad00[0xa4]; s32 model; } Actor;

extern s32 av1_fn_002be098(void *script, s32 argument);                     /* takes an object */
extern f32 av1_fn_002be0f8(void *script, s32 argument);                     /* takes a number */
extern s32 av1_fn_002be150(void *script, s32 argument, u8 *is_temporary);   /* takes a string */
extern s32 av1_fn_002c0900(s32 skeleton, s32 *bone, const char *name);      /* finds a bone by name */
extern void av1_fn_0021d348(void *memory);                                  /* frees memory */

static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 with_x(ps2_u128 v, f32 x) { PS2_VU0J_SETI_K(x, v, x); return v; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }
static __inline__ ps2_u128 with_z(ps2_u128 v, f32 z) { PS2_VU0J_SETI_K(z, v, z); return v; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Writes a vector to memory and hands the result back, as the game's assignment does. */
static __inline__ Vec3 store(Vec3 *to, ps2_u128 v) {
    PS2_MMI_SW_W0(&to->x, v);
    to->y = lane_y(v);
    to->z = lane_z(v);
    return *to;
}
static __inline__ void set_position(Attachment *item, ps2_u128 position) { store(&item->position, position); }
static __inline__ void set_velocity(Attachment *item, ps2_u128 velocity) { store(&item->velocity, velocity); }

/* Script function: attaches an item to an actor, at a bone when a name is given, with an offset (x, y, z). */
void func_0016F2B8(void *script, s32 argument) {
    Attachment *item = (Attachment *)PS2_PTR(av1_fn_002be098(script, argument));
    Actor *owner = (Actor *)PS2_PTR(av1_fn_002be098(script, argument));
    u8 is_temporary;
    const char *name = (const char *)PS2_PTR(av1_fn_002be150(script, argument, &is_temporary));
    ps2_u128 blank, only_x, x_and_y, offset;
    s32 bone;

#if !defined(__mips__)
    blank = PS2_U128_ZERO; /* the console leaves the fourth lane as it was */
#endif
    only_x = with_x(blank, av1_fn_002be0f8(script, argument));
    x_and_y = with_y(only_x, av1_fn_002be0f8(script, argument));
    offset = with_z(x_and_y, av1_fn_002be0f8(script, argument));
    bone = 0;
    if (name && *name) av1_fn_002c0900(((const Model *)PS2_PTR(owner->model))->skeleton, &bone, name);
    item->bone = bone;
    set_position(item, offset);
    set_velocity(item, vector(0.0f, 0.0f, 0.0f));
    item->owner = PS2_ADDR(owner);
    if (is_temporary && name) av1_fn_0021d348((void *)name);
}
