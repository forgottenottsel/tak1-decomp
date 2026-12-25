#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_round.h"

extern s32 av1_g_0042ccac;      /* the mesh that covers the screen */
extern s32 av1_g_0042ccb0;      /* address of the address of its Vertices */
extern s32 av1_g_0042ccb4;      /* rows of the grid */
extern s32 av1_g_0042ccb8;      /* columns */
extern s32 av1_g_0042ccbc;      /* f32[rows + 1][columns]: a random number for each point */
extern f32 av1_g_0042ccc0;      /* how strongly the picture is mixed in */
extern s32 av1_g_0042cccc;      /* what is mixed in */
extern f32 av1_g_0042b844;      /* 2 pi */
extern u8 av1_g_0043b820[];     /* a noise generator */
extern u8 av1_g_0043f8d0[];     /* a matrix */
extern u8 av1_g_003e58b0[];     /* Registers */
extern u8 av1_g_004371b0[];     /* Settings */
extern s32 av1_g_00428ad0;      /* registers in the queue */
extern s32 av1_g_00428ad4;      /* the queue */
extern s32 av1_fn_00253b78(s32 a0, s32 a1, f32 a2);
extern s32 av1_fn_00253cb0(void);
extern s32 av1_fn_00254670(void);
extern void av1_fn_00258398(s32 mesh, s32 how);
extern void av1_fn_002583e0(s32 mesh, s32 a1, s32 texture, s32 a3, s32 a4, s32 a5, s32 a6, s32 blend);
extern void av1_fn_00258630(s32 mesh, u8 *a1, u8 *a2, s32 a3);
extern f32 av1_fn_00271a88(void *noise, f32 at, f32 period);
extern f32 av1_fn_0037d068(f32 x, f32 y); /* fmodf */
extern void av1_fn_003949b0(void); /* sends the queued registers */

/* A growing array of pointers. */
typedef struct {
    s32 items;       /* 0x00 */
    s32 count;       /* 0x04 */
} PtrList;
/* A list that may own the objects in it. */
typedef struct {
    s32 list;        /* 0x00: PtrList */
    s32 owns;        /* 0x04 */
} EffectList;
enum { WAVE_SINE = 1, WAVE_COSINE, WAVE_NOISE, WAVE_TABLE, WAVE_TABLE_SMOOTH };
/* The shape of a wave. */
typedef struct {
    s32 kind;        /* 0x00 */
    f32 speed;       /* 0x04 */
    f32 height;      /* 0x08 */
    s32 table;       /* 0x0c: f32[] */
    f32 table_size;  /* 0x10 */
} Wave;
/* Something that bends the picture for a while. */
typedef struct {
    u8 pad00[0x14];
    f32 time;        /* 0x14 */
    f32 opacity;     /* 0x18 */
    f32 x;           /* 0x1c */
    f32 y;           /* 0x20 */
    f32 per_length;  /* 0x24 */
    u8 outside;      /* 0x28: works away from its position */
    s32 wave;        /* 0x2c: Wave */
    u8 random;       /* 0x30: every point has a phase of its own */
} Effect;
typedef struct { f32 u, v; } TexCoord;
typedef struct {
    u8 pad00[0x28];
    s32 data;        /* 0x28 */
    s32 stride;      /* 0x2c */
    u8 pad30[4];
    s32 coords;      /* 0x34: offset of a TexCoord */
} Vertices;

typedef union { s32 i; f32 f; } Value;
/* A drawing setting that can be locked against changes. */
typedef struct {
    s32 pending;
    Value value;            /* 0x04 */
    u8 locked;              /* 0x08 */
} Setting;
typedef struct { Setting all[27]; } Settings;
/* The drawing registers as they were last sent. */
typedef struct {
    u8 pad_00[0x18];
    u64 alpha;              /* 0x18 */
} Registers;
#define SETTINGS (((Settings *)(void *)av1_g_004371b0)->all)
#define REGISTERS ((Registers *)(void *)av1_g_003e58b0)
#define LIST(p) ((PtrList *)PS2_PTR(p))
enum { BLEND = 3, BLEND_AMOUNT = 20, OPACITY = 26 };
enum { BLEND_NORMAL = 1, BLEND_BY_AMOUNT = 7 };
enum { REG_ALPHA = 0x42 };
enum { QUEUE_SIZE = 32 };

