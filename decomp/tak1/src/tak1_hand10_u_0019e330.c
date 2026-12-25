#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 pad00; s32 kind; s32 pad08[2]; s32 user; s32 pad14[3]; } Slot; /* 0x20 */
typedef struct { Slot slots[8]; } SlotTable;

typedef struct { f32 m[9]; } Mat3;
typedef struct {
    u8 pad00[0x40];
    ps2_u128 position;     /* 0x40 */
    Mat3 basis;            /* 0x50 */
    u8 modes[0x10];        /* 0x74 */
    s32 owner;             /* 0x84 */
    s32 pad88;
    f32 zoom;              /* 0x8c */
    f32 start_zoom;        /* 0x90 */
    s32 pad94[3];
    ps2_u128 start_position; /* 0xa0 */
    Mat3 start_basis;      /* 0xb0 */
} Camera;

typedef struct {
    u8 pad000[0x560];
    s32 slot;         /* 0x560 */
    f32 delay;        /* 0x564 */
    s32 user;         /* 0x568 */
    s32 pad56c;
    u8 camera_eye[0x10];    /* 0x570 */
    u8 camera_target[0x18]; /* 0x580 */
    s32 camera_owner;       /* 0x598 */
    u8 pad59c[5];
    u8 used;          /* 0x5a1 */
    u8 moves_camera;  /* 0x5a2 */
    u8 pad5a3[9];
    s32 flags;        /* 0x5ac */
    u8 once;          /* 0x5b0 */
    u8 pad5b1[7];
    s32 owner;        /* 0x5b8 */
} Trigger;

extern void av1_fn_0022a780(s32, const char *, ...);
extern s32 av1_fn_0019d7d0(s32);
extern s32 av1_fn_0019d770(s32);
extern s32 av1_fn_0019d800(s32);
extern s32 av1_fn_002271f8(s32, f32);
extern s32 av1_fn_00226b30(s32, s32);
extern s32 av1_fn_00228ea8(s32, s32);
extern s32 av1_fn_00228e90(s32, s32);
extern void av1_fn_00136e80(s32, s32);
extern s32 av1_fn_0019e6a0(s32);
extern s32 av1_fn_002c3a80(s32, s32, s32, s32, s32);
extern u8 av1_g_003e2d58[];
extern u8 av1_g_003fb2d8[];
extern u8 av1_g_004442a8[];
extern s32 av1_g_004283ac;
/* the camera */
extern s32 av1_g_0042820c;
extern s32 av1_gp_00421f38;
/* kind tests on an object's first word: value, mask */
extern s32 av1_g_0042c860[2];
extern s32 av1_g_0042c820[2];
extern s32 av1_gp_0042c890[2];

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))

static __inline__ void copy_basis(Mat3 *to, const Mat3 *from) {
    to->m[0] = from->m[0];
    to->m[1] = from->m[1];
    to->m[2] = from->m[2];
    to->m[3] = from->m[3];
    to->m[4] = from->m[4];
    to->m[5] = from->m[5];
    to->m[6] = from->m[6];
    to->m[7] = from->m[7];
    to->m[8] = from->m[8];
}

/* The first word of an object says what kind of thing it is: `kind` is a value and its mask. */
static __inline__ s32 is_kind(s32 object, const s32 *kind) {
    return (S32_AT(object, 0) & kind[1]) == kind[0];
}

#define SLOTS ((SlotTable *)(void *)av1_g_003e2d58)

static __inline__ s32 player_of(s32 object) { return S32_AT(object, 0x268); }
static __inline__ s32 rider_of(s32 object) { return S32_AT(S32_AT(S32_AT(object, 0x424), 0), 0); }

/* The object a camera follows, or 0. */
static __inline__ s32 followed(s32 target) {
    s32 vtable;
    if (target == 0) return 0;
    vtable = S32_AT(target, 0xc);
    return PS2_CALLFN(s32, (s32), S32_AT(vtable, 0x2c))(target + *(s16 *)PS2_PTR(vtable + 0x28));
}

/* Something touched the trigger: when it is the right kind of thing, coming from the right side, the trigger goes off. */
void func_0019E330(Trigger *self, s32 other, ps2_u128 normal) {
    s32 hit;
    if (self->owner) SLOTS->slots[self->slot].user = self->owner;
    if (SLOTS->slots[self->slot].kind == 4) {
        SLOTS->slots[self->slot].user = other;
        av1_fn_0022a780(av1_g_004283ac, (const char *)av1_g_003fb2d8);
    }
    hit = 0;
    if (self->flags & 0x80) hit = is_kind(other, av1_g_0042c860);
    if (self->flags & 0x100) {
        if (is_kind(other, av1_g_0042c820)) {
            if (av1_fn_0019d7d0(PS2_ADDR(self)) == -1 || player_of(other) == av1_fn_0019d7d0(PS2_ADDR(self))) hit = 1;
        }
    }
    if (self->flags & 0x4000) {
        if (is_kind(other, av1_gp_0042c890)) {
            if (av1_fn_0019d7d0(PS2_ADDR(self)) == -1 || rider_of(other) == av1_fn_0019d7d0(PS2_ADDR(self))) hit = 1;
        }
    }
    if (!hit) return;
    if ((self->flags & 1) && self->used) return;
    if (self->once && self->used) return;
    if (self->flags & 4) {
        f32 up;
        PS2_MMI_PROT3W_W1_NV(up, normal);
        if (up > -0.9f) return;
    }
    if (self->delay > 0.0f) return;
    self->user = other;
    self->used = 1;
    if (self->moves_camera) {
        Camera *camera;
        s32 owner;
        self->camera_owner = followed(S32_AT(av1_g_0042820c, 0x84));
        av1_fn_002271f8(av1_g_0042820c, 1.0f);
        camera = (Camera *)PS2_PTR(av1_g_0042820c);
        if (av1_fn_00226b30(PS2_ADDR(camera->modes), 4)) {
            camera->start_zoom = camera->zoom;
            camera->start_position = camera->position;
            copy_basis(&camera->start_basis, &camera->basis);
        }
        owner = S32_AT(av1_g_0042820c, 0x84);
        av1_fn_00228ea8(owner, PS2_ADDR(self->camera_eye));
        av1_fn_00228e90(owner, PS2_ADDR(self->camera_target));
        av1_fn_00136e80(av1_gp_00421f38, 0);
        self->delay = 1.0f;
        if (self->flags & 0x20) {
            av1_fn_002c3a80(PS2_ADDR(av1_g_004442a8), av1_fn_0019d770(PS2_ADDR(self)), av1_fn_0019d800(PS2_ADDR(self)), PS2_ADDR(self), other);
        }
    } else {
        av1_fn_0019e6a0(PS2_ADDR(self));
    }
}
