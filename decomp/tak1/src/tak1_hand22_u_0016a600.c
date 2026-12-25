#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 script, s32 stack);
extern void av1_fn_002bdf98(s32 script, s32 stack, s32 result);
extern s32 av1_fn_0029c508(const void *name, s32 owner, ps2_u128 position, ps2_u128 normal, f32 delay);
extern void av1_fn_0029be90(s32 effect, s32 owner, ps2_u128 position, ps2_u128 normal, f32 delay);
extern const char av1_g_003f9458[]; /* "Mummy_Fire_Small" */

typedef struct { f32 x, y, z; } Vec3;
typedef struct { s16 delta; s16 pad02; s32 run; } Method;
typedef struct { u8 pad00[0x10]; Method kind; } SurfaceMethods; /* 0x10 */
typedef struct {
    s32 type;       /* 0x00 */
    u8 pad04[0x5c];
    s32 methods;    /* 0x60 */
} Surface;
typedef struct { u8 pad00[0x78]; s32 effect; } Burning;
typedef struct {
    s32 surface;    /* 0x00 */
    u8 pad04[0x28];
    s32 burning;    /* 0x2c */
} Target;
typedef struct {
    s32 target;     /* 0x00 */
    s32 pad04;
    s32 owner;      /* 0x08 */
    s32 position;   /* 0x0c: Vec3 */
    s32 normal;     /* 0x10: Vec3 */
} Hit;

enum { KIND_WORLD, KIND_ACTOR };

static __inline__ const Surface *surface_of(const Target *target) { return (const Surface *)PS2_PTR(target->surface); }
static __inline__ s32 surface_kind(s32 surface) {
    const Method *m = &((const SurfaceMethods *)PS2_PTR(((const Surface *)PS2_PTR(surface))->methods))->kind;
    return PS2_CALLFN(s32, (s32), m->run)(surface + m->delta);
}
/* Three floats at any address, as a vector. */
static __inline__ ps2_u128 load_vector(const Vec3 *at) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, at);
    return v;
}

/* Script function: handles a fire hit; answers 1 for two types of surface, else 0. */
void func_0016A600(s32 script, s32 stack) {
    const Hit *hit = (const Hit *)PS2_PTR(av1_fn_002be098(script, stack));
    const Target *target = (const Target *)PS2_PTR(hit->target);

    if (surface_kind(target->surface) == KIND_WORLD) {
        s32 type = surface_of(target)->type;
        if (type == 8 || type == 27) av1_fn_002bdf98(script, stack, 1);
    } else if (surface_kind(target->surface) == KIND_ACTOR) {
        const Vec3 *position = (const Vec3 *)PS2_PTR(hit->position);
        const Vec3 *normal = (const Vec3 *)PS2_PTR(hit->normal);
        av1_fn_0029c508(av1_g_003f9458, hit->owner, load_vector(position), load_vector(normal), 0.0f);
        av1_fn_0029be90(((const Burning *)PS2_PTR(target->burning))->effect, hit->owner, load_vector(position), load_vector(normal), 0.0f);
        av1_fn_002bdf98(script, stack, 0);
    } else {
        av1_fn_002bdf98(script, stack, 0);
    }
}
