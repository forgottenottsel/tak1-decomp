#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {

extern void *av1_fn_0021d208(s32 size);
extern void *av1_fn_0021d158(s32 size);
extern void av1_fn_0021d348(void *block);
extern s32 av1_fn_00258208(void *self, s32 kind);
extern void *av1_fn_00258298(void *self);
extern void av1_fn_002583b8(s32 self, s32 vertices);
extern s32 av1_fn_00258f30(s32 self, void *indices, s32 count);
extern void *av1_fn_0025d278(void *self);
extern s32 av1_fn_0025d2d8(void *self, s32 count, s32 format, void *options);
extern void av1_fn_0025d340(s32 self);
extern f32 av1_fn_00331598(void);
extern void *av1_fn_00380e38(void *dst, s32 val, u32 len);

/* Where the sheet is placed. */
extern u8 av1_g_0043f8d0[];
/* The mesh and its vertex buffer. */
extern s32 av1_gp_0042ccac;
extern s32 av1_gp_0042ccb0;
/* How many squares the sheet has down and across. */
extern s32 av1_gp_0042ccb4;
extern s32 av1_gp_0042ccb8;
/* The wave phase of every point. */
extern s32 av1_gp_0042ccbc;
extern f32 av1_gp_0042ccc0;
extern u8 av1_gp_0042ccc4;
extern u32 av1_gp_0042ccc8;
extern s32 av1_gp_0042cccc;
/* Two pi. */
extern const f32 av1_g_0042b844;

/* The two rows of points that a strip joins. */
typedef struct { s32 upper; s32 lower; } Strip;
typedef struct { f32 x; f32 y; f32 z; } Vec3;
typedef struct { s32 usage; s32 unk04[7]; } BufferOptions;
typedef struct {
    u8 pad00[0x28];
    s32 data;           /* 0x28 */
    s32 stride;         /* 0x2c */
    u8 pad30[0x24];
    s32 color_offset;   /* 0x54 */
} VertexLayout;
typedef struct { s32 layout; } VertexBuffer;

static __inline__ void matrix_identity(ps2_u128 *m) {
    ps2_u128 x;
    ps2_u128 y;
    ps2_u128 z;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2(z, 0x20, m);
    PS2_VU0J_SQC2(y, 0x10, m);
    PS2_VU0J_SQC2_VF0(0x30, m);
    PS2_VU0J_SQC2(x, 0, m);
}
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ Vec3 vec3_set(Vec3 *to, ps2_u128 v) {
    PS2_MMI_SW_W0(&to->x, v);
    to->y = lane_y(v);
    to->z = lane_z(v);
    return *to;
}
static __inline__ Vec3 *vertex_position(const VertexBuffer *buffer, s32 index) {
    const VertexLayout *layout = (const VertexLayout *)PS2_PTR(buffer->layout);
    return (Vec3 *)PS2_PTR(layout->data + layout->stride * index);
}
static __inline__ u32 *vertex_color(const VertexBuffer *buffer, s32 index) {
    const VertexLayout *layout = (const VertexLayout *)PS2_PTR(buffer->layout);
    return (u32 *)PS2_PTR(layout->data + (layout->stride * index + layout->color_offset));
}

/* Builds a flat sheet of squares, drawn as one strip per row, and gives every point a random wave phase. */
void func_002753A0(s32 rows, s32 columns, s32 owner, f32 size) {
    BufferOptions options;
    u16 *indices;
    s32 row;
    s32 column;
    Strip strip;

    av1_gp_0042ccb4 = rows;
    av1_gp_0042ccb8 = columns;
    av1_gp_0042cccc = owner;
    matrix_identity((ps2_u128 *)av1_g_0043f8d0);
    av1_gp_0042ccc0 = size;
    av1_gp_0042ccac = PS2_ADDR(av1_fn_00258298(av1_fn_0021d158(0x1c)));
    av1_fn_00258208((void *)PS2_PTR(av1_gp_0042ccac), 0);
    av1_fn_00380e38(&options, 0, sizeof(options));
    options.usage = 2;
    av1_gp_0042ccb0 = PS2_ADDR(av1_fn_0025d278(av1_fn_0021d158(4)));
    av1_fn_0025d2d8((void *)PS2_PTR(av1_gp_0042ccb0), (av1_gp_0042ccb4 + 1) * (av1_gp_0042ccb8 + 1), 9, &options);
    av1_fn_002583b8(av1_gp_0042ccac, av1_gp_0042ccb0);

    indices = PS2_NEW u16[(av1_gp_0042ccb8 + 1) * 2];
    strip.lower = 0;
    for (row = 0; row < av1_gp_0042ccb4; row++) {
        strip.upper = strip.lower;
        strip.lower = strip.upper + 1;
        strip.lower += av1_gp_0042ccb8;
        for (column = 0; column < av1_gp_0042ccb8 + 1; column++) {
            indices[column * 2] = strip.upper + column;
            indices[column * 2 + 1] = strip.lower + column;
        }
        av1_fn_00258f30(av1_gp_0042ccac, indices, (u16)((av1_gp_0042ccb8 + 1) * 2));
    }
    if (indices != 0) av1_fn_0021d348(indices);

    av1_fn_0025d340(av1_gp_0042ccb0);
    for (row = 0; row < av1_gp_0042ccb4 + 1; row++) {
        for (column = 0; column < av1_gp_0042ccb8 + 1; column++) {
            f32 across = (f32)row / (f32)av1_gp_0042ccb4;
            f32 up = 1.0f - (f32)column / (f32)av1_gp_0042ccb8;
            const VertexBuffer *buffer = (const VertexBuffer *)PS2_PTR(av1_gp_0042ccb0);
            s32 index = column + row * (av1_gp_0042ccb8 + 1);
            vec3_set(vertex_position(buffer, index), vec_make(across, up, 0.0f));
            *vertex_color(buffer, index) = 0x80808080U;
        }
    }

    av1_gp_0042ccbc = PS2_ADDR(av1_fn_0021d208((av1_gp_0042ccb4 + 1) * (av1_gp_0042ccb8 + 1) * 4));
    for (row = 0; row < av1_gp_0042ccb4 + 1; row++) {
        for (column = 0; column < av1_gp_0042ccb8 + 1; column++) {
            ((f32 *)PS2_PTR(av1_gp_0042ccbc))[row * av1_gp_0042ccb8 + column] = av1_fn_00331598() * av1_g_0042b844;
        }
    }
    av1_gp_0042ccc4 = 1;
    av1_gp_0042ccc8 = 0xffffffffU;
}

}
