#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const f32 av1_g_0042b860; /* pi / 180 */
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_0025e4f8(void *world, const void *settings);
extern s32 av1_fn_0025fbe0(void *world, void *effect, void *settings);
extern s32 av1_fn_0025fd00(void *world, void *effect, void *settings);
extern s32 av1_fn_0025fda0(void *world, void *effect, void *settings);
extern s32 av1_fn_0025fe98(void *world, void *effect, void *settings);
extern s32 av1_fn_0025fec8(void *world, void *effect, void *settings);
extern s32 av1_fn_00260018(void *world, void *effect, void *settings);
extern void av1_fn_002600a8(void *world, void *effect, void *settings);
extern void av1_fn_00260af8(void *world, void *effect, void *settings);
extern s32 av1_fn_00261028(s32 memory);
extern s32 av1_fn_002666c8(s32 memory);
extern s32 av1_fn_002615f8(void *effect, s32 columns, s32 rows, f32 width, f32 height, s32 a, s32 b, s32 c, s32 d, const void *color);
extern void av1_fn_00262328(void *effect, const void *matrix);

extern void av1_fn_00284100(void); /* (void *world, const void *color); returns a Color */

typedef struct OPENTAK_MAY_ALIAS { f32 m[4][4]; } Matrix;
typedef struct { f32 sine, cosine; } SineCosine;
typedef struct { u8 r, g, b, a; } Color;

/* What to create, as the level describes it. */
typedef struct {
    ps2_u128 position;     /* 0x000 */
    ps2_u128 angles;       /* 0x010: in degrees */
    char front[0x20];      /* 0x020: names of two textures */
    char back[0x20];       /* 0x040 */
    s32 columns, rows;     /* 0x060 */
    f32 width, height;     /* 0x068 */
    u8 pad070[0x10];
    u8 flag80, flag81, flag82, has_text, has_panel; /* 0x080 */
    s32 color[4];          /* 0x088 */
    u8 pad098[0x30];
    u8 sound_name[0xc];    /* 0x0c8 */
    u8 has_sound;          /* 0x0d4 */
    u8 pad0d5[0x6ab];
    s32 owner;             /* 0x780 */
} Settings;

typedef struct { u8 pad00[0x60]; f32 low[3]; f32 high[3]; } Node;

typedef struct {
    s32 methods;           /* 0x00 */
    u8 pad04[0x40];
    s32 owner;             /* 0x44 */
    u8 pad48[0x48];
    s32 node;              /* 0x90 */
} Effect;

enum { KIND_NONE, KIND_GRID, KIND_TWO_SIDED };

#define S32_AT(address) (*(s32 *)PS2_PTR(address))

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}
static __inline__ void set_rotation_x(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = c;    r->m[1][2] = s;    r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = -s;   r->m[2][2] = c;    r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}
static __inline__ void set_rotation_y(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = 0.0f; r->m[0][2] = -s;   r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = s;    r->m[2][1] = 0.0f; r->m[2][2] = c;    r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}
static __inline__ void set_rotation_z(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = s;    r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = -s;   r->m[1][1] = c;    r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f; r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}
static __inline__ void set_translation(Matrix *r, ps2_u128 by, f32 y, f32 z) {
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f; r->m[2][3] = 0.0f;
    PS2_MMI_SW_W0(&r->m[3][0], by);
    r->m[3][1] = y;
    r->m[3][2] = z;
    r->m[3][3] = 1.0f;
}
/* a * b */
static __inline__ void multiply(Matrix *r, const Matrix *a, const Matrix *b) {
    const ps2_u128 *p = (const ps2_u128 *)(const void *)a;
    const ps2_u128 *q = (const ps2_u128 *)(const void *)b;
    ps2_u128 *out = (ps2_u128 *)(void *)r;
    ps2_u128 a0 = p[0], a1 = p[1], a2 = p[2], a3 = p[3];
    ps2_u128 b0 = q[0], b1 = q[1], b2 = q[2], b3 = q[3];
    PS2_VU0J_MATMUL_ROW_IP_V(a0, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a1, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a2, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a3, b0, b1, b2, b3);
    out[0] = a0;
    out[1] = a1;
    out[2] = a2;
    out[3] = a3;
}
/* Turns around x, then y, then z; the angles are in degrees. */
static __inline__ void set_rotation(Matrix *to, ps2_u128 angles) {
    Matrix x, y, z, turn;
    set_rotation_x(&x, lane_x(angles) * av1_g_0042b860);
    set_rotation_y(&y, lane_y(angles) * av1_g_0042b860);
    set_rotation_z(&z, lane_z(angles) * av1_g_0042b860);
    multiply(&turn, &x, &y);
    multiply(to, &z, &turn);
}
static __inline__ void translate(Matrix *m, ps2_u128 by) {
    Matrix step;
    set_translation(&step, by, lane_y(by), lane_z(by));
    multiply(m, m, &step);
}

