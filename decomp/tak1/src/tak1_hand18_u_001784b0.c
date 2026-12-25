#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 adjust; s16 index; s32 call; } Method;
typedef struct { u8 pad00[0xa8]; Method moved; } ObjectVtable;
typedef struct { f32 m[3][3]; } Matrix3;
typedef struct { u8 pad00[0xc8]; s32 owner; } Script;
typedef struct {
    u8 pad000[0x30];
    s32 vtable;          /* 0x030 */
    u8 pad034[0xc];
    ps2_u128 position;   /* 0x040 */
    Matrix3 rotation;    /* 0x050 */
    u8 pad074[0x30];
    s32 animator;        /* 0x0a4 */
} Object;

extern const char av1_g_00424090[]; /* "egg%d%d" */
extern void av1_fn_00177e50(s32 column, s32 row, ps2_u128 *slot);
extern s32 av1_fn_002be530(const void *script, s32 index, const char *name);
extern s32 av1_fn_003821d0(char *out, const char *format, ...);

#define COLUMNS 4
#define ROWS 4

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 rotate(const Matrix3 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vector(x * m->m[0][0] + y * m->m[1][0] + z * m->m[2][0],
                  x * m->m[0][1] + y * m->m[1][1] + z * m->m[2][1],
                  x * m->m[0][2] + y * m->m[1][2] + z * m->m[2][2]);
}
static __inline__ void object_moved(s32 address) {
    const ObjectVtable *v = (const ObjectVtable *)PS2_PTR(((const Object *)PS2_PTR(address))->vtable);
    PS2_CALLFN(void, (s32), v->moved.call)(address + v->moved.adjust);
}

/* Script command: moves every egg the owner carries along to its slot on the owner. */
void func_001784B0(const Script *script, s32 index) {
    char name[16];
    ps2_u128 slot;
    s32 column, row;
    const Object *owner = (const Object *)PS2_PTR(script->owner);

    for (column = 0; column < COLUMNS; column++) {
        for (row = 0; row < ROWS; row++) {
            s32 address;
            Object *egg;
            av1_fn_003821d0(name, av1_g_00424090, column, row);
            address = av1_fn_002be530(script, index, name);
            egg = (Object *)PS2_PTR(address);
            if (egg != 0 && egg->animator != 0) {
                av1_fn_00177e50(column, row, &slot);
                egg->position = add(owner->position, rotate(&owner->rotation, slot));
                object_moved(address);
            }
        }
    }
}
