#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Matrix3;
typedef struct { u8 pad00[0x40]; ps2_u128 pos; Matrix3 axes; } Object;
typedef struct { u8 pad00[0xc8]; s32 object; } Node;

extern s32 av1_gp_0042c480;
extern s32 av1_gp_0042c490;
extern const char av1_g_00423d08[];
extern const char av1_g_00423d18[];
extern const char av1_g_00423d28[];
extern s32 av1_fn_00288208(const char *name, void *object, void *handle, f32 volume, f32 pitch);
extern s32 av1_fn_002a2f48(const char *name, const void *pos, const void *speed, s32 a3, s32 a4, f32 delay, f32 volume, s32 a7,
                           f32 pitch, f32 range, s32 a10, s32 a11, s32 a12);

#define HORN (*(ps2_u128 *)PS2_PTR(PS2_ADDR(&av1_gp_0042c480)))
#define SPAWN(name, pos) av1_fn_002a2f48(name, pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0)

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ void set_x(ps2_u128 *v, f32 x) { ps2_u128 r = *v; PS2_VU0J_SETI_K(x, r, x); *v = r; }
static __inline__ ps2_u128 rotate(const Matrix3 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vec_make(x * m->m[0] + y * m->m[3] + z * m->m[6], x * m->m[1] + y * m->m[4] + z * m->m[7],
                    x * m->m[2] + y * m->m[5] + z * m->m[8]);
}

/* Script op: blows up both horns of the ram, one on each side of its head. */
void func_001690B0(const Node *self) {
    Object *ram = PS2_PTR(self->object);
    s32 i;
    if (!av1_gp_0042c490) {
        HORN = vec_make(0.0f, 0.871f, 0.44f);
        av1_gp_0042c490 = 1;
    }
    av1_fn_00288208(av1_g_00423d08, ram, 0, 1.0f, 0.0f);
    for (i = 0; i < 2; i++) {
        ps2_u128 pos;
        set_x(&HORN, i == 0 ? 0.2f : -0.2f);
        pos = vec_add(ram->pos, rotate(&ram->axes, HORN));
        SPAWN(av1_g_00423d18, &pos);
        SPAWN(av1_g_00423d28, &pos);
    }
}
