#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z, radius; } Sphere_28ea18;
typedef struct { f32 min[3], max[3]; } Box_28ea18;

typedef struct {
    s32 unk00;             /* 0x00 */
    s32 mask[2];           /* 0x04 */
    u8 pad0c[4];
    s32 unk10;             /* 0x10 */
    u32 palette;           /* 0x14 */
    s32 unk18;             /* 0x18 */
    u8 pad1c[4];
    u8 material[0x20];     /* 0x20 */
} Draw_28ea18;

typedef struct {
    u8 kind;               /* 0x00 */
    u8 pad01;
    u16 flags;             /* 0x02 */
    Sphere_28ea18 sphere;  /* 0x04 */
    Box_28ea18 box;        /* 0x14 */
    u8 pad2c[4];
    u8 material[0x20];     /* 0x30 */
    u8 pad50[0x14];
    s32 texture;           /* 0x64 */
    s32 frames;            /* 0x68 */
    u16 frameCount;        /* 0x6c */
} Mesh_28ea18;

typedef struct {
    u8 kind;               /* 0x00 */
    u8 flags;              /* 0x01 */
    u16 flags2;            /* 0x02 */
    s32 meshes[2];         /* 0x04 */
    u8 pad0c[4];
    f32 matrix[16];        /* 0x10 */
    Sphere_28ea18 sphere;  /* 0x50 */
    Box_28ea18 box;        /* 0x60 */
    s32 mesh;              /* 0x78 */
    struct { s32 frame, unk; } parts[2]; /* 0x7c */
    f32 scale;             /* 0x8c */
    union {
        s32 handle;
        struct { s16 id, count; } file;
    } animation;           /* 0x90 */
    s32 draw;              /* 0x94 */
    u16 frameIndex;        /* 0x98 */
    u16 lightFlags;        /* 0x9a */
    u8 pad9c[4];
    s32 lights;            /* 0xa0 */
    f32 lightScale;        /* 0xa4 */
    u8 isStatic;           /* 0xa8 */
    u8 pada9[3];
    s32 unkac;             /* 0xac */
} Node_28ea18;

extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_00253cc0(void);
extern s32 av1_fn_00254790(s32 bank, u16 id, u16 start, s16 count);
extern s32 av1_fn_0028bc20(s32 mesh, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
extern s32 av1_fn_0028e020(s32 file, s32 index);
extern s32 av1_fn_0028e668(void *node, s32 index);
extern void av1_fn_0028f318(void *node, void *mesh, s32 index);
extern s32 av1_fn_0028f368(s32 memory);
extern void av1_fn_002abdc0(void *node, s32 id);
extern s32 av1_fn_003335a0(f32 *matrix, f32 *axes, void *position, f32 *sx, f32 *sy, f32 *sz, f32 *sxy, f32 *sxz, f32 *syz);
extern s32 av1_fn_00376de8(s32 frames, s32 count, s32 index);
extern u32 av1_fn_00377888(s32 frames);

#define DRAW_28ea18(node) ((Draw_28ea18 *)PS2_PTR((node)->draw))

static __inline__ ps2_u128 vec_28ea18(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

typedef struct { f32 x, y, z; } Vec3_28ea18;
typedef struct { Vec3_28ea18 rows[3]; f32 pad24[3]; } Axes_28ea18;

/* The up axis of a rotation. */
static __inline__ ps2_u128 up_axis_28ea18(const Axes_28ea18 *axes) {
    return vec_28ea18(axes->rows[1].x, axes->rows[1].y, axes->rows[1].z);
}

static __inline__ f32 vec_y_28ea18(ps2_u128 v) {
    f32 y;
    PS2_MMI_PROT3W_W1_NV(y, v);
    return y;
}

static __inline__ f32 vec_z_28ea18(ps2_u128 v) {
    f32 z;
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    return z;
}

/* Makes m a matrix that only scales and moves. */
static __inline__ void set_scale_translation_28ea18(f32 *m, ps2_u128 scale, ps2_u128 position) {
    f32 sy, sz;
    sy = vec_y_28ea18(scale);
    sz = vec_z_28ea18(scale);
    PS2_MMI_SW_W0(&m[0], scale);
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = sy;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = sz;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
    PS2_MMI_SW_W0(&m[12], position);
    m[13] = vec_y_28ea18(position);
    m[14] = vec_z_28ea18(position);
}

/* Finds the node's animation; its handle is 0 when it has none or no bank is loaded. */
static __inline__ void bind_animation_28ea18(Node_28ea18 *node) {
    if (node->animation.file.id == -1) {
        node->animation.handle = 0;
    } else if (av1_fn_00253cc0() == 0) {
        node->animation.handle = 0;
    } else {
        node->animation.handle = av1_fn_00254790(av1_fn_00253cc0(), node->animation.file.id, 0, node->animation.file.count);
    }
}

/* Turns the indices and offsets of a freshly loaded render node into pointers and resets its draw record. */
void func_0028EA18(Node_28ea18 *node, s32 palettes, s32 meshes, s32 meshSets) {
    s32 i;
    s32 id;

    if (node->flags2 & 4) {
        node->mesh = av1_fn_0028e020(meshSets, node->mesh);
    } else {
        node->mesh = av1_fn_0028e020(meshes, node->mesh);
    }
    node->draw = PS2_ADDR(node) + node->draw;
    if (DRAW_28ea18(node)->palette == 0xffffffffU) {
        DRAW_28ea18(node)->palette = 0;
    } else {
        DRAW_28ea18(node)->palette = av1_fn_0028e020(palettes, DRAW_28ea18(node)->palette);
    }

    for (i = 0; i < 2; i++) {
        Mesh_28ea18 *mesh;
        if (node->meshes[i] != 0) {
            u8 kind;
            node->meshes[i] = PS2_ADDR(node) + node->meshes[i];
            kind = ((Mesh_28ea18 *)PS2_PTR(av1_fn_0028e668(node, i)))->kind;
            if (kind != 9 && kind != 14 && kind != 19) continue;
        }
        mesh = (Mesh_28ea18 *)PS2_PTR(av1_fn_0028e668(node, i));
        if (mesh != 0 && mesh->kind == 11) {
            if (mesh->frameCount != 0) {
                u32 frame = node->frameIndex;
                if (frame >= av1_fn_00377888(mesh->frames)) frame = 0;
                node->parts[i].frame = av1_fn_00376de8(mesh->frames, mesh->frameCount, frame);
            } else {
                node->parts[i].frame = 0;
            }
            av1_fn_0028f318(node, mesh, i);
        }
    }

    bind_animation_28ea18(node);
    DRAW_28ea18(node)->unk00 = 0;
    DRAW_28ea18(node)->unk10 = 0;
    DRAW_28ea18(node)->unk18 = 0;
    for (i = 0; i < 2; i++) DRAW_28ea18(node)->mask[i] = 0;

    id = av1_fn_0028bc20(av1_fn_0028e668(node, 0), 0, 0, 0, 0, 0, 0, 0);
    if (id != 0) av1_fn_002abdc0(node, id & 0xffff);

    if (node->flags2 & 0x8000) {
        Axes_28ea18 axes;
        ps2_u128 position;
        f32 scaleX, scaleY, scaleZ, shearXY, shearXZ, shearYZ;
        ps2_u128 up, scale;
        av1_fn_003335a0(node->matrix, &axes.rows[0].x, &position, &scaleX, &scaleY, &scaleZ, &shearXY, &shearXZ, &shearYZ);
        up = up_axis_28ea18(&axes);
        scale = vec_28ea18(scaleX, scaleY, scaleZ);
        if (vec_y_28ea18(up) >= 0.99f) set_scale_translation_28ea18(node->matrix, scale, position);
    }
    if (node->lightFlags & 1) node->lights = av1_fn_0028f368(av1_fn_0021d158(0x4c));
}
