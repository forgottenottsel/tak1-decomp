#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00440d10[]; /* EffectScene */
extern u8 av1_g_003e58b0[]; /* GsShadow */
extern u8 av1_g_004371c8[]; /* render states */
extern s32 av1_g_00437220[];
extern u8 av1_g_004410fd[];
extern u8 av1_g_70002300[]; /* scratchpad: the view matrix */
/* GS writes waiting, and where they are kept. */
extern s32 av1_g_00428ad0;
extern s32 av1_g_00428ad4;
extern void av1_fn_0024ce68(void);
extern void av1_fn_002555a8(void);
extern void av1_fn_00256e10(void *matrix);
extern void av1_fn_00257c30(void);
extern void av1_fn_00257cf8(void);
extern void av1_fn_00257f38(void);
/* The scene's light colour. */
extern const f32 *av1_fn_002a0288(void);
/* Draws the effects of pool `pool` in view number `view`. */
extern void av1_fn_002a3cf0(s32 pool, s32 view, s32 *drawn);
extern void av1_fn_002aafd8(void);
/* First view, and the one after a view. */
extern void *av1_fn_002ae140(s32 kind);
extern void *av1_fn_002ae188(void *view, s32 kind);
extern const void *av1_fn_00377490(void);
extern void av1_fn_003949b0(void);
extern void av1_fn_00394bf8(void);
extern void av1_fn_00394cb8(s32 wait);
/* Fog of one colour, and back to the usual one. */
extern void av1_fn_00397c28(const void *colour, f32 amount);
extern void av1_fn_00397c70(void);
extern void av1_fn_003d9e70(void);

typedef struct { f32 m[4][4]; } Matrix;
typedef struct {
    Matrix matrix;
    ps2_u128 position;      /* 0x40 */
    f32 depth;              /* 0x50 */
    f32 pixel_scale;        /* 0x54 */
    u8 fades;               /* 0x58 */
    f32 near;               /* 0x5c */
    f32 far;                /* 0x60 */
    f32 depth_scale;        /* 0x64 */
} Eye;
typedef struct { s32 count; s32 unused[3]; } Pool;

typedef struct {
    u8 pad_000[0x20];
    Pool pools[3];          /* 0x020 */
    u8 pad_050[0xc4];
    s32 owners[3];          /* 0x114 */
    u8 pad_120[0x40];
    u8 tinted;              /* 0x160 */
    f32 tint;               /* 0x164 */
    f32 tint_fog;           /* 0x168 */
    f32 rise_end;           /* 0x16c */
    f32 fall_start;         /* 0x170 */
    f32 fall_end;           /* 0x174 */
    f32 time;               /* 0x178 */
    u8 pad_17c[0x24];
    Eye eye;                /* 0x1a0 */
} EffectScene;

typedef struct {
    u8 pad_00[4];
    f32 width;              /* 0x04 */
    u8 pad_08[8];
    f32 near;               /* 0x10 */
    f32 far;                /* 0x14 */
} Lens;

typedef struct {
    u8 pad_00[0x10];
    Lens lens;              /* 0x10 */
} View;

/* What the graphics chip's registers were last set to. */
typedef struct {
    u8 pad_00[0x10];
    u64 depth_buffer;       /* 0x10 */
    u8 pad_18[0x30];
    u64 dither;             /* 0x48 */
    u64 dither_off;         /* 0x50 */
    u8 pad_58[0xe];
    u16 depth_written;       /* 0x66 */
} GsShadow;

typedef struct {
    s32 changed;
    s32 value;
    u8 locked;
} RenderState;

typedef struct { u64 value; u64 reg; } GsWrite;
typedef struct { f32 r, g, b; } Colour;

#define SCENE ((EffectScene *)(void *)av1_g_00440d10)
#define GS ((GsShadow *)(void *)av1_g_003e58b0)
#define STATES ((RenderState *)(void *)av1_g_004371c8)
enum { STATE_0 = 0, STATE_DEPTH_WRITE = 4, STATE_19 = 19 };
#define GS_BATCH 32
#define GS_DIMX 0x44
#define GS_ZBUF 0x4e
#define DEPTH_MASK 0x100000000ULL

static __inline__ void gs_write(u64 value, u64 reg) {
    s32 n;
    GsWrite *write;
    if (av1_g_00428ad0 == GS_BATCH) av1_fn_003949b0();
    n = av1_g_00428ad0;
    write = (GsWrite *)PS2_PTR(n * (s32)sizeof(GsWrite) + av1_g_00428ad4);
    n++;
    write->value = value;
    write->reg = reg;
    av1_g_00428ad0 = n;
}

static __inline__ void state_set(RenderState *state, s32 value) {
    if (state->locked == 0) state->value = value;
}

