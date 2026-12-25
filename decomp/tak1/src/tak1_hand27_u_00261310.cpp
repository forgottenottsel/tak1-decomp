#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define LAYER_COUNT 6

typedef struct {
    char chars[4];
} Tag;

/* One layer as the renderer reads it. */
typedef struct {
    u16 image;
    u8 columns;
    u8 rows;
    u8 is_visible;
    u8 is_active;
    u8 source_blend;
    u8 target_blend;
    u8 pad08[0x20];
} Layer;

typedef struct {
    Tag tag;
    u8 layer_count;
    u8 pad05;
    Layer layers[LAYER_COUNT];
} Header;

/* How one layer moves. */
typedef struct {
    s32 kind;        /* 0x00 */
    s32 group;       /* 0x04 */
    f32 speed;       /* 0x08 */
    f32 phase;       /* 0x0c */
    u8 pad10[0x30];
    union {
        ps2_u128 direction;
        struct {
            f32 low;
            f32 high;
            f32 scale;
        } range;
    } value;         /* 0x40 */
    ps2_u128 offset; /* 0x50 */
} Motion;

/* A layer as it is described. */
typedef struct {
    s32 image;       /* 0x00 */
    s32 columns;     /* 0x04 */
    s32 rows;        /* 0x08 */
    s32 source_blend; /* 0x0c */
    s32 target_blend; /* 0x10 */
    f32 speed;       /* 0x14 */
    f32 phase;       /* 0x18 */
    s32 kind;        /* 0x1c */
    ps2_u128 direction; /* 0x20 */
    f32 low;         /* 0x30 */
    f32 high;        /* 0x34 */
    u8 pad38[8];
} LayerInfo;

typedef struct {
    u8 pad00[0x44];
    s32 visible_count; /* 0x44 */
    s32 texture;       /* 0x48 */
    u8 pad4c[0xd4];
    s32 header;        /* 0x120 */
    s32 layer_count;   /* 0x124 */
    u8 pad128[0x28];
    Motion motions[LAYER_COUNT]; /* 0x150 */
    u8 has_motion;     /* 0x390 */
    u8 needs_update;   /* 0x391 */
    u8 has_direction;  /* 0x392 */
} Layered;

extern "C" {
extern s32 av1_fn_0021ca78(s32 size, s32 alignment, s32 tag);
extern void *av1_fn_00380e38(void *dst, s32 val, u32 len);
extern s32 av1_fn_0028c110(void *name, s32 a1, s32 a2);
extern s32 av1_fn_0028d5c0(s32 a0, const char *name, s32 value, s32 a3);
extern u8 av1_g_00428fe8[];
extern u16 av1_fn_00253cd0(s32 texture, s32 image);
extern s32 av1_fn_00265868(void *self, s32 kind);
}

#define HEADER ((Header *)PS2_PTR(self->header))

static __inline__ f32 vec_dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, d, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, a, b);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(sum, one, acc, d);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

static __inline__ ps2_u128 vec_normalize(ps2_u128 v) {
    f32 length;
    s32 bits;
    PS2_FPU_SQRT_S(length, vec_dot(v, v));
    PS2_FPU_MFC1(bits, length);
    f32 r;
    PS2_FPU_MTC1(r, bits);
    return vec_scale(v, 1.0f / r);
}

/* Gives a layer the direction it moves in, at length 1. */
static __inline__ void set_direction(ps2_u128 &direction, ps2_u128 &offset, ps2_u128 from) {
    offset = from;
    direction = offset = vec_normalize(from);
}

/* Sets up the layers from their descriptions; returns false when the texture is missing. */
extern "C" s32 func_00261310(Layered *self, const Tag *tag, void *texture_name, s32 layer_count, const LayerInfo *layers) {
    s32 image;
    s32 i;
    self->header = av1_fn_0021ca78(sizeof(Header), 16, 0);
    av1_fn_00380e38(PS2_PTR(self->header), 0, sizeof(Header));
    self->layer_count = 0;
    HEADER->tag = *tag;
    self->needs_update = 0;
    if (texture_name) {
        image = av1_fn_0028c110(texture_name, 0, 0);
        if (!image) return 0;
        self->texture = av1_fn_0028d5c0(0x82, (const char *)av1_g_00428fe8, image, 0);
        if (!self->texture) return 0;
        HEADER->layer_count = layer_count;
        self->layer_count = layer_count;
        for (i = 0; i < layer_count; i++) {
            const LayerInfo *info = &layers[i];
            s32 group;
            HEADER->layers[i].image = av1_fn_00253cd0(self->texture, info->image);
            HEADER->layers[i].columns = info->columns;
            HEADER->layers[i].rows = info->rows;
            HEADER->layers[i].is_visible = 1;
            HEADER->layers[i].is_active = 1;
            HEADER->layers[i].source_blend = info->source_blend;
            HEADER->layers[i].target_blend = info->target_blend;
            if (i >= self->visible_count) {
                HEADER->layers[i].is_visible = 0;
                HEADER->layers[i].is_active = 0;
            }
            self->motions[i].speed = info->speed;
            self->motions[i].phase = info->phase;
            group = av1_fn_00265868(self, self->motions[i].kind = info->kind);
            self->motions[i].group = group;
            if (group == 1) {
                self->needs_update = 1;
                self->has_motion = 1;
                if (self->motions[i].kind != 2) set_direction(self->motions[i].value.direction, self->motions[i].offset, info->direction);
            } else if (group == 2) {
                f32 low = info->low;
                f32 high;
                self->motions[i].value.range.low = low;
                high = info->high;
                self->motions[i].value.range.high = high;
                self->motions[i].value.range.scale = 0.5f / (high - low);
            } else if (self->motions[i].kind == 6) {
                self->motions[i].value.range.low = info->low;
                self->motions[i].value.range.high = info->high;
            } else if (self->motions[i].kind == 7) {
                self->has_direction = 1;
                self->has_motion = 1;
                set_direction(self->motions[i].value.direction, self->motions[i].offset, info->direction);
            }
        }
    }
    return 1;
}
