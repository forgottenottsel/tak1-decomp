#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b860;
extern f32 av1_fn_002be0f8(s32 script, s32 args);
extern void av1_fn_00329d08(s32 actor, f32 yaw, f32 speed, f32 delay);

typedef struct { f32 m[9]; } Matrix3;   /* rows: right, up, forward */
typedef struct { s16 delta; s16 index; s32 code; } Virtual;
typedef struct { u8 pad000[0x1c0]; Virtual move_to; } ActorMethods;
typedef struct { u8 pad000[0x104]; u32 flags; } Pad;
typedef struct { u8 pad00[0xc8]; s32 actor; } Script;
typedef struct {
    u8 pad00[0x30];
    s32 methods;
    u8 pad34[0xc];
    ps2_u128 position;   /* 0x40 */
    Matrix3 facing;      /* 0x50 */
    u8 pad74[0x30];
    s32 pad;             /* 0xa4: Pad */
} Actor;

static __inline__ f32 to_radians(f32 degrees) { return av1_g_0042b860 * degrees; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 rotate(const ps2_u128 *p, const Matrix3 *m) {
    ps2_u128 v = *p;
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m->m[0] + y * m->m[3] + z * m->m[6], x * m->m[1] + y * m->m[4] + z * m->m[7], x * m->m[2] + y * m->m[5] + z * m->m[8]);
}

static __inline__ u32 pad_flags(const Actor *actor) { return ((const Pad *)PS2_PTR(actor->pad))->flags; }

/* Script command: sends the actor a step in the direction held on the pad, turned to face that way. Running steps are longer. */
void func_001629E8(s32 script, s32 args) {
    ps2_u128 step;
    f32 yaw;
    f32 speed = av1_fn_002be0f8(script, args);
    const Actor *actor = (const Actor *)PS2_PTR(((const Script *)PS2_PTR(script))->actor);
    const Virtual *move_to;

    switch (pad_flags(actor) & 0x7c) {
    case 0x08:
        step = vec_make(-0.5f, 0.0f, 0.5f);
        yaw = to_radians(-45.0f);
        break;
    case 0x10:
        step = (pad_flags(actor) & 2) ? vec_make(-1.2f, 0.0f, 0.0f) : vec_make(-0.7f, 0.0f, 0.0f);
        yaw = to_radians(-90.0f);
        break;
    case 0x20:
        step = vec_make(-0.32f, 0.0f, -0.6f);
        yaw = to_radians(-135.0f);
        break;
    case 0x0c:
        step = vec_make(0.5f, 0.0f, 0.5f);
        yaw = to_radians(45.0f);
        break;
    case 0x14:
        step = (pad_flags(actor) & 2) ? vec_make(1.2f, 0.0f, 0.0f) : vec_make(0.7f, 0.0f, 0.0f);
        yaw = to_radians(90.0f);
        break;
    case 0x24:
        step = vec_make(0.32f, 0.0f, -0.6f);
        yaw = to_radians(135.0f);
        break;
    case 0x44:
        step = (pad_flags(actor) & 2) ? vec_make(0.0f, 0.0f, -1.3f) : vec_make(0.0f, 0.0f, -0.9f);
        yaw = to_radians(180.0f);
        break;
    default:
        step = vec_make(0.0f, 0.0f, 0.0f);
        yaw = 0.0f;
        break;
    }
    step = rotate(&step, &actor->facing);
    step = vec_add(step, actor->position);
    move_to = &((const ActorMethods *)PS2_PTR(actor->methods))->move_to;
    PS2_CALLFN(void, (s32, const ps2_u128 *, f32), move_to->code)(PS2_ADDR(actor) + move_to->delta, &step, speed);
    av1_fn_00329d08(PS2_ADDR(actor), yaw, speed, 0.0f);
}
