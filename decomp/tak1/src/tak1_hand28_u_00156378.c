/* Built with -fno-regmove, as its neighbours 0x155c30 and 0x155f08: with register merging gcc drops the copy before the lane
 * writes. No promoted function between 0x1517a8 and 0x1842d0 breaks with the flag, so none in this file does. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const u8 av1_g_003e2348[];
extern const char av1_g_00420b48[8];
extern u8 av1_g_004442a8[];
extern s32 av1_g_0042ad84;
extern s32 av1_g_0042820c;
extern void av1_fn_00156b68(s32 self);
/* Shakes the view. */
extern void av1_fn_002273c0(s32 camera, ps2_u128 position, f32 amount, f32 seconds, f32 speed, f32 near, f32 far);
extern void av1_fn_001572f8(s32 self, f32 delay);
extern s32 av1_fn_001948e0(s32 object, const void *model, const void *position, const void *facing, const void *velocity,
                           const void *spin, f32 lifetime, f32 fade_time);
extern s32 av1_fn_0021d158(s32 size);
extern void av1_fn_002880b0(const char *sound, const void *position, s32 a2, s32 a3);
extern void av1_fn_00288208(const char *sound, s32 owner, f32 volume, f32 delay, s32 flags);
extern void av1_fn_001949e8(s32 debris, const char *trail);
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
    char effect[0x32];  /* 0x4d2 */
    char trail[0x32];   /* 0x504 */
    char sound[0x97];   /* 0x536 */
    u8 explodes;        /* 0x5cd */
    u8 pad5ce[0x12];
    u8 has_contents;    /* 0x5e0 */
    u8 pad5e1[7];
    u8 breaking;        /* 0x5e8 */
    u8 pad5e9[3];
    f32 blast_radius;   /* 0x5ec */
    f32 blast_damage;   /* 0x5f0 */
    u8 pad5f4[4];
    f32 lifetime;       /* 0x5f8 */
    u8 pad5fc[0x10];
    s32 pieces;         /* 0x60c */
    u8 active;          /* 0x610 */
} Crate;
/* What the things near a blast are told. */
typedef struct {
    ps2_u128 position;
    f32 inner_radius;
    f32 radius;
    f32 damage;
    u8 pushes;
} Blast;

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

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 sum;
    ps2_u128 squares;
    f32 length;
    s32 bits;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_MADDZK(sum, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
/* The same, moved to a float register at once. */
static __inline__ f32 to_float(s32 bits) { f32 f; PS2_FPU_MTC1(f, bits); return f; }
typedef u32 OPENTAK_MAY_ALIAS FloatBits; /* the bits of a float, read in place */
static __inline__ u32 exponent(f32 x) {
    return (*(const FloatBits *)(const void *)&x >> 23) & 0xff;
}
/* True when n / d could overflow, or d is zero or denormal. */
static __inline__ u8 cannot_divide(f32 n, f32 d) {
    u32 e = exponent(d);
    if (e != 0) return !(exponent(n) < e + 0x7f);
    return 1;
}
static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 amount) {
    ps2_u128 f;
    ps2_u128 r;
    PS2_VU0J_QMTC2(f, amount);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, f);
    return r;
}
/* Makes *v a unit vector, unless it is too short. */
static __inline__ void vec_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!cannot_divide(1.0f, as_float(length))) *v = vec_scale(*v, 1.0f / to_float(length));
}

static __inline__ void set_y(ps2_u128 *point, f32 y) {
    ps2_u128 v = *point;
    PS2_VU0J_SETI_K(y, v, y);
    *point = v;
}

/* Turns the unit vector *way into the way a piece flies: outwards at a speed, and up. Returns the outward part. */
static __inline__ ps2_u128 throw_outwards(ps2_u128 *way, f32 up, f32 speed) {
    ps2_u128 outwards = vec_scale(*way, speed);
    *way = outwards;
    raise(way, up);
    return outwards;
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

/* Breaks the crate after a hit: throws its pieces outwards and along the push, starts the effect and sound, sets off the
 * blast of an explosive one, then tells the world it is gone. */
void func_00156378(Crate *self, const ps2_u128 *push) {
    ps2_u128 model[1];
    Blast blast;
    ps2_u128 way;
    ps2_u128 position;
    ps2_u128 spin;
    ps2_u128 direction;
    ps2_u128 centre;
    Piece *piece;
    s32 object;

    for (piece = (Piece *)PS2_PTR(self->pieces); piece != 0; piece = (Piece *)PS2_PTR(piece->next)) {
        piece->offset = rotate(piece->offset, &self->facing);
        way = piece->offset;
        vec_normalize(&way);
        spin = throw_outwards(&way, 1.0f, 6.0f);
        way = vec_add(way, *push);
        av1_fn_0028e6a0(piece->model, model);
        object = av1_fn_0021d158(0x450);
        position = vec_add(self->position, piece->offset);
        piece->debris = av1_fn_001948e0(object, model, &position, &self->facing, &way, &spin, self->lifetime, 0.5f);
        av1_fn_002f1990(av1_g_0042ad84, piece->debris);
        if (self->trail[0] != 0) av1_fn_001949e8(piece->debris, self->trail);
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
    if (self->has_contents) av1_fn_00156b68(PS2_ADDR(self));
    av1_fn_001572f8(PS2_ADDR(self), 0.0f);
    self->active = 0;
    self->breaking = 0;
    if (self->explodes) {
        blast.position = self->position;
        blast.inner_radius = self->blast_radius * 0.5f;
        blast.radius = self->blast_radius;
        blast.damage = self->blast_damage;
        blast.pushes = 1;
        av1_fn_002c3920(av1_g_004442a8, 0x30016, PS2_ADDR(&blast), 0, 0);
        av1_fn_002273c0(av1_g_0042820c, self->position, 0.5f, 0.25f, 20.0f, 5.0f, 15.0f);
    }
    av1_fn_0032ee80(PS2_ADDR(self));
    av1_fn_002c3920(av1_g_004442a8, 0x20072, PS2_ADDR(self), PS2_ADDR(self), PS2_ADDR(self->handle));
}
