#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002fc180(void *first, void *second, ps2_u128 point, ps2_u128 normal);
extern s32 av1_fn_00366510(void *contact, ps2_u128 *point, ps2_u128 *normal);
extern void av1_fn_00366fc8(void *contact, ps2_u128 point, ps2_u128 normal, f32 *first_depth, f32 *second_depth);
extern s32 av1_g_0042ad64;
extern s32 av1_g_0042c810;
extern s32 av1_g_0042c814;
extern s32 av1_gp_0042ad60;

typedef struct {
    s16 this_offset;
    s16 unk2;
    s32 call;
} Method;

typedef struct {
    u8 unk0[0x170];
    Method push;
    Method stop;
} BodyMethods;

typedef struct {
    u8 unk0[0x30];
    s32 vtable;
    u8 unk34[0x1bc];
    u8 mover[1];
} Body;

typedef struct {
    u8 unk0[0x20];
    s32 first;
    s32 second;
} Contact;

static __inline__ const BodyMethods *methods(const Body *body) { return (const BodyMethods *)PS2_PTR(body->vtable); }

static __inline__ void body_push(Body *body, ps2_u128 by) {
    const Method *push = &methods(body)->push;
    (void)PS2_CALLFN(s32, (s32, ps2_u128), push->call)(PS2_ADDR(body) + push->this_offset, by);
}

static __inline__ void body_stop(Body *body) {
    const Method *stop = &methods(body)->stop;
    PS2_CALLFN(void, (s32), stop->call)(PS2_ADDR(body) + stop->this_offset);
}

/* A vector times a number. */
static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 by) {
    ps2_u128 factor;
    ps2_u128 out;
    union { f32 value; s32 bits; } number;
    number.value = by;
    PS2_VU0J_QMTC2(factor, number.bits);
    PS2_VU0J_VBC(mul, x, xyzw, out, v, factor);
    return out;
}
/* A vector times a number, turned the other way. */
static __inline__ ps2_u128 vec_scale_back(ps2_u128 v, f32 by) {
    ps2_u128 factor;
    ps2_u128 out;
    PS2_VU0J_QMTC2(factor, -by);
    PS2_VU0J_VBC(mul, x, xyzw, out, v, factor);
    return out;
}

static __inline__ void set_both(s32 *first, s32 *second, s32 result) {
    *first = result;
    *second = result;
}

/* Two solid bodies touch: moves both out of each other, stops them and makes them bounce. */
s32 func_002FA6B8(void *self, const s32 *kinds, Contact *contact, s32 *first_result, s32 *second_result) {
    ps2_u128 point;
    ps2_u128 normal;
    f32 first_depth;
    f32 second_depth;
    Body *first;
    Body *second;

    (void)self;
    if ((kinds[0] & av1_g_0042c814) != av1_g_0042c810) return 0;
    if (!av1_fn_00366510(contact, &point, &normal)) {
        set_both(first_result, second_result, av1_gp_0042ad60);
        return 1;
    }
    av1_fn_00366fc8(contact, point, normal, &first_depth, &second_depth);
    first = (Body *)PS2_PTR(contact->first);
    second = (Body *)PS2_PTR(contact->second);
    body_push(first, vec_scale(normal, first_depth));
    body_push(second, vec_scale_back(normal, second_depth));
    body_stop(first);
    body_stop(second);
    av1_fn_002fc180(first->mover, second ? second->mover : NULL, point, normal);
    set_both(first_result, second_result, av1_g_0042ad64);
    return 1;
}
