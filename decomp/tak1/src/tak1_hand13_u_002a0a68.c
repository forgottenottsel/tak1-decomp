#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 row[4]; } Matrix;
typedef struct { u8 pad00[0x10]; Matrix transform; } Placement;
typedef struct { u8 pad000[0x210]; ps2_u128 corners[8]; } Volume;
typedef struct {
    u8 pad00[0x54];
    s32 volume;
    s32 view;       /* 0x58 */
    s32 projection; /* 0x5c */
    s32 placement;  /* 0x60 */
    s32 texture;    /* 0x64 */
} BoxView;

extern u8 av1_gp_00429c88[4];
extern u8 av1_g_70002400[];
extern void av1_fn_0024d6c0(s32, s32, s32, s32, s32, s32, s32);
extern void av1_fn_0024d968(s32, s32);
extern void av1_fn_0024d9c8(void);
extern void av1_fn_00251538(void *from, void *to, const void *colour);
extern void av1_fn_00256f20(const void *);
extern void av1_fn_00257c30(void);
extern void av1_fn_00257cf8(void);
extern void av1_fn_0025cff0(s32, s32);
extern void av1_fn_002ac930(s32);
extern void av1_fn_002ac9b0(void);
extern void av1_fn_002ac9e8(s32);
extern void av1_fn_002acdb8(void);
extern void av1_fn_002ae0a8(s32, s32, s32);
extern void av1_fn_003941a0(s32);
extern void av1_fn_00394cb8(s32);

#define CORNERS ((ps2_u128 *)(void *)av1_g_70002400)
#define COLOUR ((const void *)&av1_gp_00429c88)

static __inline__ ps2_u128 transform(const Matrix *m, const ps2_u128 *p) {
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT(r, *p, m->row[0], m->row[1], m->row[2], m->row[3]);
    return r;
}

/* The twelve edges of a box; corners 0-3 are one side and 4-7 the other. */
static __inline__ void draw_box(ps2_u128 *c) {
#define EDGE(a, b) av1_fn_00251538(&c[a], &c[b], COLOUR)
    EDGE(0, 1); EDGE(1, 2); EDGE(2, 3); EDGE(3, 0);
    EDGE(4, 5); EDGE(5, 6); EDGE(6, 7); EDGE(7, 4);
    EDGE(0, 4); EDGE(1, 5); EDGE(2, 6); EDGE(3, 7);
#undef EDGE
}

/* Draws the outline of a volume into the box's own texture. */
void func_002A0A68(BoxView *self, s32 target) {
    s32 i;

    av1_fn_002ac930(1);
    av1_fn_002ac9e8(2);
    av1_fn_0024d6c0(0, 1, self->texture, 2, 0, 0, 1);
    av1_fn_0025cff0(0, self->texture);
    av1_fn_0024d968(0, 0);
    av1_fn_0024d968(0, 1);
    av1_fn_0024d968(0, 2);
    av1_fn_0024d968(0, 3);
    av1_fn_0024d968(0, 4);
    av1_fn_0024d968(0, 5);
    av1_fn_003941a0(0);
    av1_fn_00394cb8(2);
    av1_fn_00257c30();
    av1_fn_00256f20((const u8 *)PS2_PTR(self->view) + 0x10);
    av1_fn_00256f20((const u8 *)PS2_PTR(self->projection) + 0x10);
    for (i = 0; i < 8; i++) {
        CORNERS[i] = transform(&((const Placement *)PS2_PTR(self->placement))->transform, &((const Volume *)PS2_PTR(self->volume))->corners[i]);
    }
    draw_box(CORNERS);
    av1_fn_002ae0a8(target, 0, 0);
    av1_fn_003941a0(0);
    av1_fn_00394cb8(2);
    av1_fn_00257cf8();
    av1_fn_0024d9c8();
    av1_fn_002ac9b0();
    av1_fn_002acdb8();
}
