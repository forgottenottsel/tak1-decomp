#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An object of the game world, as far as it is used here. */
typedef struct {
    s32 type;              /* 0x00 */
    u8 pad04[0x2c];
    s32 vtable;            /* 0x30 */
    u8 pad34[0xc];
    ps2_u128 position;     /* 0x40 */
    u8 pad50[0x54];
    s32 params;            /* 0xa4 */
    u8 pada8[5];
    u8 mortal;             /* 0xad */
    u8 padae[2];
    s32 health;            /* 0xb0 */
    u8 padb4[0xb8];
    s32 flags;             /* 0x16c */
    u8 pad170[0xf8];
    s32 kind;              /* 0x268 */
    u8 pad26c[0x54];
    ps2_u128 angles;       /* 0x2c0 */
    u8 pad2d0[0x1c8];
    s32 room;              /* 0x498 */
} Object;

typedef struct { s32 object; u8 pad04[0x10]; s32 next; } Link;
typedef struct { u8 pad00[0x14]; s32 first; } World;

extern "C" {
extern s32 av1_g_0042ad84;      /* the world */
extern const s32 av1_g_0042c820[2];   /* type test: value, mask */
extern const char av1_g_004226e8[]; /* "sheep" */
extern const char av1_g_004240d8[]; /* "transform" */
extern const char av1_g_003f13b8[]; /* "environ\sheep\sheep.adb" */
extern f32 av1_fn_002be0f8(void *vm, void *context);
extern s32 av1_fn_002be098(void *vm, void *context);
extern s32 av1_fn_0018dfb0(const char *name, const char *model, const char *file, const ps2_u128 *position, s32 room, f32 yaw);
extern void av1_fn_002fece0(s32 params);
extern void av1_fn_0032f820(s32 object);
extern s32 av1_fn_002a2f48(const char *name, const void *position, s32 a2, s32 a3, s32 t0, f32 delay, f32 r, s32 t1, f32 g, f32 b,
                           s32 t2, s32 t3, s32 last);
extern void av1_fn_00288230(const char *name, ps2_u128 position, s32 a2);
extern void av1_fn_002dc8b8(s32 object, f32 delay);
}

#define OBJECT(address) ((Object *)PS2_PTR(address))
#define LINK(address) ((Link *)PS2_PTR(address))
#define WORLD ((World *)PS2_PTR(av1_g_0042ad84))
#define KIND_SHEEP_TARGET 14

static inline ps2_u128 with_x(ps2_u128 v, f32 f) { PS2_VU0J_SETI_K(x, v, f); return v; }
static inline ps2_u128 with_y(ps2_u128 v, f32 f) { PS2_VU0J_SETI_K(y, v, f); return v; }
static inline ps2_u128 with_z(ps2_u128 v, f32 f) { PS2_VU0J_SETI_K(z, v, f); return v; }
static inline f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }

static inline f32 distance_squared(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, d;
    f32 f;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_MADDZK(one, d);
    PS2_VU0J_QMFC2(f, one);
    return f;
}

/* The type test of living creatures: value, mask. */
static inline const s32 *creature_type() { return av1_g_0042c820; }
static inline bool is_type(const Object *object, const s32 *type) { return (object->type & type[1]) == type[0]; }
static inline bool is_dead(const Object *object) { return object->mortal && object->health < 1; }
static inline bool is_within(const ps2_u128 *a, ps2_u128 b, f32 reach) { return distance_squared(*a, b) < reach * reach; }

/* Turns on the given bits of an object's flags. */
static inline void add_flags(Object *object, s32 flags) { object->flags |= flags; }

static inline void object_start(s32 object) {
    s32 vtable = OBJECT(object)->vtable;
    PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(vtable + 0x174))(object + *(s16 *)PS2_PTR(vtable + 0x170));
}

/* Reads a point from the script, one number per axis. */
static inline ps2_u128 read_point(void *vm, void *context) {
    ps2_u128 v;
#if !defined(__mips__)
    v = PS2_U128_ZERO; /* retail starts from an unset vector and fills its three lanes */
#endif
    v = with_x(v, av1_fn_002be0f8(vm, context));
    v = with_y(v, av1_fn_002be0f8(vm, context));
    v = with_z(v, av1_fn_002be0f8(vm, context));
    return v;
}

/* Script call: turns every living creature of kind 14 around a point into a sheep. */
extern "C" void func_0017B580(void *vm, void *context) {
    ps2_u128 center;
    f32 reach;
    s32 node;

    center = read_point(vm, context);
    av1_fn_002be098(vm, context);
    reach = av1_fn_002be0f8(vm, context);
    node = WORLD->first;
    while (node != 0) {
        s32 self = LINK(node)->object;
        if (self != 0 && is_type(OBJECT(self), creature_type()) && OBJECT(self)->kind == KIND_SHEEP_TARGET) {
            if (!is_dead(OBJECT(self))) {
                if (is_within(&OBJECT(self)->position, center, reach)) {
                    s32 sheep = av1_fn_0018dfb0(av1_g_004226e8, av1_g_004226e8, av1_g_003f13b8, &OBJECT(self)->position, OBJECT(self)->room,
                                                lane_y(OBJECT(self)->angles));
                    av1_fn_002fece0(OBJECT(sheep)->params);
                    object_start(sheep);
                    add_flags(OBJECT(sheep), 0x20000);
                    av1_fn_0032f820(sheep);
                    av1_fn_002a2f48(av1_g_004240d8, &OBJECT(sheep)->position, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0);
                    av1_fn_00288230(av1_g_004240d8, OBJECT(sheep)->position, 0);
                    av1_fn_002dc8b8(self, 0.0f);
                }
            }
        }
        if (node != 0) node = LINK(node)->next;
        else node = WORLD->first;
    }
}
