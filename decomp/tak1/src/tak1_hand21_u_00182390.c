#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 pad02; s32 fn; } Virtual;
typedef struct {
    u8 pad000[0x38];
    Virtual destroy;   /* 0x038 */
    u8 pad040[0x128];
    Virtual start;     /* 0x168 */
} Methods;
typedef struct {
    u8 pad000[0x10];
    u32 type_bits;     /* 0x010 */
    u8 pad014[0x1c];
    s32 methods;       /* 0x030 */
    u8 pad034[0xc];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x54];
    s32 model;         /* 0x0a4 */
    u8 pad0a8[0x17c];
    char type[0x44];   /* 0x224 */
    s32 type_id;       /* 0x268 */
    u8 pad26c[0x22c];
    s32 owner;         /* 0x498 */
    u8 pad49c[0x32c];
    s32 breed;         /* 0x7c8 */
    u8 pad7cc[0x3d];
    u8 is_quick;       /* 0x809 */
    u8 is_armed;       /* 0x80a */
    u8 pad80b[7];
    u8 is_waiting;     /* 0x812 */
    u8 pad813[0x4d];
    f32 heading;       /* 0x860 */
} Gremlin;
typedef struct { u8 pad000[0x24c]; s32 players[2]; s32 count; /* 0x254 */ } Players;
typedef struct { f32 m[9]; } Mat3;
typedef struct { f32 s, c; } SineCosine;

enum { BREED_PLAIN, BREED_BOMB, BREED_FLY, BREED_STRONG };

extern s32 av1_gp_00421f38;          /* the players */
extern const char av1_g_003f9790[];  /* the script every gremlin runs */
extern const char av1_g_00421b80[];  /* "gremlin" */
extern const char av1_g_00422498[];  /* "gremlinbomb" */
extern const char av1_g_004225d0[];  /* "gremlinstrong" */
extern const char av1_g_00424420[];  /* "gremlinfly" */
extern f32 av1_fn_0037cdc8(f32 y, f32 x); /* atan2 */
extern s32 av1_fn_001524d8(const char *type);
extern void av1_fn_00152578(u32 *bits, const char *type);
extern s32 av1_fn_001525f8(const char *type);
extern s32 av1_fn_001c1950(ps2_u128 position);
extern void av1_fn_001c7a58(s32 list, void *object);
extern void av1_fn_002dca58(void *object, ps2_u128 position, const void *rotation);
extern void av1_fn_002fec78(s32 model, const char *script, s32 how);
extern void av1_fn_00324dc0(void *object, const char *name);
extern void av1_fn_0038131c(char *to, const char *from);

#define METHODS(self) ((const Methods *)PS2_PTR((self)->methods))
#define THIS(self, method) (PS2_ADDR(self) + METHODS(self)->method.delta)

static __inline__ f32 vec_x(ps2_u128 v) { f32 x; PS2_VU0J_QMFC2(x, v); return x; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ f32 flat_length_squared(ps2_u128 v) {
    ps2_u128 d;
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_VBC(add, z, x, d, d, d);
    return vec_x(d);
}
/* From the VU0 micro program at 0xd0. */
static __inline__ void rotation_y(Mat3 *r, f32 angle) {
    SineCosine sc;
    PS2_VU0J_MICRO2(sc.s, sc.c, 0xd0, angle);
    r->m[0] = sc.c; r->m[1] = 0.0f; r->m[2] = -sc.s;
    r->m[3] = 0.0f; r->m[4] = 1.0f; r->m[5] = 0.0f;
    r->m[6] = sc.s; r->m[7] = 0.0f; r->m[8] = sc.c;
}
static __inline__ const Gremlin *first_player(void) {
    const Players *players = (const Players *)PS2_PTR(av1_gp_00421f38);
    const Gremlin *found = 0;
    if (players->count) found = (const Gremlin *)PS2_PTR(players->players[0]);
    return found;
}
static __inline__ s32 object_start(Gremlin *self) { return PS2_CALLFN(s32, (s32), METHODS(self)->start.fn)(THIS(self, start)); }
static __inline__ void object_delete(Gremlin *self) { PS2_CALLFN(void, (s32, s32), METHODS(self)->destroy.fn)(THIS(self, destroy), 3); }
static __inline__ void add_type(Gremlin *self, const char *type) {
    u32 bits[2];
    av1_fn_00152578(bits, type);
    self->type_bits |= bits[0];
}

/* Makes a gremlin of one of eleven kinds at a position, facing a heading, or the player when that is 0. */
s32 func_00182390(s32 kind, ps2_u128 position, s32 owner, f32 heading) {
    Mat3 facing;
    const char *type;
    s32 breed = BREED_PLAIN;
    Gremlin *self;

    if (heading == 0.0f) {
        ps2_u128 to = vec_sub(first_player()->position, position);
        if (flat_length_squared(to) > 0.0f) heading = av1_fn_0037cdc8(vec_x(to), vec_z(to));
    }
    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3:
        type = av1_g_00421b80;
        breed = BREED_PLAIN;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        type = av1_g_004225d0;
        breed = BREED_STRONG;
        break;
    case 8:
    case 9:
        type = av1_g_00424420;
        breed = BREED_FLY;
        break;
    case 10:
        type = av1_g_00422498;
        breed = BREED_BOMB;
        break;
#if !defined(__mips__)
    default: type = av1_g_00421b80; break; /* the PS2 leaves the type unset */
#endif
    }
    self = (Gremlin *)PS2_PTR(av1_fn_001525f8(type));
    if (self == 0) return 0;
    rotation_y(&facing, heading);
    av1_fn_002dca58(self, position, &facing);
    av1_fn_00324dc0(self, type);
    self->owner = owner;
    if (kind == 5 || kind == 7 || kind == 2 || kind == 3 || kind == 9) self->is_quick = 1;
    if (kind == 6 || kind == 7) self->is_armed = 1;
    if (kind == 1 || kind == 3) self->is_waiting = 1;
    self->breed = breed;
    if (!object_start(self)) {
        if (self != 0) object_delete(self);
        self = 0;
    } else {
        av1_fn_0038131c(self->type, type);
        self->type_id = av1_fn_001524d8(type);
        add_type(self, type);
        av1_fn_002fec78(self->model, av1_g_003f9790, 0);
    }
    self->heading = heading;
    av1_fn_001c7a58(av1_fn_001c1950(position) + 0x3e50, self);
    return PS2_ADDR(self);
}
