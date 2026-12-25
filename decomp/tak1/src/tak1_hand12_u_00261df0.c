#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002841a0(s32 self, s32 x, s32 y);

typedef struct { u8 b[4]; } Colour;
/* One simulated point of a cloth. */
typedef struct {
    u8 pad00[0x48];
    s32 flags;          /* 0x48 */
    u8 pad4c[4];
    ps2_u128 position;  /* 0x50 */
    u8 pad60[0x8c];
    f32 grip;           /* 0xec */
} Point;
/* The vertices that are drawn. */
typedef struct {
    u8 pad00[0x28];
    s32 vertices;       /* 0x28 */
    s32 stride;         /* 0x2c */
    u8 pad30[0x24];
    s32 colour_offset;  /* 0x54 */
} Mesh;
typedef struct {
    u8 pad00[0x98];
    s32 width, height;  /* 0x98: in points */
    u8 pada0[0x10];
    s32 mesh;           /* 0xb0 */
} Cloth;
enum { SET_FREE = 1, SET_POSITION = 2, SET_GRIP = 4, SET_COLOUR = 8, SET_HIDDEN = 16 };
enum { POINT_FREE = 1, POINT_HIDDEN = 2 };
/* What to change of a point. */
typedef struct {
    s32 what;           /* 0x00 */
    u8 free;            /* 0x04 */
    u8 pad05[0xb];
    ps2_u128 position;  /* 0x10 */
    f32 grip;           /* 0x20 */
    Colour colour;      /* 0x24 */
    u8 hidden;          /* 0x28 */
} Change;
#define MESH(self) ((const Mesh *)PS2_PTR((self)->mesh))

/* Stores the first three lanes. */
static __inline__ OpenTakVec3 vec_assign(OpenTakVec3 *out, ps2_u128 q) {
    f32 y;
    f32 z;
    PS2_MMI_SW_W0(&out->x, q);
    PS2_MMI_PROT3W_W1_NV(y, q);
    out->y = y;
    PS2_MMI_PEXTUW_Z_W2_NV(z, q);
    out->z = z;
    return *out;
}
/* Assignments return the stored value, as C++ operators do. */
static __inline__ OpenTakVec3 mesh_set_vertex(const Mesh *mesh, s32 index, ps2_u128 position) {
    return vec_assign((OpenTakVec3 *)PS2_PTR(mesh->vertices + mesh->stride * index), position);
}
/* The four bytes go to the vertex as one word. */
static __inline__ void mesh_set_colour(const Mesh *mesh, s32 index, Colour colour) {
    *(u32 *)PS2_PTR(mesh->vertices + (mesh->stride * index + mesh->colour_offset)) = *(const u32 *)(const void *)&colour;
}

/* Changes one point of the cloth; returns 0 when there is no such point. */
s32 func_00261DF0(Cloth *self, s32 x, s32 y, const Change *change) {
    Point *point;

    if (x < 0 || x >= self->width || y < 0 || y >= self->height) return 0;
    point = (Point *)PS2_PTR(av1_fn_002841a0(PS2_ADDR(self), x, y));
    if (change->what & SET_FREE) {
        if (!change->free) {
            point->flags &= ~POINT_FREE;
        } else {
            point->grip = 0.0f;
            point->flags |= POINT_FREE;
        }
    }
    if (change->what & SET_POSITION) {
        ps2_u128 position = change->position;
        point->position = position;
        mesh_set_vertex(MESH(self), y * self->width + x, position);
    }
    if (change->what & SET_GRIP) point->grip = change->grip * change->grip;
    if (change->what & SET_COLOUR) mesh_set_colour(MESH(self), y * self->width + x, change->colour);
    if (change->what & SET_HIDDEN) {
        if (change->hidden) point->flags |= POINT_HIDDEN;
        else point->flags &= ~POINT_HIDDEN;
    }
    return 1;
}
