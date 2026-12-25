#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x28]; s32 verts; s32 stride; } Mesh;
typedef struct { u8 pad0[0x98]; s32 width; u8 pad9c[0x14]; s32 mesh; } Grid;

extern s32 av1_fn_002648f8(void *self, void *ray, void *a, void *b, void *c, void *hit);

#define VERT(grid, i) (((u8 *)PS2_PTR(((Mesh *)PS2_PTR((grid)->mesh))->verts)) + ((Mesh *)PS2_PTR((grid)->mesh))->stride * (i))

/* Tests a ray against the two triangles of one height-field cell. */
s32 func_00264800(Grid *self, void *ray, s32 col, s32 row, void *hit) {
    u8 *v[4];
    s32 found = 0;

    v[0] = VERT(self, row * self->width + col);
    v[1] = VERT(self, row * self->width + col + 1);
    v[2] = VERT(self, col + (row + 1) * self->width);
    v[3] = VERT(self, col + (row + 1) * self->width + 1);
    if (av1_fn_002648f8(self, ray, v[0], v[1], v[2], hit) != 0 || av1_fn_002648f8(self, ray, v[1], v[2], v[3], hit) != 0) {
        found = 1;
    }
    return found;
}