/* Turns writing to the depth buffer on or off. */
static __inline__ void depth_write_set(s32 on) {
    RenderState *state = &STATES[STATE_DEPTH_WRITE];
    if (state->locked == 0 && (state->changed != 0 || state->value != on)) {
        u64 bits;
        state->value = on;
        state->changed = 0;
        bits = on ? GS->depth_buffer & ~DEPTH_MASK : GS->depth_buffer | DEPTH_MASK;
        GS->depth_written = on;
        GS->depth_buffer = bits;
        gs_write(bits, GS_ZBUF);
    }
}

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ f32 f32_min(f32 a, f32 b) { f32 r; PS2_FPU_MIN_S(r, a, b); return r; }
static __inline__ f32 lerp(f32 from, f32 to, f32 t) { return (to - from) * t + from; }

/* How strong the tint is now: it rises, stays and falls. */
static __inline__ f32 tint_strength(const EffectScene *scene) {
    f32 k = 1.0f;
    if (scene->time < scene->rise_end) k = scene->time / scene->rise_end;
    else if (scene->time > scene->fall_start) k = 1.0f - (scene->time - scene->fall_start) / (scene->fall_end - scene->fall_start);
    return k;
}

static __inline__ void tint_begin(void) {
    f32 k = tint_strength(SCENE);
    f32 light = lerp(1.0f, SCENE->tint, k);
    f32 fog = lerp(1.0f, SCENE->tint_fog, k);
    Colour c;
    c.r = av1_fn_002a0288()[0] * light;
    c.g = av1_fn_002a0288()[1] * light;
    c.b = av1_fn_002a0288()[2] * light;
    c.r = f32_min(c.r, 1.0f);
    c.g = f32_min(c.g, 1.0f);
    c.b = f32_min(c.b, 1.0f);
    av1_fn_00397c28(&c, fog);
}

static __inline__ void lens_apply(const Lens *lens) {
    f32 width;
    SCENE->eye.near = lens->near;
    SCENE->eye.far = lens->far;
    SCENE->eye.depth_scale = 1.0f / (SCENE->eye.far - SCENE->eye.near);
    width = lens->width;
    SCENE->eye.pixel_scale = 100.0f / width;
}

static __inline__ s32 view_number(const void *view) {
    s32 n = 0;
    void *v;
    for (v = av1_fn_002ae140(0); v != 0 && v != view; v = av1_fn_002ae188(v, 0)) n++;
    return n;
}

static __inline__ void matrix_copy(Matrix *to, const Matrix *from) {
    to->m[0][0] = from->m[0][0];
    to->m[0][1] = from->m[0][1];
    to->m[0][2] = from->m[0][2];
    to->m[0][3] = from->m[0][3];
    to->m[1][0] = from->m[1][0];
    to->m[1][1] = from->m[1][1];
    to->m[1][2] = from->m[1][2];
    to->m[1][3] = from->m[1][3];
    to->m[2][0] = from->m[2][0];
    to->m[2][1] = from->m[2][1];
    to->m[2][2] = from->m[2][2];
    to->m[2][3] = from->m[2][3];
    to->m[3][0] = from->m[3][0];
    to->m[3][1] = from->m[3][1];
    to->m[3][2] = from->m[3][2];
    to->m[3][3] = from->m[3][3];
}
static __inline__ ps2_u128 matrix_position(const Matrix *m) { return vec_make(m->m[3][0], m->m[3][1], m->m[3][2]); }

static __inline__ void eye_set(Eye *eye, const Matrix *m) {
    matrix_copy(&eye->matrix, m);
    eye->position = matrix_position(&eye->matrix);
    eye->depth = vec_z(eye->position);
}

/* Draws all effects as seen from a view. */
void func_002A37A8(const View *view) {
    s32 first;
    s32 i;
    s32 number;
    s32 drawn;

    for (first = 0; first < 3; first++) {
        if (SCENE->owners[first] != 0 && SCENE->pools[first].count != 0) break;
    }
    if (first == 3) return;

    SCENE->eye.fades = av1_g_00437220[0] != 0 && av1_g_004410fd[0] != 0;
    lens_apply(&view->lens);
    number = view_number(view);
    if (SCENE->tinted) tint_begin();

    av1_fn_00394cb8(1);
    av1_fn_00394bf8();
    av1_fn_003d9e70();
    av1_fn_00394cb8(1);
    av1_fn_00256e10(av1_g_70002300);
    av1_fn_002555a8();
    av1_fn_00257f38();
    av1_fn_0024ce68();
    gs_write(GS->dither_off, GS_DIMX);
    state_set(&STATES[STATE_19], 10);
    state_set(&STATES[STATE_0], 2);
    av1_fn_002aafd8();
    av1_fn_00394cb8(0);
    av1_fn_00257c30();
    eye_set(&SCENE->eye, (const Matrix *)av1_fn_00377490());

    drawn = 0;
    for (i = 0; i < 3; i++) {
        if (SCENE->owners[i] != 0) av1_fn_002a3cf0(i, number, &drawn);
    }

    gs_write(GS->dither, GS_DIMX);
    av1_fn_00394cb8(0);
    av1_fn_00257cf8();
    depth_write_set(1);
    if (SCENE->tinted) av1_fn_00397c70();
}