static __inline__ void send(u64 value, u64 reg) {
    s32 count;
    u64 *p;
    if (av1_g_00428ad0 == QUEUE_SIZE) av1_fn_003949b0();
    count = av1_g_00428ad0;
    p = (u64 *)PS2_PTR(count * 16 + av1_g_00428ad4);
    count++;
    p[0] = value;
    p[1] = reg;
    av1_g_00428ad0 = count;
}
static __inline__ void set_alpha(u64 alpha) {
    REGISTERS->alpha = alpha;
    send(alpha, REG_ALPHA);
}
#define FIXED(value) ((u64)(value) << 32)
static __inline__ void set_blend(s32 blend) {
    Setting *setting = &SETTINGS[BLEND];
    if (!setting->locked) {
        u64 alpha;
        setting->value.i = blend;
        switch (blend) {
        default:
            PS2_EE_BREAK1();
        case 1: alpha = FIXED(0x80) | 0x44; break;
        case 6: alpha = 0x20; break;
        case 4: alpha = FIXED(0x80) | 0x68; break;
        case 2: alpha = FIXED(0x80) | 0x89; break;
        case 7: alpha = FIXED((s32)(SETTINGS[BLEND_AMOUNT].value.f * 128.0f)) | 0x64; break;
        case 10: alpha = FIXED(0x80) | 0xa4; break;
        case 8: alpha = FIXED(0x80) | 0x48; break;
        case 9: alpha = FIXED(0x80) | 0xa1; break;
        }
        set_alpha(alpha);
    }
}
static __inline__ Value value_of(f32 f) { Value value; value.f = f; return value; }
static __inline__ void set_blend_amount(Value amount) {
    Setting *setting = &SETTINGS[BLEND_AMOUNT];
    if (!setting->locked) {
        setting->value = amount;
        if (SETTINGS[BLEND].value.i == BLEND_BY_AMOUNT) set_alpha(FIXED((s32)(SETTINGS[BLEND_AMOUNT].value.f * 128.0f)) | 0x64);
    }
}
static __inline__ void set_opacity(Value opacity) {
    Setting *setting = &SETTINGS[OPACITY];
    if (!setting->locked) setting->value = opacity;
}

/* Address of an entry; a negative index means the last one. Null when out of range. */
static __inline__ s32 *list_at(const PtrList *list, s32 index) {
    if (index < 0) index = list->count - 1;
    else if (index >= list->count) return 0;
    return &((s32 *)PS2_PTR(list->items))[index];
}
static __inline__ const Effect *effect_at(const EffectList *effects, s32 index) { return (const Effect *)PS2_PTR(*list_at(LIST(effects->list), index)); }
static __inline__ s32 effects_count(const EffectList *effects) { return LIST(effects->list)->count; }

static __inline__ f32 sine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0x88, angle); return r; }
static __inline__ f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, angle); return r; }
static __inline__ f32 absolute(f32 x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }
static __inline__ f32 larger(f32 a, f32 b) { f32 r; PS2_FPU_MAX_S(r, a, b); return r; }
static __inline__ f32 smaller(f32 a, f32 b) { f32 r; PS2_FPU_MIN_S(r, a, b); return r; }

static __inline__ f32 fraction(f32 x) { return x - ps2_truncate(x); }

static __inline__ f32 table_at(const Wave *wave, f32 at) {
    return ((const f32 *)PS2_PTR(wave->table))[(s32)(fraction(at) * wave->table_size + 0.5f)];
}
static __inline__ f32 table_smooth(const Wave *wave, f32 at) {
    f32 place = fraction(at) * wave->table_size;
    f32 low = ps2_floor(place), high = ps2_floor(place + 1.0f);
    const f32 *table = (const f32 *)PS2_PTR(wave->table);
    f32 first = table[(s32)low];
    return first + (table[(s32)high] - first) * (place - low);
}

/* The height of a wave at a time and place. */
static __inline__ f32 wave_height(const Wave *wave, f32 time, f32 at) {
    switch (wave->kind) {
    case WAVE_SINE: return wave->height * sine(time * wave->speed + at);
    case WAVE_COSINE: return wave->height * cosine(time * wave->speed + at);
    case WAVE_NOISE: return wave->height * av1_fn_00271a88(av1_g_0043b820, av1_fn_0037d068(time * wave->speed + at, wave->speed), wave->speed);
    case WAVE_TABLE: return wave->height * table_at(wave, time + at);
    case WAVE_TABLE_SMOOTH: return wave->height * table_smooth(wave, time + at);
    }
    return 0.0f;
}

