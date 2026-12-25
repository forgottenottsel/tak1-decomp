#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z, radius; } Sphere_285138;
typedef struct { f32 min[3], max[3]; } Box_285138;

typedef struct {
    s32 unk00;             /* 0x00 */
    s32 mask[2];           /* 0x04 */
    u8 pad0c[8];
    s32 palette;           /* 0x14 */
    s32 unk18;             /* 0x18 */
    u8 pad1c[4];
    u8 material[0x20];     /* 0x20 */
} Draw_285138;

typedef struct {
    u8 kind;               /* 0x00 */
    u8 pad01;
    u16 flags;             /* 0x02 */
    Sphere_285138 sphere;  /* 0x04 */
    Box_285138 box;        /* 0x14 */
    u8 pad2c[4];
    u8 material[0x20];     /* 0x30 */
    u8 pad50[0x14];
    s32 texture;           /* 0x64 */
    s32 frames;            /* 0x68 */
    u16 frameCount;        /* 0x6c */
} Mesh_285138;

typedef struct {
    u8 kind;               /* 0x00 */
    u8 flags;              /* 0x01 */
    u16 flags2;            /* 0x02 */
    u8 pad04[0xc];
    ps2_u128 matrix[4];    /* 0x10 */
    Sphere_285138 sphere;  /* 0x50 */
    Box_285138 box;        /* 0x60 */
    s32 mesh;              /* 0x78 */
    s32 frame;             /* 0x7c */
    u8 pad80[0xc];
    f32 scale;             /* 0x8c */
    s32 animation;         /* 0x90 */
    s32 draw;     /* 0x94 */
    u16 frameIndex;        /* 0x98 */
    u16 lightFlags;        /* 0x9a */
    u8 pad9c[4];
    s32 lights;            /* 0xa0 */
    f32 lightScale;        /* 0xa4 */
    u8 isStatic;           /* 0xa8 */
    u8 pada9[3];
    s32 unkac;             /* 0xac */
} Node_285138;

typedef struct {
    s32 mesh;    /* 0x00 */
    s32 meshSet; /* 0x04 */
} Model_285138;

typedef struct Entry_285138 {
    s32 next;    /* 0x00 */
    u8 pad04[0xc];
    u16 id;      /* 0x10 */
} Entry_285138;

