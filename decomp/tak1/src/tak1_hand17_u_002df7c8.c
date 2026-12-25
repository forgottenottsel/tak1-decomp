#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 frame;   /* 0x00: address */
    f32 m[9];    /* 0x04: 3x3 part of the frame's world matrix */
    u8 pad28[0x18];
} Bone;

typedef struct {
    s32 pad00;
    s32 name;  /* 0x04 */
    s32 count; /* 0x08 */
    s32 bones; /* 0x0c: address */
} Skeleton;

typedef struct {
    u8 pad00[0xc0];
    s32 parent; /* 0xc0: address of another frame */
} Frame;

extern void av1_fn_0022a780(s32 log, void *fmt, ...);
extern void av1_fn_002c0688(s32 frame, void *matrix); /* gives the world matrix of a frame */
extern void av1_fn_002d8620(const char *text);
extern s32 av1_fn_003821d0(char *str, const char *fmt, ...); /* sprintf */
extern const char av1_g_00413968[];
extern s32 av1_g_004283ac; /* console */

#define BONES(self) ((Bone *)PS2_PTR((self)->bones))

/* The 3x3 part of a 4x4 matrix. */
static __inline__ void copy_rotation(f32 *out, const f32 *m) {
    out[0] = m[0];
    out[1] = m[1];
    out[2] = m[2];
    out[3] = m[4];
    out[4] = m[5];
    out[5] = m[6];
    out[6] = m[8];
    out[7] = m[9];
    out[8] = m[10];
}

/* Attaches bone `index` (1..count-1) to `frame` and stores the frame's rotation. A null frame is reported. */
s32 func_002DF7C8(Skeleton *self, s32 index, s32 frame) {
    f32 world[16];
    char text[256];

    if (index <= 0 || index >= self->count) return 0;
    if (frame == 0) {
        av1_fn_003821d0(text, av1_g_00413968, index, self->count - 1, self->name);
        av1_fn_002d8620(text);
        av1_fn_0022a780(av1_g_004283ac, text);
        return 0;
    }
    BONES(self)[index].frame = frame;
    av1_fn_002c0688(frame, world);
    copy_rotation(BONES(self)[index].m, world);
    if (index == 1) {
        Bone *bones = BONES(self);

        bones[0].frame = ((const Frame *)PS2_PTR(bones[1].frame))->parent;
    }
    return 1;
}
