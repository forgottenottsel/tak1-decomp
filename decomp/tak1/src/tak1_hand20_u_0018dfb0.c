#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 adjust; s16 pad; s32 fn; } Method;

typedef struct {
    u8 pad000[0x38];
    Method destroy; /* 0x038 */
    u8 pad040[0x128];
    Method start;   /* 0x168: 0 when the object cannot be used */
} Methods;

typedef struct {
    u8 pad000[0x10];
    u32 type_bits;  /* 0x010 */
    u8 pad014[0x1c];
    s32 methods;    /* 0x030 */
    u8 pad034[0x70];
    s32 model;      /* 0x0a4 */
    u8 pad0a8[0x17c];
    char type[0x44]; /* 0x224 */
    s32 type_id;    /* 0x268 */
    u8 pad26c[0x22c];
    s32 owner;      /* 0x498 */
} Object;

/* 3x3 matrix, one row after the other: right, up, forward. */
typedef struct { f32 m[9]; } Mat3;

extern const char av1_g_00424790[]; /* "banana tree" */
extern s32 av1_fn_001525f8(const char *type);
extern s32 av1_fn_001524d8(const char *type);
extern void av1_fn_00152578(u32 *bits, const char *type);
extern void av1_fn_002dca58(void *self, ps2_u128 position, const void *facing);
extern void av1_fn_00324dc0(void *self, const char *name);
extern void av1_fn_00324df0(void *self, const char *model);
extern void av1_fn_002fec78(s32 model, const char *script, s32 a2);
extern char *av1_fn_0038131c(char *to, const char *from);
extern s32 av1_fn_00385298(const char *a, const char *b);

#define METHODS(object) ((const Methods *)PS2_PTR((object)->methods))
#define THIS(object, method) (PS2_ADDR(object) + METHODS(object)->method.adjust)

/* From the VU0 micro program at 0xd0. */
static __inline__ void sine_cosine(f32 angle, f32 *s, f32 *c) {
    f32 sine, cosine;
    PS2_VU0J_MICRO2(sine, cosine, 0xd0, angle);
    *s = sine;
    *c = cosine;
}

static __inline__ void rotation_y(Mat3 *r, f32 angle) {
    struct { f32 s, c; } sc;
    f32 s, c;
    sine_cosine(angle, &sc.s, &sc.c);
    s = sc.s;
    c = sc.c;
    r->m[0] = c; r->m[1] = 0.0f; r->m[2] = -s;
    r->m[3] = 0.0f; r->m[4] = 1.0f; r->m[5] = 0.0f;
    r->m[6] = s; r->m[7] = 0.0f; r->m[8] = c;
}
static __inline__ s32 object_start(Object *self) { return PS2_CALLFN(s32, (s32), METHODS(self)->start.fn)(THIS(self, start)); }
static __inline__ void object_delete(Object *self) { PS2_CALLFN(void, (s32, s32), METHODS(self)->destroy.fn)(THIS(self, destroy), 3); }
static __inline__ void add_type(Object *self, const char *type) {
    u32 bits[4];
    av1_fn_00152578(bits, type);
    self->type_bits |= bits[0];
}

/* Makes an object of a type at a place, turned by an angle, and runs a script on it. 0 when there is no such type or the
 * object does not start. */
s32 func_0018DFB0(const char *type, const char *name, const char *script, const ps2_u128 *position, s32 owner, f32 angle) {
    Object *self = (Object *)PS2_PTR(av1_fn_001525f8(type));
    if (self == 0) return 0;
    {
        Mat3 facing;
        rotation_y(&facing, angle);
        av1_fn_002dca58(self, *position, &facing);
    }
    av1_fn_00324dc0(self, name);
    av1_fn_00324df0(self, name);
    self->owner = owner;
    if (!object_start(self)) {
        object_delete(self);
        self = 0;
    } else {
        av1_fn_0038131c(self->type, type);
        self->type_id = av1_fn_001524d8(type);
        add_type(self, type);
        if (script != 0 && *script != 0) av1_fn_002fec78(self->model, script, 0);
    }
    if (av1_fn_00385298(type, av1_g_00424790) == 0) av1_fn_00324dc0(self, type);
    return PS2_ADDR(self);
}