extern s32 av1_fn_0021d158(s32 size);
extern void av1_fn_00254190(s32 value);
extern s32 av1_fn_00254680(s32 texture, s32 entry, s32 start, s32 count);
extern s32 av1_fn_0028bc20(s32 mesh, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
extern s32 av1_fn_0028e668(void *node, s32 index);
extern void av1_fn_0028edb0(void *node);
extern void av1_fn_0028f318(void *node, void *mesh, s32 index);
extern s32 av1_fn_0028f368(s32 memory);
extern s32 av1_fn_00376de8(s32 frames, s32 count, s32 index);
extern void av1_fn_00380e38(void *dst, s32 value, u32 size);
extern void av1_fn_00381908(void *dst, const void *src, u32 size);

#define S32_AT_285138(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT_285138(p, o) (*(f32 *)PS2_PTR((p) + (o)))

/* Resets the matrix of a node to identity: each row is the one below it rotated by a lane, from vf0 = (0,0,0,1). */
static __inline__ void mtx_identity_285138(Node_285138 *node) {
    ps2_u128 *m = node->matrix;
    ps2_u128 z, y, x;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2(z, 0x20, m);
    PS2_VU0J_SQC2(y, 0x10, m);
    PS2_VU0J_SQC2_VF0(0x30, m);
    PS2_VU0J_SQC2(x, 0x10, node);
}

/* Mesh of a node at the given view distance: nodes with flag 4 hold a set with two ranges, special nodes have none. */
static __inline__ s32 mesh_at_distance_285138(const Node_285138 *node, f32 distance) {
    if (node->flags & 0x20) return 0;
    if (!(node->flags2 & 4)) return node->mesh;
    {
        s32 set = node->mesh;
        if (distance < F32_AT_285138(set, 8)) return S32_AT_285138(set, 0);
        if (distance < F32_AT_285138(set, 12)) return S32_AT_285138(set, 4);
        return S32_AT_285138(set, 8);
    }
}

/* Copies as much as fits. */
static __inline__ void copy_fitting_285138(void *dst, s32 room, const void *src, s32 size) {
    s32 fitting;
    PS2_MMI_PMINW_NV(fitting, room, size);
    av1_fn_00381908(dst, src, fitting);
}

/* Entry with the given id in the texture's list, or 0. */
static __inline__ s32 find_entry_285138(s32 texture, u16 id) {
    s32 entry;
    for (entry = S32_AT_285138(texture, 0x38); entry != 0; entry = S32_AT_285138(entry, 0)) {
        if (((Entry_285138 *)PS2_PTR(entry))->id == id) break;
    }
    return entry;
}

/* Sets up a render node and its draw record for a model; with `clear` both are zeroed first. */
s32 func_00285138(const Model_285138 *model, Node_285138 *node, Draw_285138 *draw, s32 clear) {
    Mesh_285138 *mesh;
    s32 i;

    if (clear) {
        av1_fn_00380e38(node, 0, sizeof(Node_285138));
        av1_fn_00380e38(draw, 0, sizeof(Draw_285138));
    }
    node->draw = PS2_ADDR(draw);
    node->flags2 = 0;
    if (model->meshSet != 0) {
        node->mesh = model->meshSet;
        node->flags2 = 4;
    } else {
        node->mesh = model->mesh;
    }
    node->unkac = 0;
    ((Draw_285138 *)PS2_PTR(node->draw))->unk00 = 0;
    node->scale = 1.0f;

    mesh = (Mesh_285138 *)PS2_PTR(mesh_at_distance_285138(node, 0.0f));
    if (mesh->flags & 2) node->flags2 |= 8;
    copy_fitting_285138(((Draw_285138 *)PS2_PTR(node->draw))->material, sizeof(((Draw_285138 *)PS2_PTR(node->draw))->material), mesh->material, sizeof(mesh->material));
    av1_fn_0028edb0(node);
    ((Draw_285138 *)PS2_PTR(node->draw))->palette = 0;
    ((Draw_285138 *)PS2_PTR(node->draw))->unk18 = 0;
    for (i = 0; i < 2; i++) ((Draw_285138 *)PS2_PTR(node->draw))->mask[i] = 0;
    mtx_identity_285138(node);

    mesh = (Mesh_285138 *)PS2_PTR(av1_fn_0028e668(node, 0));
    node->sphere = mesh->sphere;
    node->box = mesh->box;
    if (mesh != 0) {
        if (mesh->frameCount != 0) {
            if (mesh->texture != 0) {
                av1_fn_00254190(S32_AT_285138(mesh->texture, 0x4c));
            } else {
                av1_fn_00254190(0);
            }
            if (mesh->flags & 0x40) {
                node->frame = 0;
                node->isStatic = 1;
            } else {
                node->frame = av1_fn_00376de8(mesh->frames, mesh->frameCount, node->frameIndex);
                node->isStatic = 0;
            }
        } else {
            node->frame = 0;
            node->isStatic = 0;
        }
        av1_fn_0028f318(node, mesh, 0);
    }
    node->animation = 0;
    if (mesh->texture != 0) {
        s32 id = av1_fn_0028bc20(PS2_ADDR(mesh), 1, 0, 0, 0, 0, 0, 0);
        if (id != 0) {
            s32 entry = find_entry_285138(mesh->texture, id);
            if (entry != 0) node->animation = av1_fn_00254680(mesh->texture, entry, 0, 0x7fff);
        }
    }
    node->lights = av1_fn_0028f368(av1_fn_0021d158(0x4c));
    if (((Mesh_285138 *)PS2_PTR(node->mesh))->flags & 0x100) {
        node->lightFlags |= 7;
        node->lightScale = 1.0f;
    }
    return 1;
}
