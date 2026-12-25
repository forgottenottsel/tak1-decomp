#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { u8 pad0[0x14]; s32 vtable; } Path;
typedef struct {
    s32 owner; s32 path; u8 pad8[8]; f32 distance; u8 pad14[4]; f32 cruise_speed; f32 wanted_speed; f32 speed;
    f32 acceleration; f32 friction; u8 pad2c[4]; ps2_u128 direction; ps2_u128 position; u8 pad50[0x10]; f32 radius;
    u8 pad64[8]; f32 waited; s32 state; u8 wrapped; u8 at_end; u8 keeps_orientation; u8 turns_back; u8 faces_movement; u8 is_plain; u8 drops_on_ground; u8 pad7b;
    s32 vtable;
} Rider;

/* Virtual call: table entry at byte offset `off`, `this` adjusted by the entry's delta. */
#define ENTRY(w, off) ((const VEntry *)PS2_PTR((w)->vtable + (off)))
#define SELF(w, entry) (PS2_ADDR(w) + (entry)->delta)
#define VCALL(ret, types, w, off) PS2_CALLFN(ret, types, ENTRY(w, off)->fn)
#define PATH(self) ((Path *)PS2_PTR((self)->path))

extern void *av1_fn_002d2be0(void); /* the list of all paths */
extern s32 av1_fn_002d2fc8(void *paths, s32 name, s32 a2);
extern void av1_fn_0030ba40(void *settings);
extern void av1_fn_0030ba48(void *settings, void *section);
extern s32 av1_fn_0030ba50(void *settings, void *key, void *short_key);
extern f32 av1_fn_0030ba78(void *settings, void *key, void *short_key);
extern s32 av1_fn_0030baa0(void *settings, void *key, void *short_key);
extern s32 av1_fn_00385298(s32 a, void *b); /* strcmp */
extern u8 av1_g_0042cf10[];
extern u8 av1_g_0042b1b0[];
extern u8 av1_g_0042b1c0[];
extern u8 av1_g_0042b1d0[];
extern u8 av1_g_0042b240[];
extern u8 av1_g_0042b248[];
extern u8 av1_g_0042b258[];
extern u8 av1_g_00414bd8[];
extern u8 av1_g_0042b268[];
extern u8 av1_g_0042b278[];
extern u8 av1_g_0042b288[];
extern u8 av1_g_0042b298[];
extern u8 av1_g_0042b2a8[];
extern u8 av1_g_00414bf0[];
extern u8 av1_g_0042b2b8[];
extern u8 av1_g_00414c08[];
extern u8 av1_g_0042b2c8[];
extern u8 av1_g_00414c20[];
extern u8 av1_g_0042b2d8[];
extern u8 av1_g_00414c38[];
extern u8 av1_g_0042b2e8[];
extern u8 av1_g_00414c50[];
extern u8 av1_g_00414c70[];
extern const f32 av1_g_0042b2f8; /* what the reader returns for a missing number */

#define SETTINGS ((void *)av1_g_0042cf10)
#define NO_NUMBER av1_g_0042b2f8
#define NO_INTEGER 0x7fffffff

static __inline__ ps2_u128 path_position(Path *p, f32 distance) {
    return VCALL(ps2_u128, (s32, f32), p, 0x10)(SELF(p, ENTRY(p, 0x10)), distance);
}
static __inline__ ps2_u128 path_direction(Path *p, f32 distance) {
    return VCALL(ps2_u128, (s32, f32), p, 0x18)(SELF(p, ENTRY(p, 0x18)), distance);
}
static __inline__ void read_flag(u8 *out, void *key, void *short_key) {
    s32 value = av1_fn_0030ba50(SETTINGS, key, short_key);
    if (value != NO_INTEGER) *out = value != 0;
}

/* Reads the "path_info" settings: which path to ride (by name, or the first one) and how to move along it. */
void func_00321868(Rider *self) {
    s32 name;
    f32 value;

    av1_fn_0030ba40(SETTINGS);
    av1_fn_0030ba48(SETTINGS, av1_g_0042b1b0);
    self->path = 0;
    name = av1_fn_0030baa0(SETTINGS, av1_g_0042b1c0, av1_g_0042b1c0);
    if (name == 0 || *(const s8 *)PS2_PTR(name) == 0 || av1_fn_00385298(name, av1_g_0042b1d0) == 0) return;
    if (av1_fn_00385298(name, av1_g_0042b240) != 0) {
        self->path = av1_fn_002d2fc8(av1_fn_002d2be0(), name, -1);
        if (self->path == 0) self->path = *(const s32 *)av1_fn_002d2be0();
    }
    if (self->path == 0) return;
    value = av1_fn_0030ba78(SETTINGS, av1_g_0042b248, av1_g_0042b258);
    if (value != NO_NUMBER) self->speed = value;
    value = av1_fn_0030ba78(SETTINGS, av1_g_00414bd8, av1_g_0042b268);
    if (value != NO_NUMBER) {
        self->wanted_speed = value;
        self->cruise_speed = value;
    }
    value = av1_fn_0030ba78(SETTINGS, av1_g_0042b278, av1_g_0042b288);
    if (value != NO_NUMBER) self->acceleration = value;
    value = av1_fn_0030ba78(SETTINGS, av1_g_0042b298, av1_g_0042b2a8);
    if (value != NO_NUMBER) self->friction = value;
    value = av1_fn_0030ba78(SETTINGS, av1_g_00414bf0, av1_g_0042b2b8);
    if (value != NO_NUMBER) self->radius = value;
    read_flag(&self->drops_on_ground, av1_g_00414c08, av1_g_0042b2c8);
    read_flag(&self->keeps_orientation, av1_g_00414c20, av1_g_0042b2d8);
    read_flag(&self->turns_back, av1_g_00414c38, av1_g_0042b2e8);
    read_flag(&self->faces_movement, av1_g_00414c50, av1_g_00414c70);
    self->position = path_position(PATH(self), self->distance);
    self->direction = path_direction(PATH(self), self->distance);
}
