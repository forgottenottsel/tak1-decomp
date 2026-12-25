#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00440c20[];
extern u8 av1_g_00440c58[];
extern u8 av1_g_00440fd0[]; /* TexCoord[4] */
extern u8 av1_g_00440ff0[]; /* Placement */
extern s32 av1_gp_0042cda0;
extern s32 av1_gp_0042cda8;
extern s32 av1_gp_0042cdb0;
extern void av1_fn_0028f798(void *self);
extern void av1_fn_0028f818(void *self, s32 mode);
extern void av1_fn_00297c80(void *self);
extern void av1_fn_00297ca0(void *self, s32 mode);
extern void av1_fn_002b8088(void *self);
extern void av1_fn_002b80a0(void *self, s32 mode);
extern void av1_fn_002c5e30(void *self, s32 a1);

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    f32 x, y, z, w;
} Quaternion;

typedef struct {
    ps2_u128 position;   /* 0x00 */
    ps2_u128 scale;      /* 0x10 */
    Quaternion rotation; /* 0x20 */
} Placement;

#define TEXCOORDS ((TexCoord *)(void *)av1_g_00440fd0)
#define PLACEMENT ((Placement *)(void *)av1_g_00440ff0)
#define DESTROY 2

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ void texcoord_set(TexCoord *t, f32 u, f32 v) {
    t->u = u;
    t->v = v;
}

static __inline__ void quat_set_axis(Quaternion *q, f32 x, f32 y, f32 z) {
    q->x = x;
    q->y = y;
    q->z = z;
}

static __inline__ void placement_reset(Placement *p) {
    p->position = vec_make(0.0f, 0.0f, 0.0f);
    p->scale = vec_make(1.0f, 1.0f, 1.0f);
    quat_set_axis(&p->rotation, 0.0f, 0.0f, 0.0f);
    p->rotation.w = 1.0f;
}

/* Builds this file's global objects at the start of the program, and takes them down at the end. */
void func_002C28F0(s32 build, s32 priority) {
    if (priority == 0xffff) {
        if (build) {
            TexCoord *t;
            s32 left;
            for (left = 7; left != -1; left--) {
            }
            av1_fn_0028f798(av1_g_00440c20);
            av1_fn_00297c80(av1_g_00440c58);
            av1_fn_002c5e30(&av1_gp_0042cda0, 0);
            t = TEXCOORDS;
            texcoord_set(t, 0.0f, 0.0f);
            t++;
            texcoord_set(t, 1.0f, 0.0f);
            t++;
            texcoord_set(t, 1.0f, 1.0f);
            t++;
            texcoord_set(t, 0.0f, 1.0f);
            av1_fn_002c5e30(&av1_gp_0042cda8, 0);
            av1_fn_002b8088(&av1_gp_0042cdb0);
            placement_reset(PLACEMENT);
        } else {
            av1_fn_002b80a0(&av1_gp_0042cdb0, DESTROY);
            av1_fn_00297ca0(av1_g_00440c58, DESTROY);
            av1_fn_0028f818(av1_g_00440c20, DESTROY);
        }
    }
}
