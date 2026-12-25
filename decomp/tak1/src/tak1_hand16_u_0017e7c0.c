#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void *vm, void *context);
extern s32 av1_fn_002be150(void *vm, void *context, u8 *must_free);
extern void av1_fn_0021d2b8(s32 string);
extern void av1_fn_002273c0(s32 a0, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, ps2_u128 position);
extern s32 av1_fn_002a2f48(s32 name, void *position, s32 a2, s32 a3, s32 t0, s32 t1, f32 delay, f32 r, f32 g, f32 b, s32 t2, s32 t3, s32 last); /* starts an effect, returns it */
extern void av1_fn_002c3b48(void *queue, s32 message, void *data, void *sender);
extern s32 av1_g_0042820c; /* camera */
extern u8 av1_g_004442a8[]; /* message queue */

typedef struct { u8 pad00[0xc8]; s32 self; } Vm;
typedef struct { ps2_u128 q; } Vector;
/* Data of message 0x30016. */
typedef struct {
    Vector position;
    f32 x, y, z;       /* 0x10 */
    u8 flag;           /* 0x1c */
} EffectMessage;

static __inline__ void set_x(ps2_u128 *v, f32 f) { PS2_VU0J_SETI_K(x, *v, f); }
static __inline__ void set_y(ps2_u128 *v, f32 f) { PS2_VU0J_SETI_K(y, *v, f); }
static __inline__ void set_z(ps2_u128 *v, f32 f) { PS2_VU0J_SETI_K(z, *v, f); }

/* Script call: plays the named effect at a point, tells the listeners about it and shakes the camera. */
void func_0017E7C0(void *vm, void *context) {
    void *body = PS2_PTR(((const Vm *)vm)->self);
    f32 z = av1_fn_002be0f8(vm, context);
    f32 y = av1_fn_002be0f8(vm, context);
    f32 x = av1_fn_002be0f8(vm, context);
    Vector position;
    u8 must_free;
    s32 name;
    set_z(&position.q, av1_fn_002be0f8(vm, context));
    set_y(&position.q, av1_fn_002be0f8(vm, context));
    set_x(&position.q, av1_fn_002be0f8(vm, context));
    name = av1_fn_002be150(vm, context, &must_free);
    av1_fn_002a2f48(name, &position, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
    {
        EffectMessage message;
        message.flag = 1;
        message.position = position;
        message.x = x;
        message.y = y;
        message.z = z;
        av1_fn_002c3b48(av1_g_004442a8, 0x30016, &message, body);
    }
    av1_fn_002273c0(av1_g_0042820c, 0.6f, 0.25f, 20.0f, 3.0f, 15.0f, position.q);
    if (must_free) av1_fn_0021d2b8(name);
}