/* How far an effect moves a texture coordinate of a point. */
static __inline__ f32 effect_offset(const EffectList *effects, s32 index, f32 x, f32 y, f32 random, f32 along) {
    const Effect *effect = effect_at(effects, index);
    f32 near = (1.0f - absolute(x - effect->x) * effect->per_length) * (1.0f - absolute(y - effect->y) * effect->per_length);
    near = smaller(larger(near, 0.0f), 1.0f);
    if (effect->outside) near = 1.0f - near;
    if (effect->random) return near * effect->opacity * wave_height((const Wave *)PS2_PTR(effect->wave), effect->time, random);
    return near * effect->opacity * wave_height((const Wave *)PS2_PTR(effect->wave), effect->time, along * av1_g_0042b844);
}

/* A texture coordinate of a point, moved by an effect. */
static __inline__ f32 effect_move(f32 coord, const EffectList *effects, s32 index, f32 x, f32 y, f32 random, f32 along) {
    return coord + effect_offset(effects, index, x, y, random, along);
}

static __inline__ void draw(s32 texture, s32 a3, s32 blend) {
    av1_fn_002583e0(av1_g_0042ccac, 0, texture, a3, 0, 0, 1, blend);
    av1_fn_00258630(av1_g_0042ccac, av1_g_0043f8d0, av1_g_0043f8d0, 0);
}

/* Bends the picture on the screen by two lists of effects, one across and one down, and draws it. */
void func_00276138(s32 again, const EffectList *effects) {
    f32 strongest = 0.0f;
    f32 across, down;
    s32 row, column, i;
    s32 texture;

    if (effects_count(&effects[0]) == 0 && effects_count(&effects[1]) == 0) return;
    across = 0.0f;
    for (row = 0; row < av1_g_0042ccb4 + 1; row++, across += 1.0f / (f32)(av1_g_0042ccb4 + 1)) {
        f32 u = (f32)row / (f32)av1_g_0042ccb4;
        down = 0.0f;
        for (column = 0; column < av1_g_0042ccb8 + 1; column++, down += 1.0f / (f32)(av1_g_0042ccb8 + 1)) {
            const Vertices *vertices;
            TexCoord at;
            f32 v, random;
            at.u = u;
            v = (f32)column / (f32)av1_g_0042ccb8;
            at.v = v;
            random = ((const f32 *)PS2_PTR(av1_g_0042ccbc))[row * av1_g_0042ccb8 + column];
            for (i = effects_count(&effects[0]) - 1; i >= 0; i--) {
                at.u = effect_move(at.u, &effects[0], i, across, down, random, u);
                strongest = larger(strongest, effect_at(&effects[0], i)->opacity);
            }
            for (i = effects_count(&effects[1]) - 1; i >= 0; i--) {
                at.v = effect_move(at.v, &effects[1], i, across, down, random, v);
                strongest = larger(strongest, effect_at(&effects[1], i)->opacity);
            }
            at.v *= 0.875f;
            vertices = (const Vertices *)PS2_PTR(*(const s32 *)PS2_PTR(av1_g_0042ccb0));
            *(TexCoord *)PS2_PTR(vertices->data + (vertices->stride * (column + (av1_g_0042ccb8 * row + row)) + vertices->coords)) = at;
        }
    }
    av1_fn_00258398(av1_g_0042ccac, 1);
    if (av1_g_0042cccc == 1 && again == 0) draw((s16)av1_fn_00254670(), 3, 10);
    if (again) texture = (s16)av1_fn_00253cb0();
    else texture = av1_fn_00253b78(av1_g_0042cccc == 3, 1, 1.0f);
    if (av1_g_0042cccc == 2 && again == 0) draw((s16)av1_fn_00254670(), 3, 10);
    set_blend_amount(value_of(av1_g_0042ccc0 * strongest));
    set_opacity(value_of(av1_g_0042ccc0 * strongest));
    draw(texture, 5, 7);
    set_blend(BLEND_NORMAL);
}
