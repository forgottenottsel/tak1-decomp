#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 flags);

typedef struct { s32 type[8]; } Layout_25d3d8;

/* Vertex buffer: per-stream component types, their byte offsets and the storage. */
typedef struct {
    s32 count;              /* 0x00 */
    s32 flags;              /* 0x04: 1 normal, 2 matrix header, 4 colour */
    s32 types[8];           /* 0x08 */
    s32 data;               /* 0x28 */
    s32 stride;             /* 0x2c */
    s32 streams;            /* 0x30 */
    s32 offsets[8];         /* 0x34 */
    s32 normal_offset;      /* 0x54 */
    s32 color_offset;       /* 0x58 */
    u8 locked;              /* 0x5c */
} VertexBuffer_25d3d8;

/* Works out the offset of every stream, rounds the vertex size up to 16 bytes and allocates the buffer. */
s32 func_0025D3D8(VertexBuffer_25d3d8 *self, s32 count, s32 flags, const s32 *types) {
    s32 offset;
    s32 pad;
    s32 *offsets;
    s32 i;

    self->locked = 0;
    self->count = count;
    self->flags = flags;
    offset = (flags & 2) ? 0x18 : 0xc;
    self->types[0] = types[0];
    self->types[1] = types[1];
    self->types[2] = types[2];
    self->types[3] = types[3];
    self->types[4] = types[4];
    self->types[5] = types[5];
    self->types[6] = types[6];
    self->types[7] = types[7];
    self->streams = 0;
    offsets = self->offsets;
    for (i = 0; i < 8; i++) {
        if (self->types[i] & 0xf) {
            self->streams++;
            offsets[i] = offset;
            switch ((u32)self->types[i]) {
            case 1:
                offset += 4;
                break;
            case 2:
                offset += 8;
                break;
            case 4:
                offset += 12;
                break;
            case 8:
                offset += 16;
                break;
            }
        }
    }
    if (self->flags & 5) {
        if (self->flags & 1) {
            self->normal_offset = offset;
            offset += 4;
        }
        if (self->flags & 4) {
            self->color_offset = offset;
            offset += 4;
        }
    }
    pad = 16 - (offset & 15);
    if (pad == 16) {
        pad = 0;
    }
    self->stride = offset + pad;
    self->data = av1_fn_0021ca78(self->stride * count, 16, 0);
    return 1;
}
