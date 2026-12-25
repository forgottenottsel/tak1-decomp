#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x; f32 y; f32 z; } Vec3;
typedef struct { s32 kind; Vec3 position; s32 p1[2]; Vec3 angles; s32 p2[7]; } LightDesc;
typedef struct { u8 p0[0x2c]; u8 active; u8 p1[7]; u8 fade; } Sound;
typedef struct { u8 p0[0x2c]; s32 flags; } Owner;
typedef struct { u8 p0[8]; s32 owner; u8 p1[0x2c]; s32 light; u8 p2[0x14]; ps2_u128 position; ps2_u128 rotation; u8 p3[0x1c]; Vec3 angles; u8 p4[0x48]; f32 event_time; u32 flags; u8 p5[0xd8]; s32 event; } Cutscene;
extern u8 av1_g_00440c20[];
extern void av1_fn_0010b388(void *self);
extern s32 av1_fn_0010b550(void *self);
extern void av1_fn_0010bbd0(void *self, f32 time);
extern void av1_fn_0010c270(void *self);
extern s32 av1_fn_0010c350(void *self);
extern s32 av1_fn_0010c550(void *self);
extern s32 av1_fn_0010c618(void *self);
extern s32 av1_fn_0010c7a8(void *self);
extern s32 av1_fn_0010cbc8(void *self);
extern void av1_fn_002a01f0(void *angles);
extern s32 av1_fn_002a02a8(void *desc);
extern s32 av1_fn_002a0400(s32 light, const void *position);
extern s32 av1_fn_002a0528(s32 light, const void *angles);
extern void av1_fn_002a06a0(void);
extern void av1_fn_002a06f0(void);
extern s32 av1_fn_00380bf0(const void *a, const void *b, u32 size);
static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ Vec3 vec3_set(Vec3 *out, ps2_u128 v) { out->x = vec_x(v); out->y = vec_y(v); out->z = vec_z(v); return *out; }
typedef struct { u8 value; } Bool; /* a yes/no result */
static __inline__ s32 is_fading(const Sound *s) { return s->fade != 0; }

static __inline__ Bool fade_pending(const Sound *s) {
    Bool pending;
    pending.value = 0;
    if (s->active) pending.value = is_fading(s);
    return pending;
}

static __inline__ void stop_fade(Sound *s) {
    if (fade_pending(s).value) s->fade = 0;
}

/* Advances a cutscene light to the given time: creates it on first use, runs the due events, then moves it. */
s32 func_0010A940(Cutscene *self, f32 time) {
    if (!(self->flags & 0x4000)) {
        LightDesc light;
        self->flags |= 0x4000;
        stop_fade((Sound *)(void *)av1_g_00440c20);
        if ((self->flags & 0x400) && !(((Owner *)PS2_PTR(self->owner))->flags & 0x40)) {
            av1_fn_002a06a0();
            ((Owner *)PS2_PTR(self->owner))->flags |= 0x40;
            av1_fn_002a01f0(&self->angles);
        }
        if ((self->flags & 0x800) && !(((Owner *)PS2_PTR(self->owner))->flags & 0x80)) {
            av1_fn_002a06f0();
            ((Owner *)PS2_PTR(self->owner))->flags |= 0x80;
        }
        switch (self->flags & 0x1c00) {
        case 0x400:
            av1_fn_002a01f0(&self->angles);
            break;
        case 0x800:
            av1_fn_0010c270(self);
            vec3_set(&light.position, self->position);
            light.angles = self->angles;
            light.kind = 5;
            self->light = av1_fn_002a02a8(&light);
            break;
        case 0x1000:
            vec3_set(&light.position, self->position);
            light.angles = self->angles;
            light.kind = 3;
            self->light = av1_fn_002a02a8(&light);
            break;
        }
    }
    {
        ps2_u128 old_position = self->position;
        ps2_u128 old_rotation = self->rotation;
        Vec3 old_angles = self->angles;
        s32 changed;
        while (self->event_time <= time) {
            if (av1_fn_0010cbc8(self) == 0) return 0;
            switch (self->event) {
            case 6:
                if (av1_fn_0010c550(self) == 0) return 0;
                break;
            case 8:
                if (av1_fn_0010c618(self) == 0) return 0;
                break;
            case 14:
                if (av1_fn_0010c7a8(self) == 0) return 0;
                break;
            case 5:
                if (av1_fn_0010c350(self) == 0) return 0;
                break;
            default:
                av1_fn_0010b388(self);
                return 0;
            case 10:
            case 11:
                break;
            }
            if (av1_fn_0010b550(self) == 0) return 0;
        }
        av1_fn_0010bbd0(self, time);
        changed = av1_fn_00380bf0(&self->position, &old_position, 16) != 0;
        changed |= av1_fn_00380bf0(&self->rotation, &old_rotation, 16) != 0;
        changed |= av1_fn_00380bf0(&self->angles, &old_angles, 12) != 0;
        if (changed) {
            switch (self->flags & 0x1c00) {
            case 0x400:
                av1_fn_002a01f0(&self->angles);
                break;
            case 0x800:
                av1_fn_0010c270(self);
                av1_fn_002a0400(self->light, &self->position);
                av1_fn_002a0528(self->light, &self->angles);
                break;
            case 0x1000:
                av1_fn_002a0400(self->light, &self->position);
                av1_fn_002a0528(self->light, &self->angles);
                break;
            }
        }
    }
    return 1;
}
