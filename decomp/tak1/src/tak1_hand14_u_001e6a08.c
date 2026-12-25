#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
/* A value of the character that other parts read and write through virtual functions. */
typedef struct { s32 value; s32 vtable; } Attribute;
typedef struct { u8 pad0[4]; s32 vtable; u8 pad8[0xa8]; u8 busy; } State;
typedef struct { u8 pad0[0x10]; s32 active; u8 pad14[0xc]; } Order;
typedef struct { s32 unk0; s32 body; u8 pad8[0x18]; ps2_u128 normal; u8 pad30[2]; u8 material; u8 pad33[0xd]; } Ground;
typedef struct { u8 pad0[0x320]; s32 next; } Animator;
typedef struct {
    u8 pad0[0x28]; s32 camera; u8 pad2c[0x14]; ps2_u128 position; u8 pad50[0x30]; ps2_u128 velocity; u8 pad90[0x1c0]; s32 flags;
    u8 pad254[0x130]; f32 heading; u8 pad388[0x68]; s32 on_ground; s32 ground; u8 pad3f8[0x1c]; s32 control; s32 order; s32 target;
    u8 pad420[0x3a28]; s32 animator; u8 pad3e4c[0x4dc]; s32 default_camera;
} Character;
typedef struct {
    s32 character; u8 pad4[0x310]; s32 state; s32 next_state; u8 pad31c[4]; State walk; u8 pad3d4[0x49c]; State ride; u8 pad924[0x34];
    State slide; u8 pada0c[0x34]; State ordered; u8 padaf4[0x6c]; State idle; u8 padc14[0x48]; State spin; u8 padd10[0xc4];
    State dive; u8 pade88[0x4c]; State swing; u8 padf88[0x44]; f32 heading; u8 padfd0[0x10]; s32 speed; u8 padfe4[5]; u8 unkfe9;
    u8 padfea[2]; u8 on_ground; u8 padfed[3]; s32 ground; u8 padff4[4]; s32 ground_height; u8 padffc[0x24]; ps2_u128 position;
    u8 pad1030[0x80]; ps2_u128 local_velocity; u8 pad10c0; u8 landed; u8 took_off; u8 unk10c3; u8 unk10c4; u8 pad10c5;
    u8 unk10c6; u8 pad10c7; s32 unk10c8; u8 pad10cc[0xc]; f32 rise; u8 pad10dc[0x68]; s32 unk1144; u8 pad1148[4]; s32 unk114c;
    s32 unk1150;
} Mover;

extern s32 av1_fn_001b4df8(void *state, void *order);
extern void av1_fn_001be1d8(s32 character, const char *name, s32 value, s32 flags);
extern void av1_fn_001be208(s32 character, const char *name, f32 value, s32 flags);
extern void av1_fn_001ed808(void *self);
extern void av1_fn_001f0920(void *self, s32 body);
extern void av1_fn_001f09f0(void *self, void *ground);
extern const s32 av1_gp_0042c8d0[2];
extern const char av1_g_003fce08[];
extern const char av1_g_00426178[];
extern const char av1_g_00426310[];
extern const char av1_g_00426ad0[];
extern const char av1_g_00426ae0[];

#define CHARACTER(m) ((Character *)PS2_PTR((m)->character))
#define ENTRY(vtable, offset) ((const VEntry *)PS2_PTR((vtable) + (offset)))

