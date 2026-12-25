#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x20]; s16 distance_delta; s16 pad22; s32 distance; } Methods;
typedef struct { u8 pad00[0x14]; s32 methods; } Path;

extern s32 av1_fn_002be098(s32 script, s32 stack);
extern f32 av1_fn_002be0f8(s32 script, s32 stack);
extern f32 av1_fn_002d27d0(const void *path); /* its length */
extern void av1_fn_002bdfe0(s32 script, s32 stack, f32 answer);

static __inline__ ps2_u128 with_x(ps2_u128 v, f32 x) { PS2_VU0J_SETI_K(x, v, x); return v; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }
static __inline__ ps2_u128 with_z(ps2_u128 v, f32 z) { PS2_VU0J_SETI_K(z, v, z); return v; }

static __inline__ ps2_u128 pop_vector(s32 script, s32 stack) {
    ps2_u128 start, x, y;
#if !defined(__mips__)
    start = PS2_U128_ZERO; /* the PS2 leaves the fourth lane as it was */
#endif
    x = with_x(start, av1_fn_002be0f8(script, stack));
    y = with_y(x, av1_fn_002be0f8(script, stack));
    return with_z(y, av1_fn_002be0f8(script, stack));
}
/* Asks a path how far along it the place nearest to a position is. */
static __inline__ f32 path_distance(s32 address, ps2_u128 position) {
    const Methods *methods = (const Methods *)PS2_PTR(((const Path *)PS2_PTR(address))->methods);
    return PS2_CALLFN(f32, (s32, ps2_u128), methods->distance)(address + methods->distance_delta, position);
}

/* Script op: how far along a path a position is, as a part of the whole length. */
void func_0017D8A8(s32 script, s32 stack) {
    s32 path = av1_fn_002be098(script, stack);
    ps2_u128 position;
    f32 distance, length;
    position = pop_vector(script, stack);
    distance = path_distance(path, position);
    length = av1_fn_002d27d0(PS2_PTR(path));
    av1_fn_002bdfe0(script, stack, distance / length);
}
