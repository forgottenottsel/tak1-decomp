/* Built with -fno-regmove, as its neighbours 0x156378 and 0x156b68: with register merging gcc drops the copy before the lane
 * writes. No promoted function between 0x1517a8 and 0x1842d0 breaks with the flag, so none in this file does. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const u8 av1_g_003e2348[];
extern const char av1_g_00420b48[8];
extern u8 av1_g_004442a8[];
extern s32 av1_g_0042ad84;
extern void av1_fn_001572f8(s32 self, f32 delay);
extern s32 av1_fn_001948e0(s32 object, const void *model, const void *position, const void *facing, const void *velocity,
                           const void *spin, f32 lifetime, f32 fade_time);
extern s32 av1_fn_0021d158(s32 size);
extern void av1_fn_002880b0(const char *sound, const void *position, s32 a2, s32 a3);
extern void av1_fn_00288208(const char *sound, s32 owner, f32 volume, f32 delay, s32 flags);
extern void av1_fn_0028e6a0(s32 model, void *out);
extern void av1_fn_002a2f48(const char *effect, const void *position, const void *direction, s32 a3, s32 a4, s32 a5, f32 f12,
                            f32 f13, f32 f14, f32 f15, s32 a6, s32 a7, s32 a8);
extern void av1_fn_002c3920(void *dispatcher, s32 message, s32 data, s32 sender, s32 target);
extern void av1_fn_002f1990(s32 world, s32 object);
extern void av1_fn_0032ee80(s32 self);
extern s32 av1_fn_003811d0(const char *a, const char *b);
extern s32 av1_fn_00385298(const char *a, const char *b);

typedef struct { f32 m[9]; } Matrix3;   /* rows: right, up, forward */
typedef struct {
    s32 model;          /* 0x00 */
    s32 debris;         /* 0x04 */
    u8 pad08[8];
    ps2_u128 offset;    /* 0x10 */
    s32 next;           /* 0x20 */
} Piece;
typedef struct { char material[0x32]; char sound[0x32]; f32 volume; } BreakSound;
typedef struct { BreakSound entries[7]; } SoundTable;
typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;  /* 0x040 */
    Matrix3 facing;     /* 0x050 */
    u8 pad074[0x18c];
    u8 handle[0x2a0];   /* 0x200 */
    char material[0x32]; /* 0x4a0 */
    char effect[0x64];  /* 0x4d2 */
    char sound[0xb2];   /* 0x536 */
    u8 breaking;        /* 0x5e8 */
    u8 pad5e9[0xf];
    f32 lifetime;       /* 0x5f8 */
    u8 pad5fc[0x10];
    s32 pieces;         /* 0x60c */
    u8 active;          /* 0x610 */
} Crate;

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
static __inline__ ps2_u128 rotate(ps2_u128 v, const Matrix3 *m) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m->m[0] + y * m->m[3] + z * m->m[6], x * m->m[1] + y * m->m[4] + z * m->m[7], x * m->m[2] + y * m->m[5] + z * m->m[8]);
}
/* Moves a point up by an amount. */
static __inline__ void raise(ps2_u128 *point, f32 amount) {
    ps2_u128 v = *point;
    ps2_u128 y;
    PS2_VU0J_QMTC2(y, amount);
    PS2_VU0J_VBC(add, y, x, y, y, v);
    PS2_VU0J_VBCK_VF0(add, x, y, v, y);
    *point = v;
}
static __inline__ void set_y(ps2_u128 *point, f32 y) {
    ps2_u128 v = *point;
    PS2_VU0J_SETI_K(y, v, y);
    *point = v;
}

/* Plays the breaking sound of a material. */
#define SOUND_TABLE ((const SoundTable *)(const void *)av1_g_003e2348)
static __inline__ void play_material_sound(const Crate *self) {
    u32 i;
    for (i = 0; i < 7; i++) {
        if (av1_fn_00385298(SOUND_TABLE->entries[i].material, self->material) == 0) {
            av1_fn_00288208(SOUND_TABLE->entries[i].sound, PS2_ADDR(self), SOUND_TABLE->entries[i].volume, 0.0f, 0);
            return;
        }
    }
}

/* Breaks the crate: throws its pieces, starts the effect and sound, then tells the world it is gone. */
void func_00155C30(Crate *self) {
    ps2_u128 model[1];
    ps2_u128 position;
    ps2_u128 still = vec_make(0.0f, 0.0f, 0.0f);
    ps2_u128 direction;
    ps2_u128 centre;
    Piece *piece;
    s32 object;

    for (piece = (Piece *)PS2_PTR(self->pieces); piece != 0; piece = (Piece *)PS2_PTR(piece->next)) {
        piece->offset = rotate(piece->offset, &self->facing);
        av1_fn_0028e6a0(piece->model, model);
        object = av1_fn_0021d158(0x450);
        position = vec_add(self->position, piece->offset);
        piece->debris = av1_fn_001948e0(object, model, &position, &self->facing, &still, &still, self->lifetime, 2.0f);
        av1_fn_002f1990(av1_g_0042ad84, piece->debris);
    }
    if (self->effect[0] != 0) {
        PS2_VU0J_VF0_VF0(sub, xyzw, direction);
        set_y(&direction, 1.0f);
        centre = self->position;
        raise(&centre, 1.0f);
        av1_fn_002a2f48(self->effect, &centre, &direction, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
    }
    if (av1_fn_003811d0(self->sound, av1_g_00420b48) == 0) {
        play_material_sound(self);
    } else {
        av1_fn_002880b0(self->sound, &self->position, 0, 0);
    }
    av1_fn_001572f8(PS2_ADDR(self), 0.0f);
    self->active = 0;
    self->breaking = 0;
    av1_fn_0032ee80(PS2_ADDR(self));
    av1_fn_002c3920(av1_g_004442a8, 0x20072, PS2_ADDR(self), PS2_ADDR(self), PS2_ADDR(self->handle));
}