static __inline__ void attribute_set(s32 attribute, void *value) {
    const VEntry *set = ENTRY(((const Attribute *)PS2_PTR(attribute))->vtable, 8);
    PS2_CALLFN(void, (s32, void *), set->fn)(attribute + set->delta, value);
}
static __inline__ void attribute_get(s32 attribute, void *value) {
    const VEntry *get = ENTRY(((const Attribute *)PS2_PTR(attribute))->vtable, 0x10);
    PS2_CALLFN(void, (s32, void *), get->fn)(attribute + get->delta, value);
}
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ ps2_u128 zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
static __inline__ s32 is_kind(s32 kind) { return (kind & av1_gp_0042c8d0[1]) == av1_gp_0042c8d0[0]; }
static __inline__ s32 will_play(s32 animator, s32 motion) { return ((const Animator *)PS2_PTR(animator))->next == motion; }
static __inline__ void set_flag(s32 character, const char *name, u8 on) {
    s32 value = 0;

    if (on) value = 1;
    av1_fn_001be1d8(character, name, value, 0);
}
static __inline__ void choose_state(Mover *self, u8 *control, s32 ordered) {
    if (ordered) {
        *control = 0;
        attribute_set(CHARACTER(self)->control, control);
        self->next_state = PS2_ADDR(&self->ordered);
    } else if (self->ground != 0 && is_kind(*(const s32 *)PS2_PTR(self->ground))) {
        self->next_state = PS2_ADDR(&self->slide);
    } else if (!*control) {
        self->next_state = PS2_ADDR(&self->idle);
    } else {
        s32 animator = CHARACTER(self)->animator;

        if (will_play(animator, 0x14)) {
            self->next_state = PS2_ADDR(&self->spin);
        } else if (will_play(animator, 0x1a)) {
            self->next_state = PS2_ADDR(&self->dive);
        } else if (will_play(animator, 0x20)) {
            self->next_state = PS2_ADDR(&self->swing);
        } else if (will_play(animator, 0x21)) {
            self->next_state = PS2_ADDR(&self->swing);
        } else if (will_play(animator, 0x22)) {
            self->next_state = PS2_ADDR(&self->swing);
        } else if (will_play(animator, 0x23)) {
            self->next_state = PS2_ADDR(&self->swing);
        } else if (will_play(animator, 0x25)) {
            self->next_state = PS2_ADDR(&self->swing);
        } else {
            self->next_state = PS2_ADDR(&self->walk);
        }
    }
}

/* Starts moving the character: looks at the ground below it, clears the motion values and picks the first state.
   Returns that state. */
s32 func_001E6A08(Mover *self) {
    Order order;
    Ground ground;
    u8 control;
    s32 target;
    s32 ordered = 0;

    self->unk10c6 = 0;
    self->unk10c8 = 0;
    self->position = CHARACTER(self)->position;
    self->heading = CHARACTER(self)->heading;
    attribute_get(CHARACTER(self)->order, &order);
    if (order.active != 0) {
        ordered = av1_fn_001b4df8(&self->ordered, &order);
        order.active = 0;
        attribute_set(CHARACTER(self)->order, &order);
    }
    control = 1;
    if (!ordered) attribute_get(CHARACTER(self)->on_ground, &self->on_ground);
    else self->on_ground = 0;
    if (self->on_ground) {
        ground.body = 0;
        attribute_get(CHARACTER(self)->ground, &ground);
        if (ground.material == 0xff || lane_y(ground.normal) < 1e-06f) {
            self->on_ground = 0;
        } else {
            av1_fn_001f0920(self, ground.body);
            av1_fn_001f09f0(self, &ground);
            attribute_set(CHARACTER(self)->control, &control);
        }
    }
    if (!self->on_ground) {
        av1_fn_001f0920(self, 0);
        self->ground_height = 0;
        attribute_get(CHARACTER(self)->control, &control);
    }
    self->speed = 0;
    self->local_velocity = zero();
    self->rise = lane_y(CHARACTER(self)->velocity);
    self->unk114c = -1;
    self->landed = 0;
    self->took_off = 0;
    self->unk10c3 = 0;
    self->unk10c4 = 0;
    self->unkfe9 = 0;
    self->unk1150 = 0;
    CHARACTER(self)->flags &= 0xfffffffdU;
    av1_fn_001ed808(self);
    choose_state(self, &control, ordered);
    self->state = self->next_state;
    set_flag(self->character, av1_g_00426178, self->on_ground);
    set_flag(self->character, av1_g_00426310, control);
    av1_fn_001be208(self->character, av1_g_00426ad0, 0.0f, 0);
    av1_fn_001be208(self->character, av1_g_003fce08, 0.0f, 0);
    av1_fn_001be208(self->character, av1_g_00426ae0, 0.0f, 0);
    self->unk1144 = 0;
    {
        s32 state = self->state;
        const VEntry *start = ENTRY(((const State *)PS2_PTR(state))->vtable, 0x30);
        PS2_CALLFN(void, (s32), start->fn)(state + start->delta);
    }
    ((State *)PS2_PTR(self->state))->busy = 0;
    if (self->state == PS2_ADDR(&self->ride)) {
        CHARACTER(self)->camera = CHARACTER(self)->default_camera;
    } else {
        attribute_get(CHARACTER(self)->target, &target);
        if (target != 0) {
            const VEntry *camera = ENTRY(*(const s32 *)PS2_PTR(target), 0x30);
            CHARACTER(self)->camera = PS2_CALLFN(s32, (s32), camera->fn)(target + camera->delta);
        } else {
            CHARACTER(self)->camera = 0;
        }
    }
    return self->state;
}
