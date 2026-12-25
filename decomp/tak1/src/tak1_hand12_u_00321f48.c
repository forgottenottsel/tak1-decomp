#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { u8 pad0[0x14]; s32 vtable; } Path;
typedef struct {
    s32 owner; s32 path; u8 pad8[8]; f32 distance; u8 pad14[4]; f32 cruise_speed; f32 wanted_speed; f32 speed;
    f32 acceleration; f32 friction; u8 pad2c[4]; ps2_u128 direction; ps2_u128 position; u8 pad50[0x10]; f32 radius;
    u8 pad64[8]; f32 waited; s32 state; u8 wrapped; u8 at_end; u8 pad76; u8 turns_back; u8 pad78; u8 is_plain; u8 pad7a[2];
    s32 vtable;
} Rider;

/* Virtual call: table entry at byte offset `off`, `this` adjusted by the entry's delta. */
#define ENTRY(w, off) ((const VEntry *)PS2_PTR((w)->vtable + (off)))
#define SELF(w, entry) (PS2_ADDR(w) + (entry)->delta)
#define VCALL(ret, types, w, off) PS2_CALLFN(ret, types, ENTRY(w, off)->fn)
#define PATH(self) ((Path *)PS2_PTR((self)->path))

extern f32 av1_fn_002d27d0(s32 path); /* its length */
extern s32 av1_fn_002d27d8(s32 path); /* whether it is closed */
extern ps2_u128 av1_fn_002d41a8(s32 path, f32 distance);
extern ps2_u128 av1_fn_002d4248(s32 path, f32 distance);
extern void av1_fn_002c3920(void *events, s32 id, s32 a2, s32 sender, s32 emitter);
extern u8 av1_g_004442a8[];

static __inline__ ps2_u128 path_position(Path *p, f32 distance) {
    return VCALL(ps2_u128, (s32, f32), p, 0x10)(SELF(p, ENTRY(p, 0x10)), distance);
}
static __inline__ ps2_u128 path_direction(Path *p, f32 distance) {
    return VCALL(ps2_u128, (s32, f32), p, 0x18)(SELF(p, ENTRY(p, 0x18)), distance);
}

/* Position and direction at the current distance. */
static __inline__ void place_on_path(Rider *self) {
    if (self->is_plain) {
        self->position = av1_fn_002d41a8(self->path, self->distance);
        self->direction = av1_fn_002d4248(self->path, self->distance);
    } else {
        self->position = path_position(PATH(self), self->distance);
        self->direction = path_direction(PATH(self), self->distance);
    }
}
static __inline__ void set_speed_now(Rider *self, f32 dt) {
    VCALL(void, (s32, f32), self, 0xa8)(SELF(self, ENTRY(self, 0xa8)), dt);
}
static __inline__ s32 emitter_of(s32 owner) { return owner != 0 ? owner + 0x200 : 0; }

/* Moves the rider along its path for one step; at the end it wraps around, turns back or stops with a sound. */
void func_00321F48(Rider *self, f32 dt) {
    self->distance += self->speed * dt;
    if (self->distance == av1_fn_002d27d0(self->path)) {
        if (!av1_fn_002d27d8(self->path) && !self->turns_back) self->at_end = 1;
    } else if (self->distance > av1_fn_002d27d0(self->path)) {
        if (av1_fn_002d27d8(self->path)) {
            self->distance -= av1_fn_002d27d0(self->path);
            if (self->radius != 0.0f) self->wrapped = 1;
        } else {
            if (self->turns_back) {
                self->speed = -self->cruise_speed;
                set_speed_now(self, dt);
            } else {
                self->acceleration = 0.0f;
                self->speed = 0.0f;
                self->distance = av1_fn_002d27d0(self->path);
            }
            av1_fn_002c3920(av1_g_004442a8, 0x2006d, 0, self->owner, emitter_of(self->owner));
        }
        self->at_end = 1;
    } else {
        if (self->distance <= 0.0f && self->speed < 0.0f) {
            self->distance = 0.0f;
            self->speed = self->cruise_speed;
            self->wanted_speed = self->cruise_speed;
        }
        self->at_end = 0;
    }
    place_on_path(self);
}