/* C++ delete: runs the destructor, which also frees the memory. */
static __inline__ void effect_delete(Effect *effect) {
    if (effect != 0) {
        s32 method = effect->methods + 8;
        PS2_CALLFN(void, (s32, s32), S32_AT(method + 4))(PS2_ADDR(effect) + *(s16 *)PS2_PTR(method), 3);
    }
}

static __inline__ u8 nearly_equal(f32 a, f32 b, f32 tolerance) {
    f32 difference;
    PS2_FPU_ABS_S(difference, a - b);
    return difference < tolerance;
}

/* Gives the effect its size, colour and options. */
static __inline__ s32 effect_setup(Effect *effect, const Settings *settings, Color color) {
    return av1_fn_002615f8(effect, settings->columns, settings->rows, settings->width, settings->height, settings->flag80, settings->flag81, settings->has_text, settings->flag82,
                           &color);
}

/* Creates the effect that a level describes, puts it in its place and gives it its textures, text and sound. Returns 0 on failure. */
s32 func_0025E540(void *world, Settings *settings) {
    Effect *effect;
    Node *node;
    f32 *high;
    s32 kind = av1_fn_0025e4f8(world, settings);
    if (kind == KIND_NONE) return 0;
    if (kind != KIND_TWO_SIDED) effect = (Effect *)PS2_PTR(av1_fn_00261028(av1_fn_0021d158(0x3e0)));
    else effect = (Effect *)PS2_PTR(av1_fn_002666c8(av1_fn_0021d158(0x3f0)));
    if (effect == 0) return 0;
    effect->owner = settings->owner;
    if (!av1_fn_0025fbe0(world, effect, settings) || !effect_setup(effect, settings, PS2_CALLFN(Color, (void *, const void *), PS2_ADDR(av1_fn_00284100))(world, settings->color))) {
        effect_delete(effect);
        return 0;
    }
    if (kind == KIND_TWO_SIDED) {
        if (!av1_fn_00260018(world, effect, settings)) {
            effect_delete(effect);
            return 0;
        }
    } else {
        Matrix place;
        set_rotation(&place, settings->angles);
        translate(&place, settings->position);
        av1_fn_00262328(effect, &place);
    }
    node = (Node *)PS2_PTR(effect->node);
    high = node->high;
    if (nearly_equal(high[1], node->low[1], 0.05f)) high[1] = node->low[1] + 0.05f;
    if (!av1_fn_0025fd00(world, effect, settings) || !av1_fn_0025fda0(world, effect, settings) ||
        !av1_fn_0025fe98(world, effect, settings) || !av1_fn_0025fec8(world, effect, settings)) {
        effect_delete(effect);
        return 0;
    }
    if (settings->has_panel && settings->has_text) av1_fn_002600a8(world, effect, settings);
    if (settings->has_sound && settings->sound_name[0]) av1_fn_00260af8(world, effect, settings);
    return PS2_ADDR(effect);
}
